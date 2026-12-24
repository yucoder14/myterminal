#include "Shell.h"

#include <cerrno>
#include <csignal>
#include <cstdlib>
#include <thread>

#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include <unistd.h>

#ifdef __APPLE__
#include <libproc.h>
#include <util.h>
#else
#include <pty.h>
#endif

Shell::Shell(int rows, int cols, const std::string &workingDirectory,
		const std::vector<std::string> &command) {
	readBuffer.resize(SHELL_READ_CHUNK);

	// everything the child needs is prepared before fork
	const char *envShell = getenv("SHELL");
	std::string shellPath = envShell && *envShell ? envShell : DEFAULT_SHELL;
	std::vector<std::string> args = command;
	if (args.empty()) {
		// a leading '-' in argv[0] makes it a login shell
		std::string name = shellPath.substr(shellPath.find_last_of('/') + 1);
		args = {shellPath, "-" + name};
	} else {
		args.insert(args.begin(), args[0]);
	}
	std::vector<char *> argv;
	for (size_t i = 1; i < args.size(); i++) argv.push_back(args[i].data());
	argv.push_back(nullptr);

	struct winsize size {};
	size.ws_row = static_cast<unsigned short>(rows);
	size.ws_col = static_cast<unsigned short>(cols);

	childPid = forkpty(&masterFd, nullptr, nullptr, &size);
	if (childPid < 0) {
		masterFd = -1;
		return;
	}
	if (childPid == 0) {
		setenv("TERM", TERM_NAME, 1);
		setenv("COLORTERM", "truecolor", 1);
		setenv("TERM_PROGRAM", "myterminal", 1);
		if (!getenv("LANG")) setenv("LANG", DEFAULT_LANG, 1);
		if (!workingDirectory.empty() && chdir(workingDirectory.c_str()) != 0) {
			const char *home = getenv("HOME");
			if (home && chdir(home) != 0) {
				// stay where we are
			}
		}
		execvp(args[0].c_str(), argv.data());
		_exit(127);
	}

	fcntl(masterFd, F_SETFL, fcntl(masterFd, F_GETFL) | O_NONBLOCK);
	running = true;
}

Shell::~Shell() {
	if (masterFd >= 0) close(masterFd);
	if (childPid > 0) {
		kill(childPid, SIGHUP);
		// reap the child without blocking the UI
		pid_t pid = childPid;
		std::thread([pid] { waitpid(pid, nullptr, 0); }).detach();
	}
}

size_t Shell::read(std::string &out, size_t limit) {
	if (!running) return 0;
	size_t total = 0;
	while (total < limit) {
		ssize_t n = ::read(masterFd, readBuffer.data(), readBuffer.size());
		if (n > 0) {
			out.append(readBuffer.data(), static_cast<size_t>(n));
			total += static_cast<size_t>(n);
			continue;
		}
		if (n < 0 && (errno == EAGAIN || errno == EINTR)) break;
		// EOF or EIO: the child closed its side of the pty
		running = false;
		break;
	}
	return total;
}

void Shell::write(std::string_view bytes) {
	if (!running) return;
	pendingOutput.append(bytes);
	flush();
}

void Shell::flush() {
	while (running && !pendingOutput.empty()) {
		ssize_t n = ::write(masterFd, pendingOutput.data(), pendingOutput.size());
		if (n > 0) {
			pendingOutput.erase(0, static_cast<size_t>(n));
		} else if (n < 0 && errno == EINTR) {
			continue;
		} else {
			break; // EAGAIN: try again later
		}
	}
}

void Shell::resize(int rows, int cols) {
	if (masterFd < 0) return;
	struct winsize size {};
	size.ws_row = static_cast<unsigned short>(rows);
	size.ws_col = static_cast<unsigned short>(cols);
	ioctl(masterFd, TIOCSWINSZ, &size);
}

std::string Shell::currentDirectory() const {
#ifdef __APPLE__
	struct proc_vnodepathinfo info {};
	if (childPid > 0 &&
			proc_pidinfo(childPid, PROC_PIDVNODEPATHINFO, 0, &info, sizeof(info)) == sizeof(info)) {
		return info.pvi_cdir.vip_path;
	}
	return {};
#else
	std::string link = "/proc/" + std::to_string(childPid) + "/cwd";
	std::vector<char> path(4096);
	ssize_t n = readlink(link.c_str(), path.data(), path.size() - 1);
	return n > 0 ? std::string(path.data(), n) : std::string();
#endif
}

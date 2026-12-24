#include "widgets/terminal/core/shell/Shell.h"

#include <algorithm>
#include <cerrno>
#include <csignal>
#include <cstdlib>

#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include <unistd.h>
#include <util.h>

#include "widgets/terminal/core/values/Setting.h"

Shell::~Shell() {
	close();
}

bool Shell::spawn(const std::string &path, const std::vector<std::string> &args) {
	pid = forkpty(&master_fd, nullptr, nullptr, nullptr);

	if (pid == -1) {
		master_fd = -1;
		return false;
	}

	if (pid == 0) {
		std::vector<std::string> arg_copies(args);
		std::vector<char *> argv;
		for (std::string &arg : arg_copies) {
			argv.push_back(arg.data());
		}
		argv.push_back(nullptr);

		setenv("TERM", std::string(TERM_TYPE).c_str(), 1);
		execvp(path.c_str(), argv.data());
		_exit(127);
	}

	fcntl(master_fd, F_SETFL, fcntl(master_fd, F_GETFL) | O_NONBLOCK);
	return true;
}

void Shell::read(std::vector<char> &bytes) {
	if (has_exited) {
		return;
	}
	if (master_fd < 0) {
		has_exited = true;
		return;
	}

	while (true) {
		int available = 0;
		ioctl(master_fd, FIONREAD, &available);
		read_buffer.resize(std::max<std::size_t>(available, MIN_READ_SIZE));

		ssize_t bytes_read = ::read(master_fd, read_buffer.data(), read_buffer.size());
		if (bytes_read > 0) {
			bytes.insert(bytes.end(), read_buffer.begin(), read_buffer.begin() + bytes_read);
			continue;
		}
		if (bytes_read < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
			return;
		}
		if (bytes_read < 0 && errno == EINTR) {
			continue;
		}
		has_exited = true;
		return;
	}
}

void Shell::write(std::string_view bytes) {
	if (master_fd >= 0 && !bytes.empty()) {
		::write(master_fd, bytes.data(), bytes.size());
	}
}

void Shell::setWindowSize(int rows, int cols) {
	if (master_fd < 0) {
		return;
	}

	struct winsize size{};
	size.ws_row = static_cast<unsigned short>(rows);
	size.ws_col = static_cast<unsigned short>(cols);
	ioctl(master_fd, TIOCSWINSZ, &size);
}

void Shell::close() {
	has_exited = true;
	if (pid > 0) {
		kill(pid, SIGKILL);
		waitpid(pid, nullptr, 0);
		pid = -1;
	}
	if (master_fd >= 0) {
		::close(master_fd);
		master_fd = -1;
	}
}

int Shell::fd() const {
	return master_fd;
}

bool Shell::exited() const {
	return has_exited;
}

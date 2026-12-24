#pragma once

#include <string>
#include <string_view>
#include <vector>

#include <sys/types.h>

/*
	Shell owns one child process running on a pseudo terminal. The master
	side is non-blocking: read() returns whatever is available, and writes
	that do not fit are queued and flushed on later calls.
*/
class Shell {
public:
	// spawns the user's login shell; empty command means $SHELL
	Shell(int rows, int cols, const std::string &workingDirectory,
		const std::vector<std::string> &command = {});
	~Shell();

	Shell(const Shell &) = delete;
	Shell &operator=(const Shell &) = delete;

	bool started() const { return masterFd >= 0; }
	// false once the child has exited and all of its output has been read
	bool alive() const { return running; }

	// appends available output to out; returns the number of bytes read
	size_t read(std::string &out, size_t limit);
	void write(std::string_view bytes);
	void flush();
	void resize(int rows, int cols);

	pid_t pid() const { return childPid; }
	int fd() const { return masterFd; }
	std::string currentDirectory() const;

private:
	int masterFd = -1;
	pid_t childPid = -1;
	bool running = false;
	std::string pendingOutput;
	std::vector<char> readBuffer;
};

inline constexpr size_t SHELL_READ_CHUNK = 64 * 1024;
inline constexpr const char *DEFAULT_SHELL = "/bin/zsh";
inline constexpr const char *TERM_NAME = "xterm-256color";
inline constexpr const char *DEFAULT_LANG = "en_US.UTF-8";

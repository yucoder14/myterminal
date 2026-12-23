#ifndef MYTERMINAL_SHELL_H
#define MYTERMINAL_SHELL_H

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

class Shell {
public:
	Shell() = default;
	~Shell();
	Shell(const Shell &) = delete;
	Shell &operator=(const Shell &) = delete;

	bool spawn(const std::string &path, const std::vector<std::string> &args);
	void read(std::vector<char> &bytes);
	void write(std::string_view bytes);
	void setWindowSize(int rows, int cols);
	void close();
	int fd() const;
	bool exited() const;

	static constexpr std::size_t MIN_READ_SIZE = 4096;

private:
	int master_fd = -1;
	int pid = -1;
	bool has_exited = false;
	std::vector<char> read_buffer;
};

#endif

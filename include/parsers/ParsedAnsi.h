#ifndef MYTERMINAL_PARSEDANSI_H
#define MYTERMINAL_PARSEDANSI_H

#include <cstddef>
#include <string>
#include <vector>

class ParsedAnsi {
public:
	explicit ParsedAnsi(const std::string &csi);

	char mode() const;
	bool isPrivate() const;
	bool isSet() const;
	const std::vector<int> &args() const;
	int arg(std::size_t index, int fallback) const;
	int count() const;
	int position(std::size_t index) const;

private:
	bool private_mode = false;
	bool set_mode = false;
	char final_char = 0;
	std::vector<int> params;
};

#endif

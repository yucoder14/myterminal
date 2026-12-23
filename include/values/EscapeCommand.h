#ifndef MYTERMINAL_ESCAPECOMMAND_H
#define MYTERMINAL_ESCAPECOMMAND_H

enum class EscapeCommand : char {
	SAVE_CURSOR = '7',
	RESTORE_CURSOR = '8',
	INDEX = 'D',
	NEXT_LINE = 'E',
	REVERSE_INDEX = 'M'
};

#endif

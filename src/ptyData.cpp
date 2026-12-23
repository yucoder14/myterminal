#include "ptyData.h"

#include <cctype>

void getPtyData(PtyData *data, char b, std::vector<char> *tmp, bool *esc, bool *csi) {
	switch (b) {
		case BELL_CHAR:	
			data->type = BELL;
			break;
		case BACKSPACE_CHAR:  
			data->type = BACKSPACE;
			break;
		case TAB_CHAR: 
			data->type = TAB;
			break;
		case NEWLINE_CHAR: 
			data->type = NEWLINE;
			break;
		case CARRIAGE_CHAR:
			data->type = CARRIAGE;
			break;
		case ESCAPE_CHAR: 
			*esc = true;
			break;
		default:
			if (*esc) {
				if (b == '[') {
					*csi = true;
					*esc = false;
				} else {
					*esc = false;
					data->type = ESCAPE;
					data->ansicode.push_back(b);
				}
			} else if (*csi) {
				tmp->push_back(b);
				if (std::isalpha(static_cast<unsigned char>(b)) || b == '@') {
					*csi = false;
					data->type = ANSI;
					data->ansicode.swap(*tmp);
					tmp->clear();
				}
			} else {
				data->type = PRINTABLE;
				data->keycode = b;
			}
			break;
	}
}	

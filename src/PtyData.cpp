#include "PtyData.h"

#include <cctype>

void getPtyData(PtyData *data, char b, std::vector<char> *tmp, bool *esc, bool *csi) {
	switch (b) {
		case BELL_CHAR:	
			data->type = PtyDataType::BELL;
			break;
		case BACKSPACE_CHAR:  
			data->type = PtyDataType::BACKSPACE;
			break;
		case TAB_CHAR: 
			data->type = PtyDataType::TAB;
			break;
		case NEWLINE_CHAR: 
			data->type = PtyDataType::NEWLINE;
			break;
		case CARRIAGE_CHAR:
			data->type = PtyDataType::CARRIAGE;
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
					data->type = PtyDataType::ESCAPE;
					data->ansicode.push_back(b);
				}
			} else if (*csi) {
				tmp->push_back(b);
				if (std::isalpha(static_cast<unsigned char>(b)) || b == '@') {
					*csi = false;
					data->type = PtyDataType::ANSI;
					data->ansicode.swap(*tmp);
					tmp->clear();
				}
			} else {
				data->type = PtyDataType::PRINTABLE;
				data->keycode = b;
			}
			break;
	}
}	

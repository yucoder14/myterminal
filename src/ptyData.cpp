#include "ptyData.h"

void GetPtyData(PtyData *data, char b, vector<char> *tmp, bool *ESC, bool *CSI) {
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
		case CARRAIGE_CHAR:
			data->type = CARRAIGE;
			break;
		case ESCAPE_CHAR: 
			*ESC = true;
			break;
		default:
			if (*ESC) {
				if (b == '[') {
					*CSI = true;
					*ESC = false;
				} else {
					*ESC = false;
					data->type = ESCAPE;
					data->ansicode.push_back(b);
				}
			} else if (*CSI) {
				tmp->push_back(b);
				if (isalpha(static_cast<unsigned char>(b)) || b == '@') {
					*CSI = false;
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

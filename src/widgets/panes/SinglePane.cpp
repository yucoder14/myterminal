#include "widgets/panes/SinglePane.h"

wxTerminal *SinglePane::activeTerminal() {
	return terminals.empty() ? nullptr : terminals.front().get();
}

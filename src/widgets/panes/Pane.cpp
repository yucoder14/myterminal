#include "widgets/panes/Pane.h"

#include <algorithm>

void Pane::SetFocus() {
	wxTerminal *terminal = activeTerminal();
	if (terminal) {
		terminal->SetFocus();
	} else {
		wxWindow::SetFocus();
	}
}

void Pane::onTerminalCloseRequest(wxCommandEvent &event) {
	wxObject *closed = event.GetEventObject();
	auto terminal = std::find_if(terminals.begin(), terminals.end(),
			[closed](const std::unique_ptr<wxTerminal, WindowDestroyer> &t) { return t.get() == closed; });
	if (terminal == terminals.end()) {
		return;
	}
	terminals.erase(terminal);

	if (terminals.empty()) {
		wxCommandEvent request(EVT_PAGE_CLOSE_REQUEST);
		request.SetEventObject(this);
		wxPostEvent(this, request);
	}
}

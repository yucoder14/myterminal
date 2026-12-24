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

void Pane::closeActive() {
	wxTerminal *terminal = activeTerminal();
	if (terminal == nullptr) {
		return;
	}
	wxCommandEvent request(EVT_TERMINAL_CLOSE_REQUEST);
	request.SetEventObject(terminal);
	wxPostEvent(this, request);
}

void Pane::split(Orientation WXUNUSED(orientation)) {
}

void Pane::terminalRemoved(wxTerminal &WXUNUSED(terminal)) {
}

void Pane::onTerminalCloseRequest(wxCommandEvent &event) {
	wxObject *closed = event.GetEventObject();
	auto terminal = std::find_if(terminals.begin(), terminals.end(),
			[closed](const std::unique_ptr<wxTerminal, WindowDestroyer> &t) { return t.get() == closed; });
	if (terminal == terminals.end()) {
		return;
	}
	terminalRemoved(**terminal);
	terminals.erase(terminal);

	if (terminals.empty()) {
		wxCommandEvent request(EVT_PAGE_CLOSE_REQUEST);
		request.SetEventObject(this);
		wxPostEvent(this, request);
	}
}

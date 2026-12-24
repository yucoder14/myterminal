#ifndef MYTERMINAL_PANE_H
#define MYTERMINAL_PANE_H

#include <memory>
#include <vector>

#include <wx/wx.h>

#include "widgets/Events.h"
#include "widgets/WindowDestroyer.h"
#include "widgets/panes/core/Panes.h"
#include "widgets/terminal/wxTerminal.h"

class Pane : public wxWindow {
public:
	explicit Pane(wxWindow *parent)
	: wxWindow(parent, wxID_ANY) {
		Bind(EVT_TERMINAL_CLOSE_REQUEST, &Pane::onTerminalCloseRequest, this);
	}

	void SetFocus() override;
	virtual wxTerminal *activeTerminal() = 0;
	void closeActive();
	virtual void split(Orientation orientation);

protected:
	virtual void terminalRemoved(wxTerminal &terminal);

	std::vector<std::unique_ptr<wxTerminal, WindowDestroyer>> terminals;

private:
	void onTerminalCloseRequest(wxCommandEvent &event);
};

#endif

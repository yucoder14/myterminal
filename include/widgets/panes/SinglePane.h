#ifndef MYTERMINAL_SINGLEPANE_H
#define MYTERMINAL_SINGLEPANE_H

#include <memory>
#include <utility>

#include <wx/wx.h>

#include "widgets/WindowDestroyer.h"
#include "widgets/panes/Pane.h"
#include "widgets/terminal/wxTerminal.h"

class SinglePane : public Pane {
public:
	explicit SinglePane(wxWindow *parent)
	: Pane(parent) {
		SetSizer(std::make_unique<wxBoxSizer>(wxVERTICAL).release());
		std::unique_ptr<wxTerminal, WindowDestroyer> terminal =
				std::make_unique<wxTerminal>(this, wxID_ANY, wxDefaultPosition, wxDefaultSize);
		GetSizer()->Add(terminal.get(), 1, wxEXPAND);
		terminals.push_back(std::move(terminal));
	}

	wxTerminal *activeTerminal() override;
};

#endif

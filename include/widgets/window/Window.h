#ifndef MYTERMINAL_WINDOW_H
#define MYTERMINAL_WINDOW_H

#include <wx/wx.h>

#include "widgets/terminal/wxTerminal.h"

class Window : public wxFrame {
public:
	Window(const wxString &title);

private:
	wxTerminal *term;
};

#endif

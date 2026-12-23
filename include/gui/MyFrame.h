#ifndef MYTERMINAL_MYFRAME_H
#define MYTERMINAL_MYFRAME_H

#include <wx/wx.h>

#include "gui/wxTerminal.h"

class MyFrame : public wxFrame {
public:
	MyFrame(const wxString &title);

private:
	wxTerminal *term;
};

#endif

#ifndef MYTERMINAL_FRAME_H
#define MYTERMINAL_FRAME_H

#include <wx/wx.h>

#include "terminal.h"

class MyFrame : public wxFrame {
public:
	MyFrame(const wxString &title);

private:
	Terminal *term;
};

#endif

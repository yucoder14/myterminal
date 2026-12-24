#ifndef MYTERMINAL_MYTERMINALAPP_H
#define MYTERMINAL_MYTERMINALAPP_H

#include <wx/wx.h>

class MyTerminalApp : public wxApp {
public:
	virtual bool OnInit();
};

DECLARE_APP(MyTerminalApp)

#endif

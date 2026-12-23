#ifndef MYTERMINAL_MAIN_H
#define MYTERMINAL_MAIN_H

#include <wx/wx.h>

class MyApp : public wxApp {
public:
	virtual bool OnInit();
};

DECLARE_APP(MyApp)

#endif

#ifndef MYTERMINAL_MYAPP_H
#define MYTERMINAL_MYAPP_H

#include <wx/wx.h>

class MyApp : public wxApp {
public:
	virtual bool OnInit();
};

DECLARE_APP(MyApp)

#endif

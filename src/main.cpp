#include <csignal>
#include <cstdlib>

#include <wx/app.h>

#include "MainFrame.h"

class MyApp : public wxApp {
public:
	bool OnInit() override {
		// a write to a pty whose shell has gone must not kill the app
		signal(SIGPIPE, SIG_IGN);

		const char *home = getenv("HOME");
		auto *frame = new MainFrame(home ? home : "");
		frame->Show(true);
		return true;
	}
};

wxIMPLEMENT_APP(MyApp);

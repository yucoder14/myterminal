#include "MyTerminalApp.h"
#include "widgets/window/Window.h"

IMPLEMENT_APP(MyTerminalApp)

bool MyTerminalApp::OnInit() {
	MyTerminalApp &main_app = wxGetApp();

	Window *frame = new Window(wxT("Test"));

	frame->Show(true);

	return true;
}	

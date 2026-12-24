#ifndef MYTERMINAL_MYTERMINALAPP_H
#define MYTERMINAL_MYTERMINALAPP_H

#include <memory>
#include <vector>

#include <wx/wx.h>

#include "widgets/terminal/wxTerminal.h"

struct WindowDestroyer {
	WindowDestroyer() = default;
	template <typename Window>
	WindowDestroyer(const std::default_delete<Window> &) {}

	void operator()(wxWindow *window) const;
};

template <typename Container>
class MyTerminalApp : public wxApp {
public:
	bool OnInit() override;

private:
	struct AppWindow {
		std::unique_ptr<wxFrame, WindowDestroyer> frame;
		Container *pages;
		std::vector<std::unique_ptr<wxTerminal, WindowDestroyer>> terminals;
	};

	void newWindow();
	void newTerminal(Container &pages);
	void newTab(Container &pages);
	void closeWindow(wxFrame &frame);
	void closeAllWindows();
	void bindMenu(wxFrame &frame, Container &pages);
	std::unique_ptr<wxMenuBar> makeMenuBar() const;
	void onPageRemoved(wxCommandEvent &event);
	void onPagesEmpty(wxCommandEvent &event);
	AppWindow *findWindow(const wxObject *pages);

	std::vector<AppWindow> windows;
};

#define MYTERMINAL_MYTERMINALAPP_TEMPLATE
#include "MyTerminalApp.cpp"

#endif

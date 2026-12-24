#ifndef MYTERMINAL_MYTERMINALAPP_H
#define MYTERMINAL_MYTERMINALAPP_H

#include <memory>
#include <string_view>
#include <vector>

#include <wx/wx.h>

#include "widgets/WindowDestroyer.h"
#include "widgets/pages/Pages.h"
#include "widgets/panes/Pane.h"

class MyTerminalApp : public wxApp {
public:
	bool OnInit() override;

	static constexpr std::string_view SINGLE_PAGE_FLAG = "--single";

private:
	struct AppWindow {
		std::unique_ptr<wxFrame, WindowDestroyer> frame;
		Pages<Pane> *pages;
		std::vector<std::unique_ptr<Pane, WindowDestroyer>> panes;
	};

	void newWindow();
	void newPane(Pages<Pane> &pages);
	void newTab(Pages<Pane> &pages);
	void closeWindow(wxFrame &frame);
	void closeAllWindows();
	void bindMenu(wxFrame &frame, Pages<Pane> &pages);
	std::unique_ptr<wxMenuBar> makeMenuBar() const;
	std::unique_ptr<Pages<Pane>> makePages(wxWindow &frame) const;
	void onPageRemoved(wxCommandEvent &event);
	void onPagesEmpty(wxCommandEvent &event);
	AppWindow *findWindow(const wxObject *pages);

	std::vector<AppWindow> windows;
	bool single_page = false;
};

#endif

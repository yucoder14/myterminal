#include "MyTerminalApp.h"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <utility>

#include "Menu.h"
#include "widgets/Events.h"
#include "widgets/pages/Books.h"
#include "widgets/pages/SinglePage.h"
#include "widgets/panes/MultiPane.h"
#include "widgets/panes/SinglePane.h"

bool MyTerminalApp::OnInit() {
	for (int i = 1; i < argc; ++i) {
		if (argv[i].ToStdString() == SINGLE_PAGE_FLAG) {
			single_page = true;
		}
	}

	Bind(EVT_PAGE_REMOVED, &MyTerminalApp::onPageRemoved, this);
	Bind(EVT_PAGES_EMPTY, &MyTerminalApp::onPagesEmpty, this);
	Bind(wxEVT_MENU, [this](wxCommandEvent &) { newWindow(); }, ID_NEW_WINDOW);
	Bind(wxEVT_MENU, [this](wxCommandEvent &) { closeAllWindows(); }, wxID_EXIT);

	newWindow();
	return true;
}

void MyTerminalApp::newWindow() {
	std::unique_ptr<wxFrame, WindowDestroyer> frame =
			std::make_unique<wxFrame>(nullptr, wxID_ANY, wxT("myterminal"), wxDefaultPosition, wxSize(600, 400));
	std::unique_ptr<Pages<Pane>> owned_pages = makePages(*frame);
	Pages<Pane> &pages = *owned_pages;

	std::unique_ptr<wxBoxSizer> sizer = std::make_unique<wxBoxSizer>(wxVERTICAL);
	sizer->Add(&owned_pages.release()->window(), 1, wxEXPAND);
	frame->SetSizer(sizer.release());
	frame->SetMenuBar(makeMenuBar().release());

	bindMenu(*frame, pages);
	frame->Show(true);
	windows.push_back(AppWindow{std::move(frame), &pages, {}});

	newPane(pages);
}

void MyTerminalApp::newPane(Pages<Pane> &pages) {
	AppWindow *window = findWindow(&pages.window());
	if (!window) {
		return;
	}
	if (single_page) {
		window->panes.emplace_back(pages.addPage<SinglePane>(wxT("bash")));
	} else {
		window->panes.emplace_back(pages.addPage<MultiPane>(wxT("bash")));
	}
}

void MyTerminalApp::newTab(Pages<Pane> &pages) {
	if (pages.multiplePages()) {
		newPane(pages);
	} else {
		newWindow();
	}
}

void MyTerminalApp::closeWindow(wxFrame &frame) {
	auto window = std::find_if(windows.begin(), windows.end(),
			[&frame](const AppWindow &w) { return w.frame.get() == &frame; });
	if (window == windows.end()) {
		return;
	}

	window->pages->closeAll();
	windows.erase(window);
}

void MyTerminalApp::closeAllWindows() {
	std::vector<wxFrame *> frames;
	for (const AppWindow &window : windows) {
		frames.push_back(window.frame.get());
	}
	for (wxFrame *frame : frames) {
		frame->Close(true);
	}
}

void MyTerminalApp::bindMenu(wxFrame &frame, Pages<Pane> &pages) {
	frame.Bind(wxEVT_CLOSE_WINDOW, [this, &frame](wxCloseEvent &) { closeWindow(frame); });
	frame.Bind(wxEVT_MENU, [this, &pages](wxCommandEvent &) { newTab(pages); }, ID_NEW_TAB);
	frame.Bind(wxEVT_MENU, [&pages](wxCommandEvent &) {
		Pane *pane = pages.current();
		if (pane != nullptr) {
			pane->closeActive();
		}
	}, ID_CLOSE_PANE);
	frame.Bind(wxEVT_MENU, [&pages](wxCommandEvent &) {
		Pane *pane = pages.current();
		if (pane != nullptr) {
			pane->split(Orientation::STACKED);
		}
	}, ID_SPLIT_STACKED);
	frame.Bind(wxEVT_MENU, [&pages](wxCommandEvent &) {
		Pane *pane = pages.current();
		if (pane != nullptr) {
			pane->split(Orientation::SIDE_BY_SIDE);
		}
	}, ID_SPLIT_SIDE_BY_SIDE);
	frame.Bind(wxEVT_MENU, [&pages](wxCommandEvent &) { pages.selectNext(); }, ID_NEXT_TAB);
	frame.Bind(wxEVT_MENU, [&pages](wxCommandEvent &) { pages.selectPrevious(); }, ID_PREV_TAB);
	for (std::size_t i = 0; i < TAB_SHORTCUTS; ++i) {
		frame.Bind(wxEVT_MENU, [&pages, i](wxCommandEvent &) { pages.select(i); },
				ID_SELECT_TAB_FIRST + static_cast<int>(i));
	}
}

std::unique_ptr<wxMenuBar> MyTerminalApp::makeMenuBar() const {
	std::unique_ptr<wxMenu> shell_menu = std::make_unique<wxMenu>();
	shell_menu->Append(ID_NEW_TAB, wxT("New Tab\tCtrl+T"));
	shell_menu->Append(ID_NEW_WINDOW, wxT("New Window\tCtrl+N"));
	shell_menu->AppendSeparator();
	shell_menu->Append(ID_SPLIT_STACKED, wxT("Split Top and Bottom"));
	shell_menu->Append(ID_SPLIT_SIDE_BY_SIDE, wxT("Split Side by Side"));
	shell_menu->AppendSeparator();
	shell_menu->Append(ID_CLOSE_PANE, wxT("Close\tCtrl+W"));
	shell_menu->Append(wxID_EXIT);

	std::unique_ptr<wxMenu> window_menu = std::make_unique<wxMenu>();
	window_menu->Append(ID_NEXT_TAB, wxT("Next Tab\tCtrl+}"));
	window_menu->Append(ID_PREV_TAB, wxT("Previous Tab\tCtrl+{"));
	window_menu->AppendSeparator();
	for (std::size_t i = 0; i < TAB_SHORTCUTS; ++i) {
		window_menu->Append(ID_SELECT_TAB_FIRST + static_cast<int>(i),
				wxString::Format(wxT("Tab %zu\tCtrl+%zu"), i + 1, i + 1));
	}

	std::unique_ptr<wxMenuBar> menu_bar = std::make_unique<wxMenuBar>();
	menu_bar->Append(shell_menu.release(), wxT("&Shell"));
	menu_bar->Append(window_menu.release(), wxT("&Window"));
	return menu_bar;
}

std::unique_ptr<Pages<Pane>> MyTerminalApp::makePages(wxWindow &frame) const {
	if (single_page) {
		return std::make_unique<SinglePage<Pane>>(&frame);
	}
	return std::make_unique<Books<Pane>>(&frame);
}

void MyTerminalApp::onPageRemoved(wxCommandEvent &event) {
	wxWindow *page = static_cast<wxWindow *>(event.GetEventObject());
	AppWindow *window = findWindow(page->GetParent());
	if (!window) {
		return;
	}

	auto pane = std::find_if(window->panes.begin(), window->panes.end(),
			[page](const std::unique_ptr<Pane, WindowDestroyer> &p) { return p.get() == page; });
	if (pane != window->panes.end()) {
		window->panes.erase(pane);
	}
}

void MyTerminalApp::onPagesEmpty(wxCommandEvent &event) {
	AppWindow *window = findWindow(event.GetEventObject());
	if (window) {
		window->frame->Close(true);
	}
}

MyTerminalApp::AppWindow *MyTerminalApp::findWindow(const wxObject *pages) {
	auto window = std::find_if(windows.begin(), windows.end(),
			[pages](const AppWindow &w) { return &w.pages->window() == pages; });
	return window == windows.end() ? nullptr : &*window;
}

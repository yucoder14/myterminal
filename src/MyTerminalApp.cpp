#ifdef MYTERMINAL_MYTERMINALAPP_TEMPLATE

#include "MyTerminalApp.h"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <utility>

#include "Menu.h"
#include "widgets/Events.h"

template <typename Container>
bool MyTerminalApp<Container>::OnInit() {
	Bind(EVT_PAGE_REMOVED, &MyTerminalApp::onPageRemoved, this);
	Bind(EVT_PAGES_EMPTY, &MyTerminalApp::onPagesEmpty, this);
	Bind(wxEVT_MENU, [this](wxCommandEvent &) { newWindow(); }, ID_NEW_WINDOW);
	Bind(wxEVT_MENU, [this](wxCommandEvent &) { closeAllWindows(); }, wxID_EXIT);

	newWindow();
	return true;
}

template <typename Container>
void MyTerminalApp<Container>::newWindow() {
	std::unique_ptr<wxFrame, WindowDestroyer> frame =
			std::make_unique<wxFrame>(nullptr, wxID_ANY, wxT("myterminal"), wxDefaultPosition, wxSize(600, 400));
	std::unique_ptr<Container> owned_pages = std::make_unique<Container>(frame.get());
	Container &pages = *owned_pages;

	std::unique_ptr<wxBoxSizer> sizer = std::make_unique<wxBoxSizer>(wxVERTICAL);
	sizer->Add(owned_pages.release(), 1, wxEXPAND);
	frame->SetSizer(sizer.release());
	frame->SetMenuBar(makeMenuBar().release());

	bindMenu(*frame, pages);
	frame->Show(true);
	windows.push_back(AppWindow{std::move(frame), &pages, {}});

	newTerminal(pages);
}

template <typename Container>
void MyTerminalApp<Container>::newTerminal(Container &pages) {
	AppWindow *window = findWindow(&pages);
	if (window) {
		window->terminals.emplace_back(pages.addPage(wxT("bash"), wxID_ANY, wxDefaultPosition, wxDefaultSize));
	}
}

template <typename Container>
void MyTerminalApp<Container>::newTab(Container &pages) {
	if constexpr (Container::MULTIPLE_PAGES) {
		newTerminal(pages);
	} else {
		newWindow();
	}
}

template <typename Container>
void MyTerminalApp<Container>::closeWindow(wxFrame &frame) {
	auto window = std::find_if(windows.begin(), windows.end(),
			[&frame](const AppWindow &w) { return w.frame.get() == &frame; });
	if (window == windows.end()) {
		return;
	}

	window->pages->closeAll();
	windows.erase(window);
}

template <typename Container>
void MyTerminalApp<Container>::closeAllWindows() {
	std::vector<wxFrame *> frames;
	for (const AppWindow &window : windows) {
		frames.push_back(window.frame.get());
	}
	for (wxFrame *frame : frames) {
		frame->Close(true);
	}
}

template <typename Container>
void MyTerminalApp<Container>::bindMenu(wxFrame &frame, Container &pages) {
	frame.Bind(wxEVT_CLOSE_WINDOW, [this, &frame](wxCloseEvent &) { closeWindow(frame); });
	frame.Bind(wxEVT_MENU, [this, &pages](wxCommandEvent &) { newTab(pages); }, ID_NEW_TAB);
	frame.Bind(wxEVT_MENU, [&pages](wxCommandEvent &) { pages.closeCurrent(); }, ID_CLOSE_TAB);
	frame.Bind(wxEVT_MENU, [&pages](wxCommandEvent &) { pages.selectNext(); }, ID_NEXT_TAB);
	frame.Bind(wxEVT_MENU, [&pages](wxCommandEvent &) { pages.selectPrevious(); }, ID_PREV_TAB);
	for (std::size_t i = 0; i < TAB_SHORTCUTS; ++i) {
		frame.Bind(wxEVT_MENU, [&pages, i](wxCommandEvent &) { pages.select(i); },
				ID_SELECT_TAB_FIRST + static_cast<int>(i));
	}
}

template <typename Container>
std::unique_ptr<wxMenuBar> MyTerminalApp<Container>::makeMenuBar() const {
	std::unique_ptr<wxMenu> shell_menu = std::make_unique<wxMenu>();
	shell_menu->Append(ID_NEW_TAB, wxT("New Tab\tCtrl+T"));
	shell_menu->Append(ID_NEW_WINDOW, wxT("New Window\tCtrl+N"));
	shell_menu->AppendSeparator();
	shell_menu->Append(ID_CLOSE_TAB, wxT("Close Tab\tCtrl+W"));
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

template <typename Container>
void MyTerminalApp<Container>::onPageRemoved(wxCommandEvent &event) {
	wxWindow *page = static_cast<wxWindow *>(event.GetEventObject());
	AppWindow *window = findWindow(page->GetParent());
	if (!window) {
		return;
	}

	auto terminal = std::find_if(window->terminals.begin(), window->terminals.end(),
			[page](const std::unique_ptr<wxTerminal, WindowDestroyer> &t) { return t.get() == page; });
	if (terminal != window->terminals.end()) {
		window->terminals.erase(terminal);
	}
}

template <typename Container>
void MyTerminalApp<Container>::onPagesEmpty(wxCommandEvent &event) {
	AppWindow *window = findWindow(event.GetEventObject());
	if (window) {
		window->frame->Close(true);
	}
}

template <typename Container>
typename MyTerminalApp<Container>::AppWindow *MyTerminalApp<Container>::findWindow(const wxObject *pages) {
	auto window = std::find_if(windows.begin(), windows.end(),
			[pages](const AppWindow &w) { return w.pages == pages; });
	return window == windows.end() ? nullptr : &*window;
}

#else

#include "MyTerminalApp.h"

void WindowDestroyer::operator()(wxWindow *window) const {
	window->Destroy();
}

#endif

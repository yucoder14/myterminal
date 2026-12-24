#ifdef MYTERMINAL_MYTERMINALAPP_TEMPLATE

#include "MyTerminalApp.h"

#include <algorithm>
#include <cstddef>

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
	wxFrame *frame = new wxFrame(nullptr, wxID_ANY, wxT("myterminal"), wxDefaultPosition, wxSize(600, 400));
	Container *pages = new Container(frame);

	wxBoxSizer *sizer = new wxBoxSizer(wxVERTICAL);
	sizer->Add(pages, 1, wxEXPAND);
	frame->SetSizer(sizer);
	frame->SetMenuBar(makeMenuBar());

	windows.push_back(AppWindow{std::unique_ptr<wxFrame, WindowDestroyer>(frame), pages});
	bindMenu(*frame, *pages);

	frame->Show(true);
	newTerminal(*pages);
}

template <typename Container>
void MyTerminalApp<Container>::newTerminal(Container &pages) {
	wxTerminal &terminal = pages.addPage(wxT("bash"), wxID_ANY, wxDefaultPosition, wxDefaultSize);
	terminals.emplace_back(&terminal);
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
wxMenuBar *MyTerminalApp<Container>::makeMenuBar() const {
	wxMenu *shell_menu = new wxMenu;
	shell_menu->Append(ID_NEW_TAB, wxT("New Tab\tCtrl+T"));
	shell_menu->Append(ID_NEW_WINDOW, wxT("New Window\tCtrl+N"));
	shell_menu->AppendSeparator();
	shell_menu->Append(ID_CLOSE_TAB, wxT("Close Tab\tCtrl+W"));
	shell_menu->Append(wxID_EXIT);

	wxMenu *window_menu = new wxMenu;
	window_menu->Append(ID_NEXT_TAB, wxT("Next Tab\tCtrl+}"));
	window_menu->Append(ID_PREV_TAB, wxT("Previous Tab\tCtrl+{"));
	window_menu->AppendSeparator();
	for (std::size_t i = 0; i < TAB_SHORTCUTS; ++i) {
		window_menu->Append(ID_SELECT_TAB_FIRST + static_cast<int>(i),
				wxString::Format(wxT("Tab %zu\tCtrl+%zu"), i + 1, i + 1));
	}

	wxMenuBar *menu_bar = new wxMenuBar;
	menu_bar->Append(shell_menu, wxT("&Shell"));
	menu_bar->Append(window_menu, wxT("&Window"));
	return menu_bar;
}

template <typename Container>
void MyTerminalApp<Container>::onPageRemoved(wxCommandEvent &event) {
	wxObject *page = event.GetEventObject();
	auto terminal = std::find_if(terminals.begin(), terminals.end(),
			[page](const std::unique_ptr<wxTerminal, WindowDestroyer> &t) { return t.get() == page; });
	if (terminal != terminals.end()) {
		terminals.erase(terminal);
	}
}

template <typename Container>
void MyTerminalApp<Container>::onPagesEmpty(wxCommandEvent &event) {
	wxObject *pages = event.GetEventObject();
	auto window = std::find_if(windows.begin(), windows.end(),
			[pages](const AppWindow &w) { return w.pages == pages; });
	if (window != windows.end()) {
		window->frame->Close(true);
	}
}

#else

#include "MyTerminalApp.h"

void WindowDestroyer::operator()(wxWindow *window) const {
	window->Destroy();
}

#endif

#include "MainFrame.h"

#include <wx/menu.h>
#include <wx/sizer.h>

#include "TabPage.h"
#include "TerminalPane.h"
#include "values/Menu.h"

MainFrame::MainFrame(const std::string &workingDirectory)
: wxFrame(nullptr, wxID_ANY, "myterminal", wxDefaultPosition, wxSize(INITIAL_WIDTH, INITIAL_HEIGHT)) {
	notebook = new wxAuiNotebook(this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
		wxAUI_NB_TOP | wxAUI_NB_TAB_MOVE | wxAUI_NB_SCROLL_BUTTONS | wxAUI_NB_CLOSE_ON_ALL_TABS |
		wxAUI_NB_MIDDLE_CLICK_CLOSE);
	auto *sizer = new wxBoxSizer(wxVERTICAL);
	sizer->Add(notebook, 1, wxEXPAND);
	SetSizer(sizer);

	buildMenus();
	Bind(wxEVT_CHAR_HOOK, &MainFrame::OnCharHook, this);
	Bind(wxEVT_MENU, &MainFrame::OnMenu, this);
	notebook->Bind(wxEVT_AUINOTEBOOK_PAGE_CHANGED, &MainFrame::OnPageChanged, this);
	notebook->Bind(wxEVT_AUINOTEBOOK_PAGE_CLOSE, &MainFrame::OnPageClose, this);

	newTab(workingDirectory);
}

void MainFrame::buildMenus() {
	auto *shell = new wxMenu;
	shell->Append(ID_NEW_WINDOW, "New Window\tCtrl+N");
	shell->Append(ID_NEW_TAB, "New Tab\tCtrl+T");
	shell->AppendSeparator();
	// Option shortcuts are handled in OnCharHook, so they are only named here
	shell->Append(ID_SPLIT_HORIZONTAL, "Split Horizontally  (Option+\")");
	shell->Append(ID_SPLIT_VERTICAL, "Split Vertically  (Option+:)");
	shell->AppendSeparator();
	shell->Append(ID_CLOSE_PANE, "Close Pane\tCtrl+W");
	shell->Append(ID_CLOSE_TAB, "Close Tab\tCtrl+Shift+W");

	auto *edit = new wxMenu;
	edit->Append(wxID_COPY, "Copy\tCtrl+C");
	edit->Append(wxID_PASTE, "Paste\tCtrl+V");
	edit->AppendSeparator();
	edit->Append(ID_CLEAR_SCROLLBACK, "Clear Scrollback\tCtrl+K");

	auto *window = new wxMenu;
	window->Append(ID_TOGGLE_SYNC, "Toggle Pane Sync  (Option+S)");
	window->AppendSeparator();
	window->Append(ID_NEXT_TAB, "Next Tab\tCtrl+Shift+]");
	window->Append(ID_PREVIOUS_TAB, "Previous Tab\tCtrl+Shift+[");

	auto *bar = new wxMenuBar;
	bar->Append(shell, "Shell");
	bar->Append(edit, "Edit");
	bar->Append(window, "Window");
	SetMenuBar(bar);
}

/*** Tabs *************************************************************/

void MainFrame::newTab(const std::string &workingDirectory) {
	auto *tab = new TabPage(notebook, workingDirectory);
	tab->onTitleChanged = [this](TabPage *) { updateTitles(); };
	tab->onEmpty = [this](TabPage *t) { CallAfter([this, t] { closeTab(t); }); };
	notebook->AddPage(tab, "shell", true);
	tab->focusCurrentPane();
	updateTitles();
}

void MainFrame::closeTab(TabPage *tab) {
	int index = notebook->GetPageIndex(tab);
	if (index == wxNOT_FOUND) return;
	notebook->DeletePage(index);
	if (notebook->GetPageCount() == 0) {
		Close();
		return;
	}
	if (TabPage *current = currentTab()) current->focusCurrentPane();
	updateTitles();
}

TabPage *MainFrame::currentTab() const {
	int index = notebook->GetSelection();
	return index == wxNOT_FOUND ? nullptr : static_cast<TabPage *>(notebook->GetPage(index));
}

void MainFrame::updateTitles() {
	for (size_t i = 0; i < notebook->GetPageCount(); i++) {
		auto *tab = static_cast<TabPage *>(notebook->GetPage(i));
		wxString title = wxString::FromUTF8(tab->title());
		if (notebook->GetPageText(i) != title) notebook->SetPageText(i, title);
	}
	if (TabPage *tab = currentTab()) SetTitle(wxString::FromUTF8(tab->title()));
}

void MainFrame::OnPageChanged(wxAuiNotebookEvent &event) {
	if (TabPage *tab = currentTab()) tab->focusCurrentPane();
	updateTitles();
	event.Skip();
}

void MainFrame::OnPageClose(wxAuiNotebookEvent &event) {
	// the notebook deletes the page itself; close the window after the last one
	if (notebook->GetPageCount() <= 1) {
		CallAfter([this] { Close(); });
	}
	event.Skip();
}

/*** Commands *********************************************************/

void MainFrame::OnMenu(wxCommandEvent &event) {
	TabPage *tab = currentTab();
	TerminalPane *pane = tab ? tab->focusedPane() : nullptr;
	std::string directory = pane ? pane->currentDirectory() : std::string();

	switch (event.GetId()) {
		case ID_NEW_WINDOW: {
			auto *frame = new MainFrame(directory);
			frame->Show();
			break;
		}
		case ID_NEW_TAB:
			newTab(directory);
			break;
		case ID_CLOSE_PANE:
			if (tab) tab->closeFocusedPane();
			break;
		case ID_CLOSE_TAB:
			if (tab) CallAfter([this, tab] { closeTab(tab); });
			break;
		case ID_SPLIT_HORIZONTAL:
			if (tab) tab->split(Orientation::HORIZONTAL);
			break;
		case ID_SPLIT_VERTICAL:
			if (tab) tab->split(Orientation::VERTICAL);
			break;
		case ID_TOGGLE_SYNC:
			if (tab) tab->toggleSync();
			break;
		case ID_NEXT_TAB:
			notebook->AdvanceSelection(true);
			break;
		case ID_PREVIOUS_TAB:
			notebook->AdvanceSelection(false);
			break;
		case ID_CLEAR_SCROLLBACK:
			if (pane) pane->clearScrollback();
			break;
		case wxID_COPY:
			if (pane) pane->copySelection();
			break;
		case wxID_PASTE:
			if (pane) pane->paste();
			break;
		default:
			event.Skip();
			break;
	}
}

/*** Keyboard shortcuts ***********************************************/

std::optional<Direction> MainFrame::arrowDirection(int key) const {
	switch (key) {
		case WXK_UP: return Direction::UP;
		case WXK_DOWN: return Direction::DOWN;
		case WXK_LEFT: return Direction::LEFT;
		case WXK_RIGHT: return Direction::RIGHT;
		default: return std::nullopt;
	}
}

/*
	Every key reaches the frame first. Pane shortcuts are taken here; all
	other keys go on to the focused pane. An arrow shortcut with no pane in
	that direction is passed on too, so programs still get Option/Shift+arrow.
*/
void MainFrame::OnCharHook(wxKeyEvent &event) {
	TabPage *tab = currentTab();
	int key = event.GetKeyCode();
	int modifiers = event.GetModifiers();
	if (!tab) {
		event.Skip();
		return;
	}

	if (auto direction = arrowDirection(key)) {
		if (modifiers == wxMOD_ALT && tab->moveFocus(*direction)) return;
		if (modifiers == wxMOD_SHIFT && tab->extendSelection(*direction)) return;
		event.Skip();
		return;
	}

#ifdef __WXOSX__
	int raw = static_cast<int>(event.GetRawKeyCode());
	bool quoteKey = key == KEY_SPLIT_HORIZONTAL || key == KEY_SPLIT_HORIZONTAL_UNSHIFTED || raw == MAC_KEY_QUOTE;
	bool semicolonKey = key == KEY_SPLIT_VERTICAL || key == KEY_SPLIT_VERTICAL_UNSHIFTED || raw == MAC_KEY_SEMICOLON;
	bool syncKey = key == KEY_SYNC || raw == MAC_KEY_S;
	bool commandOnly = modifiers == wxMOD_CONTROL;
#else
	bool quoteKey = key == KEY_SPLIT_HORIZONTAL || key == KEY_SPLIT_HORIZONTAL_UNSHIFTED;
	bool semicolonKey = key == KEY_SPLIT_VERTICAL || key == KEY_SPLIT_VERTICAL_UNSHIFTED;
	bool syncKey = key == KEY_SYNC;
	bool commandOnly = modifiers == (wxMOD_CONTROL | wxMOD_SHIFT);
#endif

	if (modifiers == (wxMOD_ALT | wxMOD_SHIFT) && quoteKey) {
		tab->split(Orientation::HORIZONTAL);
		return;
	}
	if (modifiers == (wxMOD_ALT | wxMOD_SHIFT) && semicolonKey) {
		tab->split(Orientation::VERTICAL);
		return;
	}
	if (modifiers == wxMOD_ALT && syncKey) {
		tab->toggleSync();
		return;
	}
	// Command+1..9 picks a tab
	if (commandOnly && key >= '1' && key <= '9') {
		size_t index = static_cast<size_t>(key - '1');
		if (index < notebook->GetPageCount()) notebook->SetSelection(index);
		return;
	}
	event.Skip();
}

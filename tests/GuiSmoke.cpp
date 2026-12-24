// GUI smoke test: opens a real window and drives it with synthesized key and
// mouse events sent through the same handlers the OS events reach, then checks
// the panes' screens. Run it from a logged-in macOS session.
//   gui_smoke [screenshot-directory]
#include <cstdlib>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include <wx/app.h>
#include <wx/aui/auibook.h>
#include <wx/clipbrd.h>
#include <wx/timer.h>

#include "MainFrame.h"
#include "TabPage.h"
#include "TerminalPane.h"
#include "values/Menu.h"

static int failures = 0;

static void check(bool ok, const std::string &what) {
	std::cout << (ok ? "ok   " : "FAIL ") << what << std::endl;
	if (!ok) failures++;
}

class SmokeApp : public wxApp {
public:
	bool OnInit() override;

private:
	struct Step {
		int delayMs;
		std::function<void()> run;
	};

	wxAuiNotebook *notebook() const;
	TabPage *tab() const;
	std::vector<TerminalPane *> panes(TabPage *t) const;
	bool hook(int key, int modifiers);
	void menu(int id);
	void type(const std::string &text);
	void click(wxWindow *target, wxEventType type, int x, int y, bool cmd = false, bool left = false);
	bool screenContains(TerminalPane *pane, const std::string &text) const;
	void dump(TerminalPane *pane, const std::string &label) const;
	void screenshot(const std::string &name) const;
	void next();

	MainFrame *frame = nullptr;
	wxTimer timer;
	std::vector<Step> steps;
	size_t current = 0;
	std::string shotDir;
	TerminalPane *top = nullptr, *bottomLeft = nullptr, *bottomRight = nullptr;
};

wxAuiNotebook *SmokeApp::notebook() const {
	for (wxWindow *child : frame->GetChildren()) {
		if (auto *nb = dynamic_cast<wxAuiNotebook *>(child)) return nb;
	}
	return nullptr;
}

TabPage *SmokeApp::tab() const {
	return dynamic_cast<TabPage *>(notebook()->GetCurrentPage());
}

std::vector<TerminalPane *> SmokeApp::panes(TabPage *t) const {
	std::vector<TerminalPane *> out;
	for (wxWindow *child : t->GetChildren()) {
		if (auto *p = dynamic_cast<TerminalPane *>(child)) out.push_back(p);
	}
	return out;
}

bool SmokeApp::hook(int key, int modifiers) {
	wxKeyEvent event(wxEVT_CHAR_HOOK);
	event.m_keyCode = key;
	event.m_uniChar = key;
	event.SetAltDown(modifiers & wxMOD_ALT);
	event.SetShiftDown(modifiers & wxMOD_SHIFT);
	event.SetControlDown(modifiers & wxMOD_CONTROL);
	event.SetEventObject(frame);
	frame->ProcessWindowEvent(event);
	return !event.GetSkipped(); // true when the frame took the shortcut
}

void SmokeApp::menu(int id) {
	wxCommandEvent event(wxEVT_MENU, id);
	event.SetEventObject(frame);
	frame->ProcessWindowEvent(event);
}

void SmokeApp::type(const std::string &text) {
	TerminalPane *pane = tab()->focusedPane();
	for (char c : text) {
		if (c == '\r') {
			wxKeyEvent down(wxEVT_KEY_DOWN);
			down.m_keyCode = WXK_RETURN;
			pane->ProcessWindowEvent(down);
			continue;
		}
		wxKeyEvent ch(wxEVT_CHAR);
		ch.m_keyCode = c;
		ch.m_uniChar = c;
		pane->ProcessWindowEvent(ch);
	}
}

void SmokeApp::click(wxWindow *target, wxEventType type, int x, int y, bool cmd, bool left) {
	wxMouseEvent event(type);
	event.m_x = x;
	event.m_y = y;
	event.SetControlDown(cmd);
	event.m_leftDown = left || type == wxEVT_LEFT_DOWN;
	event.SetEventObject(target);
	target->ProcessWindowEvent(event);
}

bool SmokeApp::screenContains(TerminalPane *pane, const std::string &text) const {
	const Screen &s = pane->terminalScreen();
	for (int r = 0; r < s.rows(); r++) {
		if (s.rowText(r).find(text) != std::string::npos) return true;
	}
	return false;
}

void SmokeApp::dump(TerminalPane *pane, const std::string &label) const {
	const Screen &s = pane->terminalScreen();
	std::cout << "---- " << label << " (" << s.rows() << "x" << s.cols() << ")\n";
	for (int r = 0; r < s.rows(); r++) {
		std::string t = s.rowText(r);
		if (!t.empty()) std::cout << "  |" << t << "\n";
	}
}

void SmokeApp::screenshot(const std::string &name) const {
	if (shotDir.empty()) return;
	frame->Raise();
	wxRect r = frame->GetScreenRect();
	std::string cmd = "screencapture -x -R" + std::to_string(r.x) + "," + std::to_string(r.y) + "," +
		std::to_string(r.width) + "," + std::to_string(r.height) + " '" + shotDir + "/" + name + ".png'";
	if (std::system(cmd.c_str()) != 0) std::cout << "screenshot failed\n";
}

void SmokeApp::next() {
	if (current >= steps.size()) {
		std::cout << (failures ? "FAILED: " : "all passed, failures: ") << failures << std::endl;
		frame->Destroy();
		ExitMainLoop();
		return;
	}
	Step &step = steps[current++];
	timer.StartOnce(step.delayMs);
}

bool SmokeApp::OnInit() {
	if (argc > 1) shotDir = argv[1].ToStdString();
	frame = new MainFrame(getenv("HOME"));
	frame->SetSize(80, 80, 1100, 700);
	frame->Show();
	frame->Raise();

	steps = {
		{1500, [&] {
			check(panes(tab()).size() == 1, "one pane at start");
			check(screenContains(panes(tab())[0], "$") || screenContains(panes(tab())[0], "%"),
				"shell prompt drawn");
		}},
		{300, [&] {
			check(hook('"', wxMOD_ALT | wxMOD_SHIFT), "Option+\" taken as shortcut");
		}},
		{1000, [&] {
			auto ps = panes(tab());
			check(ps.size() == 2, "Option+\" makes two panes");
			if (ps.size() == 2) {
				wxRect a = ps[0]->GetRect(), b = ps[1]->GetRect();
				check(a.x == b.x && b.y > a.y + a.height - 1, "panes are stacked top and bottom");
				top = ps[0];
				check(tab()->focusedPane() == ps[1], "new pane has focus");
			}
			check(hook(':', wxMOD_ALT | wxMOD_SHIFT), "Option+: taken as shortcut");
		}},
		{1200, [&] {
			auto ps = panes(tab());
			check(ps.size() == 3, "Option+: makes three panes");
			if (ps.size() == 3) {
				wxRect a = ps[1]->GetRect(), b = ps[2]->GetRect();
				check(a.y == b.y && b.x > a.x + a.width - 1, "bottom panes are side by side");
				bottomLeft = ps[1];
				bottomRight = ps[2];
			}
			screenshot("1-three-panes");
			check(hook(WXK_UP, wxMOD_ALT) && tab()->focusedPane() == top, "Option+Up focuses the top pane");
			check(!hook(WXK_UP, wxMOD_ALT), "Option+Up with no pane above is passed to the program");
			type("echo only-$((40+1))\r");
		}},
		{1200, [&] {
			check(screenContains(top, "only-41"), "typed command runs in the focused pane");
			check(!screenContains(bottomLeft, "only-41") && !screenContains(bottomRight, "only-41"),
				"other panes did not get it");
			hook(WXK_DOWN, wxMOD_ALT);
			check(tab()->focusedPane() == bottomRight,
				"Option+Down from top goes to the most recently focused pane below");
			check(hook(WXK_LEFT, wxMOD_SHIFT) && tab()->focusedPane() == bottomLeft,
				"Shift+Left selects both bottom panes and moves left");
			screenshot("2-selected");
			check(hook('S', wxMOD_ALT), "Option+S taken as shortcut");
			check(tab()->syncActive(), "selected panes are synced");
			type("echo synced-$((6*7))\r");
		}},
		{1500, [&] {
			check(screenContains(bottomLeft, "synced-42") && screenContains(bottomRight, "synced-42"),
				"input reaches both synced panes");
			check(!screenContains(top, "synced-42"), "unselected pane is not synced");
			screenshot("3-synced");
			hook('S', wxMOD_ALT); // nothing selected and sync on: turns it off
			check(!tab()->syncActive(), "Option+S with nothing selected turns sync off");
			hook('S', wxMOD_ALT); // nothing selected and sync off: syncs every pane
			type("echo every-$((5*5))\r");
		}},
		{1500, [&] {
			check(screenContains(top, "every-25") && screenContains(bottomLeft, "every-25") &&
				screenContains(bottomRight, "every-25"), "Option+S with no selection syncs every pane");
			hook('S', wxMOD_ALT);
			check(!tab()->syncActive(), "Option+S again turns sync off");
			// Command-click selects panes with the mouse
			click(top, wxEVT_LEFT_DOWN, 20, 20, true);
			click(bottomRight, wxEVT_LEFT_DOWN, 20, 20, true);
			hook('S', wxMOD_ALT);
			type("echo clicked-$((3*3))\r");
		}},
		{1500, [&] {
			check(screenContains(top, "clicked-9") && screenContains(bottomRight, "clicked-9") &&
				!screenContains(bottomLeft, "clicked-9"), "Command-click selection syncs those panes");
			hook('S', wxMOD_ALT);
			check(!tab()->syncActive(), "sync off again");
			// a plain click focuses a pane
			click(bottomLeft, wxEVT_LEFT_DOWN, 30, 30);
			click(bottomLeft, wxEVT_LEFT_UP, 30, 30);
			check(tab()->focusedPane() == bottomLeft, "clicking a pane focuses it");
			// mouse reporting: the program asks for SGR clicks and echoes what it gets
			type("printf '\\033[?1000;1006h'; cat -v\r");
		}},
		{1500, [&] {
			click(bottomLeft, wxEVT_LEFT_DOWN, 4 + 5, 4 + 2);
			click(bottomLeft, wxEVT_LEFT_UP, 4 + 5, 4 + 2);
			type("\r");
		}},
		{800, [&] {
			check(screenContains(bottomLeft, "^[[<0;1;1M^[[<0;1;1m"), "mouse click reported in SGR form");
			dump(bottomLeft, "bottom left after mouse report");
			wxKeyEvent ctrlC(wxEVT_KEY_DOWN);
			ctrlC.m_keyCode = 'C';
			ctrlC.SetRawControlDown(true);
			bottomLeft->ProcessWindowEvent(ctrlC);
			type("printf '\\033[?1000;1006l'; clear\r");
		}},
		{1200, [&] {
			// text selection: double click a word and copy it
			type("echo selectme\r");
		}},
		{1200, [&] {
			const Screen &s = bottomLeft->terminalScreen();
			int row = -1;
			for (int r = 0; r < s.rows(); r++) {
				if (s.rowText(r) == "selectme") row = r;
			}
			check(row >= 0, "output line found for selection");
			if (row >= 0) {
				double cellH = (bottomLeft->GetClientSize().GetHeight() - 8) / static_cast<double>(s.rows());
				int y = 4 + static_cast<int>(row * cellH + cellH / 2);
				click(bottomLeft, wxEVT_LEFT_DOWN, 10, y);
				click(bottomLeft, wxEVT_LEFT_UP, 10, y);
				click(bottomLeft, wxEVT_LEFT_DOWN, 10, y);
				click(bottomLeft, wxEVT_LEFT_UP, 10, y);
				menu(wxID_COPY);
				wxString text;
				if (wxTheClipboard->Open()) {
					wxTextDataObject data;
					if (wxTheClipboard->GetData(data)) text = data.GetText();
					wxTheClipboard->Close();
				}
				check(text == "selectme", "double-click selects a word and Copy puts it on the clipboard");
			}
			// vim in the top pane
			hook(WXK_UP, wxMOD_ALT);
			type("clear; echo before-vim; vim -u NONE -N /etc/hosts\r");
		}},
		{2000, [&] {
			check(top->terminalScreen().altScreenActive(), "vim switches to the alternate screen");
			check(screenContains(top, "localhost"), "vim shows the file");
			screenshot("4-vim");
			type(":q\r");
		}},
		{1000, [&] {
			check(!top->terminalScreen().altScreenActive(), "vim exit restores the main screen");
			check(screenContains(top, "before-vim"), "main screen content is back");
			// drag the horizontal divider down
			wxRect a = top->GetRect();
			int dividerY = a.y + a.height + 2 + 2;
			int before = a.height;
			click(tab(), wxEVT_LEFT_DOWN, a.x + 50, dividerY);
			click(tab(), wxEVT_MOTION, a.x + 50, dividerY + 100, false, true);
			click(tab(), wxEVT_LEFT_UP, a.x + 50, dividerY + 100);
			check(top->GetRect().height == before + 100, "dragging the divider resizes the panes");
			// close the focused pane
			menu(ID_CLOSE_PANE);
		}},
		{800, [&] {
			check(panes(tab()).size() == 2, "Close Pane removes the focused pane");
			check(tab()->focusedPane() != nullptr && tab()->focusedPane() != top, "focus moved to another pane");
			menu(ID_NEW_TAB);
		}},
		{1500, [&] {
			check(notebook()->GetPageCount() == 2, "New Tab adds a tab");
			check(panes(tab()).size() == 1, "new tab has one pane");
			type("exit\r");
		}},
		{1500, [&] {
			check(notebook()->GetPageCount() == 1, "exiting the shell closes its tab");
			check(panes(tab()).size() == 2, "first tab still has its panes");
			screenshot("5-final");
		}},
	};

	timer.Bind(wxEVT_TIMER, [this](wxTimerEvent &) {
		steps[current - 1].run();
		next();
	});
	next();
	return true;
}

wxIMPLEMENT_APP(SmokeApp);

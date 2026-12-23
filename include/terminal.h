#ifndef MYTERMINAL_TERMINAL_H
#define MYTERMINAL_TERMINAL_H

#include <deque>

#include <wx/wx.h>
#include <wx/timer.h>
#include <wx/caret.h>

#include "backend.h"
#include "ptyData.h"

class Terminal : public wxWindow {
public:
	Terminal(wxWindow *parent, wxWindowID id, const wxPoint &pos, const wxSize &size);
	wxTimer *render_timer;
	static constexpr int RENDER_TIMER_ID = 1114;

	void readFromPty(int master_fd, std::deque<PtyData> *queue);
	int spawnShell(int *master_fd, int *child_pid, const char *shell_path, char *argv[]);

	void render(wxPaintEvent &event);
	void processKeyPress(wxKeyEvent &event);
	void onTimer(wxTimerEvent &event);
	void onResize(wxSizeEvent &event);

private:
	int window_height, window_width;

	int pty_master;
	int shell_pid;
	int shell_status;

	RenderGrid grid = RenderGrid(0, 0);
	int grid_height, grid_width;

	wxCaret *caret;

	int font_size;
	int font_x, font_y;
	int font_height, font_width;

	bool alt_screen = false;

	std::deque<PtyData> raw_data;

	char buf[65536];
};

#endif

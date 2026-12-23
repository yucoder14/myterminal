#ifndef MYTERMINAL_TERMINAL_H
#define MYTERMINAL_TERMINAL_H

#include <deque>
#include <vector>

#include <wx/wx.h>
#include <wx/caret.h>
#include <wx/evtloopsrc.h>

#include "backend.h"
#include "ptyData.h"

class Terminal : public wxWindow, public wxEventLoopSourceHandler {
public:
	Terminal(wxWindow *parent, wxWindowID id, const wxPoint &pos, const wxSize &size);
	~Terminal() override;

	void OnReadWaiting() override;
	void OnWriteWaiting() override {}
	void OnExceptionWaiting() override;

	void tokenizeBytes(const char *bytes, int count, std::deque<PtyData> *queue);
	int spawnShell(int *master_fd, int *child_pid, const char *shell_path, char *argv[]);

	void render(wxPaintEvent &event);
	void processKeyPress(wxKeyEvent &event);
	void onResize(wxSizeEvent &event);

private:
	void onShellExit();

	int window_height, window_width;

	int pty_master = -1;
	int shell_pid = -1;
	int shell_status;
	bool shell_exited = false;
	wxEventLoopSource *pty_source = nullptr;

	RenderGrid grid = RenderGrid(0, 0);
	int grid_height, grid_width;

	wxCaret *caret = nullptr;

	int font_size;
	int font_x, font_y;
	int font_height, font_width;

	bool alt_screen = false;

	std::deque<PtyData> raw_data;
	std::vector<char> pending_ansi;
	bool esc = false;
	bool csi = false;

	char buf[65536];
};

#endif

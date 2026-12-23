#ifndef MYTERMINAL_TERMINAL_H
#define MYTERMINAL_TERMINAL_H

#include <cstddef>
#include <deque>
#include <string>
#include <vector>

#include <wx/wx.h>
#include <wx/caret.h>
#include <wx/evtloopsrc.h>

#include "RenderGrid.h"
#include "PtyData.h"

class Terminal : public wxWindow, public wxEventLoopSourceHandler {
public:
	Terminal(wxWindow *parent, wxWindowID id, const wxPoint &pos, const wxSize &size);
	~Terminal() override;

	void OnReadWaiting() override;
	void OnWriteWaiting() override {}
	void OnExceptionWaiting() override;

	static constexpr std::size_t MIN_READ_SIZE = 4096;

	void tokenizeBytes(const std::vector<char> &bytes, std::deque<PtyData> &queue);
	int spawnShell(int &master_fd, int &child_pid, const std::string &shell_path, const std::vector<std::string> &args);

	void render(wxPaintEvent &event);
	void processKeyPress(wxKeyEvent &event);
	void onResize(wxSizeEvent &event);

private:
	void onShellExit();
	void sendWindowSize();

	int window_height, window_width;

	int pty_master = -1;
	int shell_pid = -1;
	int shell_status;
	bool shell_exited = false;
	wxEventLoopSource *pty_source = nullptr;

	RenderGrid grid{1, 1};
	int grid_height = 0, grid_width = 0;

	wxCaret *caret = nullptr;

	int font_size;
	int font_x, font_y;
	int font_height, font_width;

	bool alt_screen = false;

	std::deque<PtyData> raw_data;
	std::vector<char> pending_ansi;
	bool esc = false;
	bool csi = false;

	std::vector<char> read_buffer;
};

#endif

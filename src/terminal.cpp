#include "terminal.h"

#include <algorithm>
#include <cerrno>
#include <csignal>
#include <string>
#include <vector>

#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include <unistd.h>
#include <util.h>

#include <wx/dcbuffer.h>
#include <wx/graphics.h>

#include "constants.h"

Terminal::Terminal(
		wxWindow *parent, wxWindowID id, const wxPoint &pos, const wxSize &size)
: wxWindow(parent, id, pos, size) {

	SetBackgroundStyle(wxBG_STYLE_PAINT);
	SetBackgroundColour(*wxBLACK);
	GetSize(&window_width, &window_height);

	font_size = 15;
	SetFont(wxFont(
		font_size,
		wxFONTFAMILY_TELETYPE,
		wxFONTSTYLE_NORMAL,
		wxFONTWEIGHT_NORMAL
	));
	wxSize dim = GetFont().GetPixelSize();
	font_height = dim.GetHeight();
	font_width = dim.GetWidth();

	grid_height = window_height / font_height;
	grid_width = window_width / font_width;
	grid.resizeRenderGrid(grid_height, grid_width);	

	int fork_status = spawnShell(&pty_master, &shell_pid, "/bin/bash", {"bash"});

	if (fork_status == -1) {
		Close(true);
	} else {
		fcntl(pty_master, F_SETFL, fcntl(pty_master, F_GETFL) | O_NONBLOCK);
		pty_source = wxEventLoopBase::AddSourceForFD(
				pty_master, this, wxEVENT_SOURCE_INPUT | wxEVENT_SOURCE_EXCEPTION);
	}

	this->Bind(wxEVT_PAINT, &Terminal::render, this);
	this->Bind(wxEVT_CHAR, &Terminal::processKeyPress, this);
	this->Bind(wxEVT_SIZE, &Terminal::onResize, this);
}

Terminal::~Terminal() {
	delete pty_source;
	pty_source = nullptr;

	if (!shell_exited && shell_pid > 0) {
		kill(shell_pid, SIGHUP);
		waitpid(shell_pid, &shell_status, 0);
	}
	if (pty_master >= 0) {
		close(pty_master);
	}
}

int Terminal::spawnShell(
	int *master_fd, int *child_pid, const std::string &shell_path,
	const std::vector<std::string> &args) {
	*child_pid = forkpty(master_fd, nullptr, nullptr, nullptr);

	if (*child_pid == -1) {
		return -1;
	}

	if (*child_pid == 0) {
		std::vector<std::string> arg_copies(args);
		std::vector<char *> argv;
		for (std::string &arg : arg_copies) {
			argv.push_back(arg.data());
		}
		argv.push_back(nullptr);

		execvp(shell_path.c_str(), argv.data());
		_exit(127);
	}

	return 1;
}

void Terminal::OnReadWaiting() {
	if (shell_exited) {
		return;
	}

	bool got_data = false;
	while (true) {
		int available = 0;
		ioctl(pty_master, FIONREAD, &available);
		read_buffer.resize(std::max<std::size_t>(available, MIN_READ_SIZE));

		ssize_t bytes_read = read(pty_master, read_buffer.data(), read_buffer.size());
		if (bytes_read > 0) {
			read_buffer.resize(bytes_read);
			tokenizeBytes(read_buffer, &raw_data);
			got_data = true;
			continue;
		}
		if (bytes_read < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
			break;
		}
		if (bytes_read < 0 && errno == EINTR) {
			continue;
		}
		shell_exited = true;
		CallAfter(&Terminal::onShellExit);
		break;
	}

	if (got_data) {
		grid.formatRawData(&raw_data);
		Refresh();
	}
}

void Terminal::OnExceptionWaiting() {
	if (!shell_exited) {
		shell_exited = true;
		CallAfter(&Terminal::onShellExit);
	}
}

void Terminal::onShellExit() {
	delete pty_source;
	pty_source = nullptr;

	waitpid(shell_pid, &shell_status, 0);
	close(pty_master);
	pty_master = -1;

	GetParent()->Close();
}

void Terminal::tokenizeBytes(const std::vector<char> &bytes, std::deque<PtyData> *queue) {
	for (char b : bytes) {
		PtyData data;
		getPtyData(&data, b, &pending_ansi, &esc, &csi);
		if (!esc && !csi) {
			queue->push_back(data);
		}
	}
}

void Terminal::render(wxPaintEvent &WXUNUSED(event)) {
	wxPaintDC dc(this);

	dc.Clear();
	wxGraphicsContext *gc = wxGraphicsContext::Create(dc);

	if (gc) {
		for (int i = 0; i < grid.getRenderGridHeight(); i++) { 
			for (auto j = 0; j < grid.getRenderGridWidth(); j++) {
				int x, y;
				
				x = j * font_width;
				y = i * font_height;
				Cell *cell = grid.getRenderGridElement(i, j);

				if (cell != nullptr) {
					int keycode = cell->keycode;
					wxUniChar b((int) keycode);
					
					if (cell->line_break) {
						dc.SetTextForeground(*wxRED);
					} else {	
						dc.SetTextForeground(*wxWHITE);
					}	
					dc.DrawText(b, x, y);
				} else {	
					break;
				}	
			}
		}

		int row, col, x, y;
		grid.getRenderGridCaret(&row, &col);	
		x = col * font_width;
		y = row * font_height;
		dc.DrawRectangle(x, y, font_width, font_height);

		delete gc;
	}
}

void Terminal::processKeyPress(wxKeyEvent &event) {
	std::string out;

	wxChar unicode = event.GetUnicodeKey();
	if (unicode != WXK_NONE) {
		if (unicode >= 32) {
			if (event.GetModifiers() == wxMOD_RAW_CONTROL) {
				out.push_back(static_cast<char>(unicode - 64));
			} else {
				out.push_back(static_cast<char>(unicode));
			}
		} else {
			switch (unicode) {
				case WXK_TAB:
					out.push_back(static_cast<char>(WXK_TAB));
					break;
				case WXK_RETURN:
					out.push_back(static_cast<char>(WXK_RETURN));
					break;
			}
		}
	} else {
		switch (event.GetKeyCode()) {
			case WXK_UP:
				out += ARROW_UP;
				break;
			case WXK_DOWN:
				out += ARROW_DOWN;
				break;
			case WXK_RIGHT:
				out += ARROW_RIGHT;
				break;
			case WXK_LEFT:
				out += ARROW_LEFT;
				break;
		}
	}

	if (!out.empty()) {
		write(pty_master, out.data(), out.size());
	}
}

void Terminal::onResize(wxSizeEvent &event) {
	GetSize(&window_width, &window_height);

	struct winsize w;

	int new_height = window_height / font_height;
	int new_width = window_width / font_width;

	w.ws_row = new_height;
	w.ws_col = new_width;

	grid.resizeRenderGrid(new_height, new_width);

	ioctl(pty_master, TIOCSWINSZ, &w);
}

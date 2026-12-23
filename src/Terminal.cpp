#include "Terminal.h"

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

#include "Constants.h"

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
	font_height = std::max(1, dim.GetHeight());
	font_width = std::max(1, dim.GetWidth());

	grid_height = std::max(1, window_height / font_height);
	grid_width = std::max(1, window_width / font_width);
	grid.resize(grid_height, grid_width);

	int fork_status = spawnShell(pty_master, shell_pid, "/bin/bash", {"bash"});

	if (fork_status == -1) {
		Close(true);
	} else {
		fcntl(pty_master, F_SETFL, fcntl(pty_master, F_GETFL) | O_NONBLOCK);
		pty_source = wxEventLoopBase::AddSourceForFD(
				pty_master, this, wxEVENT_SOURCE_INPUT | wxEVENT_SOURCE_EXCEPTION);
		sendWindowSize();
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
	int &master_fd, int &child_pid, const std::string &shell_path,
	const std::vector<std::string> &args) {
	child_pid = forkpty(&master_fd, nullptr, nullptr, nullptr);

	if (child_pid == -1) {
		return -1;
	}

	if (child_pid == 0) {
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
			tokenizeBytes(read_buffer, raw_data);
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
		grid.formatRawData(raw_data);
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

void Terminal::tokenizeBytes(const std::vector<char> &bytes, std::deque<PtyData> &queue) {
	for (char b : bytes) {
		PtyData data;
		getPtyData(data, b, pending_ansi, esc, csi);
		if (!esc && !csi) {
			queue.push_back(data);
		}
	}
}

void Terminal::render(wxPaintEvent &WXUNUSED(event)) {
	wxPaintDC dc(this);

	dc.Clear();
	wxGraphicsContext *gc = wxGraphicsContext::Create(dc);

	if (gc) {
		const Screen &screen = grid.getActiveScreen();
		dc.SetTextForeground(*wxWHITE);

		for (int row = 0; row < grid.getHeight(); row++) {
			for (int col = 0; col < grid.getWidth(); col++) {
				const Cell *cell = screen.cellAt(row, col);
				if (cell == nullptr) {
					continue;
				}
				wxUniChar b(static_cast<int>(cell->keycode));
				dc.DrawText(b, col * font_width, row * font_height);
			}
		}

		int cursor_row, cursor_col;
		screen.cursor(cursor_row, cursor_col);
		dc.DrawRectangle(cursor_col * font_width, cursor_row * font_height, font_width, font_height);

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

	int new_height = std::max(1, window_height / font_height);
	int new_width = std::max(1, window_width / font_width);

	if (new_height != grid_height || new_width != grid_width) {
		grid_height = new_height;
		grid_width = new_width;
		grid.resize(grid_height, grid_width);
		sendWindowSize();
		Refresh();
	}

	event.Skip();
}

void Terminal::sendWindowSize() {
	if (pty_master < 0) {
		return;
	}

	struct winsize size{};
	size.ws_row = static_cast<unsigned short>(grid_height);
	size.ws_col = static_cast<unsigned short>(grid_width);
	ioctl(pty_master, TIOCSWINSZ, &size);
}

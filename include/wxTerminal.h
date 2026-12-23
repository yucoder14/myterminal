#ifndef MYTERMINAL_WXTERMINAL_H
#define MYTERMINAL_WXTERMINAL_H

#include <deque>

#include <wx/wx.h>
#include <wx/caret.h>
#include <wx/evtloopsrc.h>

#include "AnsiParser.h"
#include "PtyData.h"
#include "RenderGrid.h"
#include "Shell.h"

class wxTerminal : public wxWindow, public wxEventLoopSourceHandler {
public:
	wxTerminal(wxWindow *parent, wxWindowID id, const wxPoint &pos, const wxSize &size);
	~wxTerminal() override;

	void OnReadWaiting() override;
	void OnWriteWaiting() override {}
	void OnExceptionWaiting() override;

	void render(wxPaintEvent &event);
	void processKeyPress(wxKeyEvent &event);
	void onResize(wxSizeEvent &event);

private:
	void onShellExit();

	int window_height, window_width;

	Shell shell;
	wxEventLoopSource *pty_source = nullptr;

	RenderGrid grid{1, 1};
	int grid_height = 0, grid_width = 0;

	wxCaret *caret = nullptr;

	int font_size;
	int font_x, font_y;
	int font_height, font_width;

	bool alt_screen = false;

	std::deque<PtyData> raw_data;
	AnsiParser parser;
};

#endif

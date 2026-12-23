#ifndef MYTERMINAL_WXTERMINAL_H
#define MYTERMINAL_WXTERMINAL_H

#include <deque>

#include <wx/wx.h>
#include <wx/caret.h>
#include <wx/evtloopsrc.h>

#include "AnsiParser.h"
#include "PtyData.h"
#include "RenderGrid.h"
#include "Setting.h"
#include "Shell.h"

class wxTerminal : public wxWindow, public wxEventLoopSourceHandler {
public:
	wxTerminal(wxWindow *parent, wxWindowID id, const wxPoint &pos, const wxSize &size, const Setting &settings = Setting{});
	~wxTerminal() override;

	void OnReadWaiting() override;
	void OnWriteWaiting() override {}
	void OnExceptionWaiting() override;

	void render(wxPaintEvent &event);
	void processKeyPress(wxKeyEvent &event);
	void onResize(wxSizeEvent &event);

	void setBackground(const Setting &settings);
	void setFont(const Setting &settings);

private:
	void onShellExit();
	void fitGridToWindow();

	int window_height, window_width;

	Shell shell;
	wxEventLoopSource *pty_source = nullptr;

	RenderGrid grid{1, 1};

	wxCaret *caret = nullptr;

	int font_x, font_y;
	int font_height, font_width;

	std::deque<PtyData> raw_data;
	AnsiParser parser;
};

#endif

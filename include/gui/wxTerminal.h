#ifndef MYTERMINAL_WXTERMINAL_H
#define MYTERMINAL_WXTERMINAL_H

#include <deque>

#include <wx/wx.h>
#include <wx/caret.h>
#include <wx/evtloopsrc.h>

#include "core/Shell.h"
#include "layers/RenderGrid.h"
#include "parsers/PtyParser.h"
#include "values/Color.h"
#include "values/PtyData.h"
#include "values/Rgb.h"
#include "values/Setting.h"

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
	void onMouseWheel(wxMouseEvent &event);

	void setColors(const Setting &settings);
	void setFont(const Setting &settings);

private:
	void onShellExit();
	void fitGridToWindow();
	wxColour colour(const Color &color, const Rgb &fallback) const;
	const wxFont &fontFor(bool bold, bool italic) const;

	int window_height, window_width;

	Shell shell;
	wxEventLoopSource *pty_source = nullptr;

	RenderGrid grid{1, 1};

	wxCaret *caret = nullptr;

	int font_height, font_width;
	wxFont regular_font, bold_font, italic_font, bold_italic_font;
	Rgb default_foreground;
	Rgb default_background;
	int wheel_remainder = 0;

	std::deque<PtyData> raw_data;
	PtyParser parser;
};

#endif

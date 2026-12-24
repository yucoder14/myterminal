#ifndef MYTERMINAL_WXTERMINAL_H
#define MYTERMINAL_WXTERMINAL_H

#include <wx/wx.h>
#include <wx/evtloopsrc.h>

#include "widgets/terminal/core/shell/Shell.h"
#include "widgets/terminal/core/layers/Terminal.h"
#include "widgets/terminal/core/values/Cell.h"
#include "widgets/terminal/core/values/Color.h"
#include "widgets/terminal/core/values/Mouse.h"
#include "widgets/terminal/core/values/Setting.h"

class wxTerminal : public wxWindow, public wxEventLoopSourceHandler {
public:
	wxTerminal(wxWindow *parent, wxWindowID id, const wxPoint &pos, const wxSize &size, const Setting &settings = Setting{});
	~wxTerminal() override;

	void OnReadWaiting() override;
	void OnWriteWaiting() override {}
	void OnExceptionWaiting() override;

	void render(wxPaintEvent &event);
	void processKeyPress(wxKeyEvent &event);
	void type(const wxKeyEvent &event);
	void onResize(wxSizeEvent &event);
	void onMouseWheel(wxMouseEvent &event);
	void onMouseButton(wxMouseEvent &event);
	void onMouseMotion(wxMouseEvent &event);
	void onFocus(wxFocusEvent &event);

	void setColors(const Setting &settings);
	void setFont(const Setting &settings);
	wxSize cellSize() const;

private:
	void onShellExit();
	void requestClose();
	void fitGridToWindow();
	MousePointer pointerAt(const wxMouseEvent &event) const;
	wxString glyph(const Cell &cell) const;
	wxColour colour(const Color &color, const Rgb &fallback) const;
	const wxFont &fontFor(bool bold, bool italic) const;

	int window_height, window_width;

	Shell shell;
	wxEventLoopSource *pty_source = nullptr;

	Terminal terminal{1, 1};

	int font_height, font_width;
	wxFont regular_font, bold_font, italic_font, bold_italic_font;
	Rgb default_foreground;
	Rgb default_background;
	int wheel_remainder = 0;
};

#endif

#ifndef MYTERMINAL_RENDERGRID_H
#define MYTERMINAL_RENDERGRID_H

#include <cstddef>
#include <deque>
#include <string>

#include "layers/Grid.h"
#include "layers/LineBuffer.h"
#include "layers/Screen.h"
#include "parsers/ParsedAnsi.h"
#include "values/Color.h"
#include "values/MouseTracking.h"
#include "values/PrivateMode.h"
#include "values/PtyData.h"
#include "values/Style.h"

class RenderGrid {
public:
	RenderGrid(int rows, int cols);
	RenderGrid(const RenderGrid &) = delete;
	RenderGrid &operator=(const RenderGrid &) = delete;

	int getHeight() const;
	int getWidth() const;
	const Screen &getActiveScreen() const;
	void viewCursor(int &row, int &col) const;
	bool altScreenActive() const;
	bool appCursorKeys() const;
	bool cursorVisible() const;
	MouseTracking mouseTracking() const;
	bool mouseSgr() const;
	bool focusEvents() const;
	std::string takeReplies();

	void formatRawData(std::deque<PtyData> &queue);
	void resize(int rows, int cols);
	void scrollView(int rows);
	void scrollViewToBottom();

private:
	void applyToken(const PtyData &data);
	void applyAnsi(const PtyData &ansi);
	bool answerRequest(const ParsedAnsi &csi);
	void reportStatus(const ParsedAnsi &csi);
	void reportAttributes(const ParsedAnsi &csi);
	void setPrivateMode(PrivateMode mode);
	void unsetPrivateMode(PrivateMode mode);
	void enterAltScreen();
	void saveOrRestorePen(const PtyData &escape);
	Style &savedPen();
	void applyPen();
	void selectGraphicRendition(const ParsedAnsi &csi);
	std::size_t readExtendedColor(const std::vector<int> &args, std::size_t at, Color &color) const;

	LineBuffer main_screen;
	Grid alt_screen;
	Screen *active;

	int height;
	int width;
	bool app_cursor_keys = false;
	bool cursor_visible = true;
	MouseTracking mouse_tracking = MouseTracking::OFF;
	bool mouse_sgr = false;
	bool focus_events = false;
	std::string replies;
	Style pen;
	Style saved_main_pen;
	Style saved_alt_pen;
};

#endif

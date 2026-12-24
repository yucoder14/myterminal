#ifndef MYTERMINAL_RENDERGRID_H
#define MYTERMINAL_RENDERGRID_H

#include <deque>
#include <string>

#include "widgets/terminal/core/layers/Grid.h"
#include "widgets/terminal/core/layers/LineBuffer.h"
#include "widgets/terminal/core/layers/Pen.h"
#include "widgets/terminal/core/layers/Screen.h"
#include "widgets/terminal/core/parsers/ParsedAnsi.h"
#include "widgets/terminal/core/values/Commands.h"
#include "widgets/terminal/core/values/Mouse.h"
#include "widgets/terminal/core/values/Tokens.h"

class RenderGrid {
public:
	RenderGrid(int rows, int cols);
	RenderGrid(const RenderGrid &) = delete;
	RenderGrid &operator=(const RenderGrid &) = delete;

	int getHeight() const;
	int getWidth() const;
	const Screen &getActiveScreen() const;
	const LineBuffer &mainScreen() const;
	bool altScreenActive() const;
	bool appCursorKeys() const;
	bool cursorVisible() const;
	MouseTracking mouseTracking() const;
	bool mouseSgr() const;
	bool focusEvents() const;
	std::string takeReplies();

	void formatRawData(std::deque<PtyData> &queue);
	void resize(int rows, int cols);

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
	PenSlot activeSlot() const;
	void applyPen();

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
	Pen pen;
};

#endif

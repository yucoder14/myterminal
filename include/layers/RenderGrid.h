#ifndef MYTERMINAL_RENDERGRID_H
#define MYTERMINAL_RENDERGRID_H

#include <deque>

#include "layers/Grid.h"
#include "layers/LineBuffer.h"
#include "layers/Screen.h"
#include "values/PrivateMode.h"
#include "values/PtyData.h"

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

	void formatRawData(std::deque<PtyData> &queue);
	void resize(int rows, int cols);
	void scrollView(int rows);
	void scrollViewToBottom();

private:
	void applyToken(const PtyData &data);
	void applyAnsi(const PtyData &ansi);
	void setPrivateMode(PrivateMode mode);
	void unsetPrivateMode(PrivateMode mode);

	LineBuffer main_screen;
	Grid alt_screen;
	Screen *active;

	int height;
	int width;
	bool app_cursor_keys = false;
};

#endif

#ifndef MYTERMINAL_RENDERGRID_H
#define MYTERMINAL_RENDERGRID_H

#include <deque>

#include "Grid.h"
#include "LineBuffer.h"
#include "PrivateMode.h"
#include "PtyData.h"
#include "Screen.h"

class RenderGrid {
public:
	RenderGrid(int rows, int cols);
	RenderGrid(const RenderGrid &) = delete;
	RenderGrid &operator=(const RenderGrid &) = delete;

	int getHeight() const;
	int getWidth() const;
	const Screen &getActiveScreen() const;

	void formatRawData(std::deque<PtyData> &queue);
	void resize(int rows, int cols);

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
};

#endif

#pragma once 

#include <vector>
#include <deque> 
#include <string>
#include <iostream>
#include <string>
#include <cctype>
#include <algorithm>

#include <util.h>
#include <unistd.h>
#include <string.h>

#include <wx/dcbuffer.h>
#include <wx/unichar.h>
#include <wx/wx.h>
#include <wx/timer.h>
#include <wx/caret.h>

#include <sys/select.h>
#include <sys/ioctl.h>

using namespace std;

#include "constants.h"
#include "backend.h"
using namespace GRID;

class Terminal : public wxWindow {
public:
	Terminal(wxWindow *parent, wxWindowID id, const wxPoint &pos, const wxSize &size);
	wxTimer *renderTimer;
	static constexpr int RenderTimerId = 1114;

	void ReadFromPty(int ptyMaster, deque<PtyData> *rawData);
	int SpawnShell(int *ptyMaster, int *shellPid, const char * shellPath, char * argv[]);

	void Render(wxPaintEvent& event);
	void ProcessKeyPress(wxKeyEvent& event);
	void Timer(wxTimerEvent& event);
	void ReSize(wxSizeEvent& event);

private:
	int windowHeight, windowWidth;
	
	int ptyMaster;
	int shellPid;
	int shellStatus;

	RenderGrid grid = RenderGrid(0,0);
	int gridHeight, gridWidth;

	wxCaret *caret;

	int fontSize;
	int fontX, fontY;
	int fontHeight, fontWidth;

	bool altScreen = false;

	deque<PtyData> rawData;

	char buf[65536];
};


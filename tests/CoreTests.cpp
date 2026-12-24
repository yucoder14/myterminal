// Tests for the parts that do not need a window: parser, screen, layout.
#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include "PtyParser.h"
#include "Screen.h"
#include "SplitTree.h"

static int failures = 0;
static int checks = 0;

#define CHECK(cond)                                                                     \
	do {                                                                                \
		checks++;                                                                       \
		if (!(cond)) {                                                                  \
			failures++;                                                                 \
			std::cerr << __FILE__ << ":" << __LINE__ << ": CHECK(" #cond ") failed\n";   \
		}                                                                               \
	} while (0)

#define CHECK_EQ(a, b)                                                                  \
	do {                                                                                \
		checks++;                                                                       \
		auto va = (a);                                                                  \
		auto vb = (b);                                                                  \
		if (!(va == vb)) {                                                              \
			failures++;                                                                 \
			std::cerr << __FILE__ << ":" << __LINE__ << ": " #a " == " #b " failed: '"   \
					  << va << "' vs '" << vb << "'\n";                                  \
		}                                                                               \
	} while (0)

struct Term {
	Screen screen;
	PtyParser parser;
	Term(int rows, int cols) : screen(rows, cols) {}
	Term &operator<<(const std::string &bytes) {
		parser.feed(bytes, screen);
		return *this;
	}
	std::string row(int r) const { return screen.rowText(r); }
};

static void testWrapAndScrollback() {
	Term t(3, 5);
	t << "abcdefg";
	CHECK_EQ(t.row(0), std::string("abcde"));
	CHECK_EQ(t.row(1), std::string("fg"));
	CHECK(t.screen.visibleLine(0).wrapped);
	CHECK_EQ(t.screen.text(0, 0, 1, 4), std::string("abcdefg"));

	t << "\r\n1\r\n2\r\n3";
	CHECK_EQ(t.screen.historySize(), 2);
	CHECK_EQ(t.row(0), std::string("1"));
	CHECK_EQ(t.row(2), std::string("3"));
	CHECK_EQ(t.screen.lineAt(0).cells[0].ch, U'a');
}

static void testPendingWrap() {
	// writing the last column must not move to the next row until another char
	Term t(2, 3);
	t << "abc";
	CHECK_EQ(t.screen.cursorRow(), 0);
	CHECK_EQ(t.screen.cursorCol(), 2);
	t << "\r";
	CHECK_EQ(t.screen.cursorRow(), 0);
	t << "\x1b[3Gx";
	CHECK_EQ(t.row(0), std::string("abx"));
}

static void testCursorAndErase() {
	Term t(4, 10);
	t << "0123456789\x1b[2;3Hhello\x1b[1;5H\x1b[K";
	CHECK_EQ(t.row(0), std::string("0123"));
	CHECK_EQ(t.row(1), std::string("  hello"));
	t << "\x1b[2;5H\x1b[1K";
	CHECK_EQ(t.row(1), std::string("     lo"));
	t << "\x1b[2J";
	CHECK_EQ(t.row(1), std::string(""));
	t << "\x1b[3;4H\x1b[6n";
	CHECK_EQ(t.screen.takeReplies(), std::string("\x1b[3;4R"));
	t << "\x1b[10A";
	CHECK_EQ(t.screen.cursorRow(), 0);
	t << "\x1b[5B\x1b[2C\x1b[1D";
	CHECK_EQ(t.screen.cursorRow(), 3);
	CHECK_EQ(t.screen.cursorCol(), 4);
}

static void testColors() {
	Term t(2, 10);
	t << "\x1b[1;31mA\x1b[38;2;1;2;3mB\x1b[38:2::4:5:6mC\x1b[48;5;200mD\x1b[0mE";
	const auto &cells = t.screen.visibleLine(0).cells;
	CHECK(cells[0].style.attrs & ATTR_BOLD);
	CHECK(cells[0].style.fg == Color::indexed(1));
	CHECK(cells[1].style.fg == Color::direct(1, 2, 3));
	CHECK(cells[2].style.fg == Color::direct(4, 5, 6));
	CHECK(cells[3].style.bg == Color::indexed(200));
	CHECK(cells[4].style == Style());

	// CSI > 4 ; 2 m is modifyOtherKeys, not underline
	t << "\x1b[>4;2mF";
	CHECK(!(t.screen.visibleLine(0).cells[5].style.attrs & ATTR_UNDERLINE));
}

static void testAltScreen() {
	Term t(3, 10);
	t << "main\x1b[?1049h";
	CHECK(t.screen.altScreenActive());
	CHECK_EQ(t.row(0), std::string(""));
	t << "\x1b[Halt";
	CHECK_EQ(t.row(0), std::string("alt"));
	t << "\x1b[?1049l";
	CHECK(!t.screen.altScreenActive());
	CHECK_EQ(t.row(0), std::string("main"));
	CHECK_EQ(t.screen.cursorCol(), 4);
}

static void testScrollRegion() {
	Term t(5, 5);
	t << "a\r\nb\r\nc\r\nd\r\ne";
	t << "\x1b[2;4r";    // rows 2-4
	t << "\x1b[4;1H\n";  // line feed at the bottom of the region
	CHECK_EQ(t.row(0), std::string("a"));
	CHECK_EQ(t.row(1), std::string("c"));
	CHECK_EQ(t.row(2), std::string("d"));
	CHECK_EQ(t.row(3), std::string(""));
	CHECK_EQ(t.row(4), std::string("e"));
	CHECK_EQ(t.screen.historySize(), 0);

	t << "\x1b[2;1H\x1bM"; // reverse index at the top of the region
	CHECK_EQ(t.row(1), std::string(""));
	CHECK_EQ(t.row(2), std::string("c"));

	t << "\x1b[3;1H\x1b[L"; // insert line
	CHECK_EQ(t.row(2), std::string(""));
	CHECK_EQ(t.row(3), std::string("c"));
	t << "\x1b[2M"; // delete two lines
	CHECK_EQ(t.row(2), std::string(""));
	CHECK_EQ(t.row(4), std::string("e"));
}

static void testInsertDeleteChars() {
	Term t(1, 8);
	t << "abcdef\x1b[1;3H\x1b[2@";
	CHECK_EQ(t.row(0), std::string("ab  cdef"));
	t << "\x1b[3P";
	CHECK_EQ(t.row(0), std::string("abdef"));
	t << "\x1b[1;1H\x1b[2X";
	CHECK_EQ(t.row(0), std::string("  def"));
	t << "\x1b[1;1Hz\x1b[3b";
	CHECK_EQ(t.row(0), std::string("zzzzf"));
}

static void testUnicode() {
	Term t(2, 6);
	std::string han = "\xed\x95\x9c"; // U+D55C, wide
	t << han.substr(0, 1);
	t << han.substr(1) + "a";
	const auto &cells = t.screen.visibleLine(0).cells;
	CHECK_EQ(static_cast<int>(cells[0].width), 2);
	CHECK_EQ(static_cast<int>(cells[1].width), 0);
	CHECK(cells[2].ch == U'a');
	CHECK_EQ(t.row(0), han + "a");
	// overwriting half of a wide character blanks the other half
	t << "\x1b[1;2Hx";
	CHECK_EQ(t.row(0), std::string(" xa"));
	// a wide character that does not fit wraps
	t << "\x1b[1;6H" + han;
	CHECK_EQ(t.row(1), han);
	// box drawing and invalid bytes
	t << "\x1b[2J\x1b[H\xe2\x94\x80\xff";
	CHECK_EQ(t.row(0), std::string("\xe2\x94\x80\xef\xbf\xbd"));
	// DEC graphics
	t << "\x1b[2J\x1b[H\x1b(0qx\x1b(Bq";
	CHECK_EQ(t.row(0), std::string("\xe2\x94\x80\xe2\x94\x82q"));
}

static void testReportsAndModes() {
	Term t(24, 80);
	t << "\x1b[c";
	CHECK_EQ(t.screen.takeReplies(), std::string("\x1b[?62;22c"));
	t << "\x1b[?2026$p";
	CHECK_EQ(t.screen.takeReplies(), std::string("\x1b[?2026;2$y"));
	t << "\x1b[?2026h\x1b[?2026$p";
	CHECK(t.screen.synchronizedOutput());
	CHECK_EQ(t.screen.takeReplies(), std::string("\x1b[?2026;1$y"));
	t << "\x1b[?1000;1006h\x1b[?2004h\x1b[?1h\x1b[?25l";
	CHECK(t.screen.mouseTracking() == MouseTracking::CLICKS);
	CHECK(t.screen.mouseSgr());
	CHECK(t.screen.bracketedPaste());
	CHECK(t.screen.appCursorKeys());
	CHECK(!t.screen.cursorVisible());
	t << "\x1b[5 q";
	CHECK(t.screen.cursorShape() == CursorShape::BAR);
	t << "\x1b]0;my title\x07";
	CHECK(t.screen.takeTitleChanged());
	CHECK_EQ(t.screen.title(), std::string("my title"));
	t << "\x1b]2;other\x1b\\x";
	CHECK_EQ(t.screen.title(), std::string("other"));
	CHECK_EQ(t.row(0), std::string("x"));
	t << "\x1bP+q544e\x1b\\y"; // DCS is dropped
	CHECK_EQ(t.row(0), std::string("xy"));
	t << "\x1b]11;?\x07";
	CHECK_EQ(t.screen.takeReplies(), std::string("\x1b]11;rgb:1c1c/1c1c/1e1e\x1b\\"));
}

static void testResize() {
	Term t(4, 6);
	t << "1\r\n2\r\n3\r\n4";
	t.screen.resize(2, 6);
	CHECK_EQ(t.screen.historySize(), 2);
	CHECK_EQ(t.row(0), std::string("3"));
	CHECK_EQ(t.row(1), std::string("4"));
	CHECK_EQ(t.screen.cursorRow(), 1);
	t.screen.resize(4, 3);
	CHECK_EQ(t.screen.historySize(), 0);
	CHECK_EQ(t.row(0), std::string("1"));
	CHECK_EQ(t.screen.cursorRow(), 3);
	t << "\x1b[1;1Habcd";
	CHECK_EQ(t.row(0), std::string("abc"));
}

static void testSplitTree() {
	SplitTree tree(1);
	tree.layout({0, 0, 104, 104});
	tree.split(1, Orientation::VERTICAL, 2);     // 1 | 2
	tree.split(2, Orientation::HORIZONTAL, 3);   // 2 over 3 on the right
	CHECK_EQ(tree.size(), 3);
	CHECK(tree.rectOf(1) == (Rect{0, 0, 50, 104}));
	CHECK(tree.rectOf(2) == (Rect{54, 0, 50, 50}));
	CHECK(tree.rectOf(3) == (Rect{54, 54, 50, 50}));

	CHECK(tree.neighbors(1, Direction::RIGHT) == (std::vector<int>{2, 3}));
	CHECK(tree.neighbors(3, Direction::LEFT) == std::vector<int>{1});
	CHECK(tree.neighbors(2, Direction::DOWN) == std::vector<int>{3});
	CHECK(tree.neighbors(3, Direction::UP) == std::vector<int>{2});
	CHECK(tree.neighbors(1, Direction::LEFT).empty());
	CHECK(tree.neighbors(2, Direction::UP).empty());
	CHECK(tree.paneAt(60, 70) == 3);

	auto dividers = tree.dividers();
	CHECK_EQ(dividers.size(), static_cast<size_t>(2));
	tree.dragDivider(dividers[0].node, 26, 0);
	CHECK_EQ(tree.rectOf(1).width, 24);
	CHECK_EQ(tree.rectOf(2).x, 28);

	CHECK(tree.remove(2));
	CHECK_EQ(tree.size(), 2);
	CHECK(tree.rectOf(3) == (Rect{28, 0, 76, 104}));
	CHECK(tree.remove(1));
	CHECK(tree.rectOf(3) == (Rect{0, 0, 104, 104}));
	CHECK(!tree.remove(3));
}

int main() {
	std::vector<std::pair<const char *, std::function<void()>>> tests = {
		{"wrap and scrollback", testWrapAndScrollback},
		{"pending wrap", testPendingWrap},
		{"cursor and erase", testCursorAndErase},
		{"colors", testColors},
		{"alt screen", testAltScreen},
		{"scroll region", testScrollRegion},
		{"insert/delete chars", testInsertDeleteChars},
		{"unicode", testUnicode},
		{"reports and modes", testReportsAndModes},
		{"resize", testResize},
		{"split tree", testSplitTree},
	};
	for (auto &[name, fn] : tests) {
		int before = failures;
		fn();
		std::cout << (failures == before ? "ok   " : "FAIL ") << name << "\n";
	}
	std::cout << checks - failures << "/" << checks << " checks passed\n";
	return failures == 0 ? 0 : 1;
}

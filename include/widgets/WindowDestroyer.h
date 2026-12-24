#ifndef MYTERMINAL_WINDOWDESTROYER_H
#define MYTERMINAL_WINDOWDESTROYER_H

#include <memory>

#include <wx/wx.h>

struct WindowDestroyer {
	WindowDestroyer() = default;
	template <typename Window>
	WindowDestroyer(const std::default_delete<Window> &) {}

	void operator()(wxWindow *window) const;
};

#endif

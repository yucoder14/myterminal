#include "widgets/WindowDestroyer.h"

void WindowDestroyer::operator()(wxWindow *window) const {
	window->Destroy();
}

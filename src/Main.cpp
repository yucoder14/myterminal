#include "MyTerminalApp.h"

#if MYTERMINAL_TABS
#include "widgets/books/Books.h"
using App = MyTerminalApp<Books<wxTerminal>>;
#else
#include "widgets/single/SinglePage.h"
using App = MyTerminalApp<SinglePage<wxTerminal>>;
#endif

wxIMPLEMENT_APP(App);

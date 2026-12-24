#include "MyTerminalApp.h"

#if MYTERMINAL_TABS
#include "widgets/pages/Books.h"
using App = MyTerminalApp<Books<wxTerminal>>;
#else
#include "widgets/pages/SinglePage.h"
using App = MyTerminalApp<SinglePage<wxTerminal>>;
#endif

wxIMPLEMENT_APP(App);

#ifndef MYTERMINAL_EVENTS_H
#define MYTERMINAL_EVENTS_H

#include <wx/event.h>

inline const wxEventTypeTag<wxCommandEvent> EVT_PAGE_CLOSE_REQUEST(wxNewEventType());
inline const wxEventTypeTag<wxCommandEvent> EVT_PAGE_REMOVED(wxNewEventType());
inline const wxEventTypeTag<wxCommandEvent> EVT_PAGES_EMPTY(wxNewEventType());
inline const wxEventTypeTag<wxCommandEvent> EVT_TERMINAL_CLOSE_REQUEST(wxNewEventType());
inline const wxEventTypeTag<wxKeyEvent> EVT_TERMINAL_KEY(wxNewEventType());
inline const wxEventTypeTag<wxCommandEvent> EVT_TERMINAL_SHIFT_CLICK(wxNewEventType());

#endif

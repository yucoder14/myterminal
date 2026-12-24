#ifdef MYTERMINAL_BOOKS_TEMPLATE

#include "widgets/books/Books.h"

#include <memory>
#include <utility>

template <typename Page>
template <typename... Args>
std::unique_ptr<Page> Books<Page>::addPage(const wxString &title, Args &&...args) {
	std::unique_ptr<Page> page = std::make_unique<Page>(this, std::forward<Args>(args)...);
	AddPage(page.get(), title, true);
	page->SetFocus();
	return page;
}

template <typename Page>
void Books<Page>::closeCurrent() {
	wxWindow *page = GetCurrentPage();
	if (page) {
		requestClose(*page);
	}
}

template <typename Page>
void Books<Page>::closeAll() {
	while (GetPageCount() > 0) {
		removePageAt(0, false);
	}
}

template <typename Page>
void Books<Page>::selectNext() {
	AdvanceSelection(true);
}

template <typename Page>
void Books<Page>::selectPrevious() {
	AdvanceSelection(false);
}

template <typename Page>
void Books<Page>::select(std::size_t index) {
	if (index < GetPageCount()) {
		SetSelection(index);
	}
}

template <typename Page>
void Books<Page>::requestClose(wxWindow &page) {
	wxCommandEvent request(EVT_PAGE_CLOSE_REQUEST);
	request.SetEventObject(&page);
	wxPostEvent(this, request);
}

template <typename Page>
void Books<Page>::removePageAt(std::size_t index, bool notify_empty) {
	wxWindow *page = GetPage(index);
	RemovePage(index);
	page->Hide();

	wxCommandEvent removed(EVT_PAGE_REMOVED);
	removed.SetEventObject(page);
	ProcessWindowEvent(removed);

	if (notify_empty && GetPageCount() == 0) {
		wxCommandEvent empty(EVT_PAGES_EMPTY);
		empty.SetEventObject(this);
		ProcessWindowEvent(empty);
	}
}

template <typename Page>
void Books<Page>::onCloseRequest(wxCommandEvent &event) {
	int index = GetPageIndex(static_cast<wxWindow *>(event.GetEventObject()));
	if (index != wxNOT_FOUND) {
		removePageAt(static_cast<std::size_t>(index), true);
	}
}

template <typename Page>
void Books<Page>::onTabClose(wxAuiNotebookEvent &event) {
	event.Veto();
	wxWindow *page = GetPage(static_cast<std::size_t>(event.GetSelection()));
	if (page) {
		requestClose(*page);
	}
}

template <typename Page>
void Books<Page>::onPageChanged(wxAuiNotebookEvent &event) {
	wxWindow *page = GetCurrentPage();
	if (page) {
		page->SetFocus();
	}
	event.Skip();
}

#endif

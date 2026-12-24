#ifdef MYTERMINAL_SINGLEPAGE_TEMPLATE

#include "widgets/single/SinglePage.h"

#include <utility>

template <typename Page>
template <typename... Args>
Page &SinglePage<Page>::addPage(const wxString &WXUNUSED(title), Args &&...args) {
	removePage(false);
	page = new Page(this, std::forward<Args>(args)...);
	GetSizer()->Add(page, 1, wxEXPAND);
	Layout();
	page->SetFocus();
	return *page;
}

template <typename Page>
void SinglePage<Page>::closeCurrent() {
	if (page) {
		wxCommandEvent *request = new wxCommandEvent(EVT_PAGE_CLOSE_REQUEST);
		request->SetEventObject(page);
		QueueEvent(request);
	}
}

template <typename Page>
void SinglePage<Page>::closeAll() {
	removePage(false);
}

template <typename Page>
void SinglePage<Page>::selectNext() {}

template <typename Page>
void SinglePage<Page>::selectPrevious() {}

template <typename Page>
void SinglePage<Page>::select(std::size_t WXUNUSED(index)) {}

template <typename Page>
void SinglePage<Page>::removePage(bool notify_empty) {
	if (!page) {
		return;
	}

	Page *removed_page = page;
	page = nullptr;
	GetSizer()->Detach(removed_page);
	removed_page->Hide();

	wxCommandEvent removed(EVT_PAGE_REMOVED);
	removed.SetEventObject(removed_page);
	ProcessWindowEvent(removed);

	if (notify_empty) {
		wxCommandEvent empty(EVT_PAGES_EMPTY);
		empty.SetEventObject(this);
		ProcessWindowEvent(empty);
	}
}

template <typename Page>
void SinglePage<Page>::onCloseRequest(wxCommandEvent &event) {
	if (page && event.GetEventObject() == page) {
		removePage(true);
	}
}

#endif

#ifdef MYTERMINAL_SINGLEPAGE_TEMPLATE

#include "widgets/single/SinglePage.h"

#include <memory>
#include <utility>

template <typename Page>
template <typename... Args>
std::unique_ptr<Page> SinglePage<Page>::addPage(const wxString &WXUNUSED(title), Args &&...args) {
	removePage(false);
	std::unique_ptr<Page> added = std::make_unique<Page>(this, std::forward<Args>(args)...);
	page = added.get();
	GetSizer()->Add(page, 1, wxEXPAND);
	Layout();
	page->SetFocus();
	return added;
}

template <typename Page>
void SinglePage<Page>::closeCurrent() {
	if (page) {
		wxCommandEvent request(EVT_PAGE_CLOSE_REQUEST);
		request.SetEventObject(page);
		wxPostEvent(this, request);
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

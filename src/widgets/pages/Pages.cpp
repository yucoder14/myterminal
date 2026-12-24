#ifdef MYTERMINAL_PAGES_TEMPLATE

#include "widgets/pages/Pages.h"

#include <memory>
#include <utility>

template <typename Page>
Pages<Page>::~Pages() {
	self.Unbind(EVT_PAGE_CLOSE_REQUEST, &Pages::onCloseRequest, this);
}

template <typename Page>
template <typename... Args>
std::unique_ptr<Page> Pages<Page>::addPage(const wxString &title, Args &&...args) {
	std::unique_ptr<Page> page = std::make_unique<Page>(&self, std::forward<Args>(args)...);
	insertPage(*page, title);
	page->SetFocus();
	return page;
}

template <typename Page>
void Pages<Page>::closeCurrent() {
	wxWindow *page = currentPage();
	if (page) {
		requestClose(*page);
	}
}

template <typename Page>
void Pages<Page>::closeAll() {
	wxWindow *page = currentPage();
	while (page) {
		removePage(*page, false);
		page = currentPage();
	}
}

template <typename Page>
void Pages<Page>::selectNext() {}

template <typename Page>
void Pages<Page>::selectPrevious() {}

template <typename Page>
void Pages<Page>::select(std::size_t WXUNUSED(index)) {}

template <typename Page>
void Pages<Page>::requestClose(wxWindow &page) {
	wxCommandEvent request(EVT_PAGE_CLOSE_REQUEST);
	request.SetEventObject(&page);
	wxPostEvent(&self, request);
}

template <typename Page>
void Pages<Page>::removePage(wxWindow &page, bool notify_empty) {
	if (!detachPage(page)) {
		return;
	}
	page.Hide();

	wxCommandEvent removed(EVT_PAGE_REMOVED);
	removed.SetEventObject(&page);
	self.ProcessWindowEvent(removed);

	if (notify_empty && !currentPage()) {
		wxCommandEvent empty(EVT_PAGES_EMPTY);
		empty.SetEventObject(&self);
		self.ProcessWindowEvent(empty);
	}
}

template <typename Page>
void Pages<Page>::onCloseRequest(wxCommandEvent &event) {
	removePage(*static_cast<wxWindow *>(event.GetEventObject()), true);
}

#endif

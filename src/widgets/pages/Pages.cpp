#ifdef MYTERMINAL_PAGES_TEMPLATE

#include "widgets/pages/Pages.h"

#include <memory>
#include <type_traits>
#include <utility>

template <typename Page>
Pages<Page>::~Pages() {
	self.Unbind(EVT_PAGE_CLOSE_REQUEST, &Pages::onCloseRequest, this);
}

template <typename Page>
template <typename Concrete, typename... Args>
std::unique_ptr<Concrete> Pages<Page>::addPage(const wxString &title, Args &&...args) {
	static_assert(std::is_base_of_v<Page, Concrete>, "an added page must derive from the container's page type");
	std::unique_ptr<Concrete> page = std::make_unique<Concrete>(&self, std::forward<Args>(args)...);
	insertPage(*page, title);
	page->SetFocus();
	return page;
}

template <typename Page>
wxWindow &Pages<Page>::window() {
	return self;
}

template <typename Page>
Page *Pages<Page>::current() {
	return static_cast<Page *>(currentPage());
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

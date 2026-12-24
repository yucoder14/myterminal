#ifdef MYTERMINAL_BOOKS_TEMPLATE

#include "widgets/pages/Books.h"

template <typename Page>
bool Books<Page>::multiplePages() const {
	return true;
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
void Books<Page>::insertPage(Page &page, const wxString &title) {
	AddPage(&page, title, true);
}

template <typename Page>
bool Books<Page>::detachPage(wxWindow &page) {
	int index = GetPageIndex(&page);
	if (index == wxNOT_FOUND) {
		return false;
	}
	RemovePage(static_cast<std::size_t>(index));
	return true;
}

template <typename Page>
wxWindow *Books<Page>::currentPage() {
	return GetCurrentPage();
}

template <typename Page>
void Books<Page>::onTabClose(wxAuiNotebookEvent &event) {
	event.Veto();
	wxWindow *page = GetPage(static_cast<std::size_t>(event.GetSelection()));
	if (page) {
		this->requestClose(*page);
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

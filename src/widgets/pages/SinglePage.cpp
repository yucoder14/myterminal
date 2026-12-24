#ifdef MYTERMINAL_SINGLEPAGE_TEMPLATE

#include "widgets/pages/SinglePage.h"

template <typename Page>
bool SinglePage<Page>::multiplePages() const {
	return false;
}

template <typename Page>
void SinglePage<Page>::insertPage(Page &added, const wxString &WXUNUSED(title)) {
	if (page) {
		this->removePage(*page, false);
	}
	page = &added;
	GetSizer()->Add(page, 1, wxEXPAND);
	Layout();
}

template <typename Page>
bool SinglePage<Page>::detachPage(wxWindow &removed) {
	if (&removed != page) {
		return false;
	}
	page = nullptr;
	GetSizer()->Detach(&removed);
	return true;
}

template <typename Page>
wxWindow *SinglePage<Page>::currentPage() {
	return page;
}

#endif

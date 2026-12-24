#ifndef MYTERMINAL_BOOKS_H
#define MYTERMINAL_BOOKS_H

#include <cstddef>

#include <wx/wx.h>
#include <wx/aui/auibook.h>

#include "widgets/pages/Pages.h"

template <typename Page>
class Books : public wxAuiNotebook, public Pages<Page> {
public:
	static constexpr bool MULTIPLE_PAGES = true;
	static constexpr long TAB_STYLE = wxAUI_NB_TOP | wxAUI_NB_TAB_MOVE | wxAUI_NB_CLOSE_ON_ACTIVE_TAB;

	explicit Books(wxWindow *parent)
	: wxAuiNotebook(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, TAB_STYLE),
	  Pages<Page>(static_cast<wxWindow &>(*this)) {
		Bind(wxEVT_AUINOTEBOOK_PAGE_CLOSE, &Books::onTabClose, this);
		Bind(wxEVT_AUINOTEBOOK_PAGE_CHANGED, &Books::onPageChanged, this);
	}

	void selectNext() override;
	void selectPrevious() override;
	void select(std::size_t index) override;

protected:
	void insertPage(Page &page, const wxString &title) override;
	bool detachPage(wxWindow &page) override;
	wxWindow *currentPage() override;

private:
	void onTabClose(wxAuiNotebookEvent &event);
	void onPageChanged(wxAuiNotebookEvent &event);
};

#define MYTERMINAL_BOOKS_TEMPLATE
#include "widgets/pages/Books.cpp"

#endif

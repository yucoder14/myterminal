#ifndef MYTERMINAL_BOOKS_H
#define MYTERMINAL_BOOKS_H

#include <cstddef>
#include <memory>
#include <type_traits>

#include <wx/wx.h>
#include <wx/aui/auibook.h>

#include "widgets/Events.h"

template <typename Page>
class Books : public wxAuiNotebook {
	static_assert(std::is_base_of_v<wxWindow, Page>, "a page must be a wxWindow");

public:
	static constexpr bool MULTIPLE_PAGES = true;

	explicit Books(wxWindow *parent)
	: wxAuiNotebook(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxAUI_NB_DEFAULT_STYLE) {
		Bind(EVT_PAGE_CLOSE_REQUEST, &Books::onCloseRequest, this);
		Bind(wxEVT_AUINOTEBOOK_PAGE_CLOSE, &Books::onTabClose, this);
		Bind(wxEVT_AUINOTEBOOK_PAGE_CHANGED, &Books::onPageChanged, this);
	}

	template <typename... Args>
	std::unique_ptr<Page> addPage(const wxString &title, Args &&...args);

	void closeCurrent();
	void closeAll();
	void selectNext();
	void selectPrevious();
	void select(std::size_t index);

private:
	void requestClose(wxWindow &page);
	void removePageAt(std::size_t index, bool notify_empty);
	void onCloseRequest(wxCommandEvent &event);
	void onTabClose(wxAuiNotebookEvent &event);
	void onPageChanged(wxAuiNotebookEvent &event);
};

#define MYTERMINAL_BOOKS_TEMPLATE
#include "widgets/books/Books.cpp"

#endif

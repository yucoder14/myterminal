#ifndef MYTERMINAL_SINGLEPAGE_H
#define MYTERMINAL_SINGLEPAGE_H

#include <cstddef>
#include <memory>
#include <type_traits>

#include <wx/wx.h>

#include "widgets/Events.h"

template <typename Page>
class SinglePage : public wxPanel {
	static_assert(std::is_base_of_v<wxWindow, Page>, "a page must be a wxWindow");

public:
	static constexpr bool MULTIPLE_PAGES = false;

	explicit SinglePage(wxWindow *parent)
	: wxPanel(parent, wxID_ANY) {
		SetSizer(std::make_unique<wxBoxSizer>(wxVERTICAL).release());
		Bind(EVT_PAGE_CLOSE_REQUEST, &SinglePage::onCloseRequest, this);
	}

	template <typename... Args>
	std::unique_ptr<Page> addPage(const wxString &title, Args &&...args);

	void closeCurrent();
	void closeAll();
	void selectNext();
	void selectPrevious();
	void select(std::size_t index);

private:
	void removePage(bool notify_empty);
	void onCloseRequest(wxCommandEvent &event);

	Page *page = nullptr;
};

#define MYTERMINAL_SINGLEPAGE_TEMPLATE
#include "widgets/single/SinglePage.cpp"

#endif

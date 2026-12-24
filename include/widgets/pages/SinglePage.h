#ifndef MYTERMINAL_SINGLEPAGE_H
#define MYTERMINAL_SINGLEPAGE_H

#include <memory>

#include <wx/wx.h>

#include "widgets/pages/Pages.h"

template <typename Page>
class SinglePage : public wxPanel, public Pages<Page> {
public:
	explicit SinglePage(wxWindow *parent)
	: wxPanel(parent, wxID_ANY),
	  Pages<Page>(static_cast<wxWindow &>(*this)) {
		SetSizer(std::make_unique<wxBoxSizer>(wxVERTICAL).release());
	}

	bool multiplePages() const override;

protected:
	void insertPage(Page &added, const wxString &title) override;
	bool detachPage(wxWindow &removed) override;
	wxWindow *currentPage() override;

private:
	Page *page = nullptr;
};

#define MYTERMINAL_SINGLEPAGE_TEMPLATE
#include "widgets/pages/SinglePage.cpp"

#endif

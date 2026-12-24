#ifndef MYTERMINAL_PAGES_H
#define MYTERMINAL_PAGES_H

#include <cstddef>
#include <memory>
#include <type_traits>

#include <wx/wx.h>

#include "widgets/Events.h"

template <typename Page>
class Pages {
	static_assert(std::is_base_of_v<wxWindow, Page>, "a page must be a wxWindow");

public:
	explicit Pages(wxWindow &window)
	: self(window) {
		self.Bind(EVT_PAGE_CLOSE_REQUEST, &Pages::onCloseRequest, this);
	}
	virtual ~Pages();
	Pages(const Pages &) = delete;
	Pages &operator=(const Pages &) = delete;

	template <typename Concrete, typename... Args>
	std::unique_ptr<Concrete> addPage(const wxString &title, Args &&...args);

	wxWindow &window();
	Page *current();
	virtual bool multiplePages() const = 0;
	void closeCurrent();
	void closeAll();
	virtual void selectNext();
	virtual void selectPrevious();
	virtual void select(std::size_t index);

protected:
	virtual void insertPage(Page &page, const wxString &title) = 0;
	virtual bool detachPage(wxWindow &page) = 0;
	virtual wxWindow *currentPage() = 0;

	void requestClose(wxWindow &page);
	void removePage(wxWindow &page, bool notify_empty);

private:
	void onCloseRequest(wxCommandEvent &event);

	wxWindow &self;
};

#define MYTERMINAL_PAGES_TEMPLATE
#include "widgets/pages/Pages.cpp"

#endif

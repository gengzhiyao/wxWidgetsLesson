#pragma once
#include <wx/wx.h>
class Layout:public wxApp
{
public:
	virtual bool OnInit() override;
};

class UseBoxSizer:public wxFrame
{
public:
	UseBoxSizer(wxWindow* parent, wxWindowID id, const wxString& title);

private:

};

class UseGridSizer :public wxFrame
{
public:
	UseGridSizer(wxWindow* parent, wxWindowID id, const wxString& title);
};

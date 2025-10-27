#pragma once
#include <wx/wx.h>
class MenuAndTool:public wxApp
{
public:
	virtual bool OnInit() override;
};

class MyFrame:public wxFrame
{
public:
	MyFrame(wxWindow* parent, wxWindowID id, const wxString& title);
private:
	void OnExMenuClk(wxCommandEvent& event);
};

class UseSizer :public wxFrame
{
public:
	UseSizer(wxWindow* parent, wxWindowID id, const wxString& title);
};
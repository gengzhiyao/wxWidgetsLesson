#pragma once
#include <wx/wx.h>

class DialogApp:public wxApp
{
public:
	virtual bool OnInit() override;
};

class UseDialog : public wxFrame
{
public:
	UseDialog(wxWindow* parent, wxWindowID id, const wxString& title);
	void OnMsgBtnClk(wxCommandEvent& event);
	void OnFileBtnClk(wxCommandEvent& event);
};



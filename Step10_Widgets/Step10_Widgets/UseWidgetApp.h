#pragma once
#include <wx/wx.h>
#include <wx/tglbtn.h>

class UseWidgetApp : public wxApp
{
public:
	virtual bool OnInit() override;
};

class CheckBox : public wxFrame
{
public:
	CheckBox(wxWindow* parent, wxWindowID id, const wxString& title);
	void OnCheckBoxChange(wxCommandEvent& event);
	void OnTglBtnChange(wxCommandEvent& event);
};

class TglBtnHandler : public wxToggleButton
{
public:
	TglBtnHandler(wxWindow* parent, wxWindowID id, const wxString& label);
	void TglHandler(wxCommandEvent& event);
};

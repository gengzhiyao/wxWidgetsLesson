#pragma once
#include <wx/wx.h>

#define ID_Plus 10001
#define ID_Minus 10002

class MyApp :public wxApp
{
public:
	virtual bool OnInit() override;
};

class LeftPanel :public wxPanel
{
public:
	LeftPanel(wxWindow* parent);
	int count = 0;
	wxButton* btnPlus;
	wxButton* btnMinus;

	void OnPlusClk(wxCommandEvent& event);
	void OnMinusClk(wxCommandEvent& event);


};

class RightPanel :public wxPanel
{
public:
	RightPanel(wxWindow* parent);
	wxStaticText* countText;
};


class Communication :public wxFrame
{
public:
	Communication(wxWindow* parent, wxWindowID id, const wxString& title);
	LeftPanel* m_LeftPanel;
	RightPanel* m_rightPanel;
};




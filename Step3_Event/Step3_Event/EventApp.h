#pragma once
#include <wx/wxprec.h>

class EventApp :public wxApp
{
	virtual bool OnInit();
};



class EventFrame :public wxFrame
{
public:
	EventFrame();
	EventFrame(wxWindow* parent, wxWindowID id, const wxString& title);
	void OnClick1(wxCommandEvent& event);
	void OnClick2(wxCommandEvent& event);
	void OnMouseEnter(wxMouseEvent& event);
	void OnMouseClick(wxMouseEvent& event);
private:

};



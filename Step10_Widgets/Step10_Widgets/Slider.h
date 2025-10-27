#pragma once
#include <wx/wx.h>

class Mypanel :public wxPanel
{
public:
	explicit Mypanel(wxFrame* parent);
	void OnPaint(wxPaintEvent& event);
	void OnScroll(wxCommandEvent& event);

	wxSlider* slider;
	int fill;
};

class Slider: public wxFrame
{
public:
	Slider(const wxString& title);

	Mypanel* panel;
};

const int ID_SLIDER = 100;

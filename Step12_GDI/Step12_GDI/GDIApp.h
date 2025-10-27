#pragma once
#include <wx/wx.h>

class GDIApp:public wxApp
{
public:
	virtual bool OnInit() override;
};

class Line : public wxFrame
{
public:
	Line(wxWindow* parent, wxWindowID id, const wxString& title);
	void OnPaint(wxPaintEvent& event);
};

class Pen : public wxFrame
{
public:
	Pen(wxWindow* parent, wxWindowID id, const wxString& title);
	void OnPaint(wxPaintEvent& event);
};

class MultiShape : public wxFrame
{
public:
	MultiShape(wxWindow* parent, wxWindowID id, const wxString& title);
	void OnPaint(wxPaintEvent& event);
};
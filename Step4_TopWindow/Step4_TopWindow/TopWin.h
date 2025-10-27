#pragma once
#include "wx/mdi.h"
#include <wx/wxprec.h>
#include <wx/notebook.h>

class TopWin:public wxApp
{
	virtual bool OnInit();
};

class MyFrame:public wxFrame
{
public:
	MyFrame();
	MyFrame(wxWindow* parent, wxWindowID id, const wxString& title);
};

class ParentWindow:public wxMDIParentFrame
{
public:
	ParentWindow(wxWindow* parent,wxWindowID id,const wxString& title);
private:

};

class ChildWindow :public wxMDIChildFrame
{
public:
	ChildWindow(wxMDIParentFrame* parent, wxWindowID id, const wxString& title);
private:

};

class MyPanel:public wxPanel
{
public:
	MyPanel();
	MyPanel(wxWindow* parent, wxWindowID id);
	void InitHandler(wxInitDialogEvent& event);
};

class MyNotebook:public wxNotebook
{
public:
	MyNotebook();
	MyNotebook(wxWindow*parent,wxWindowID id);

};


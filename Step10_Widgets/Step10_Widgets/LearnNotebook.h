#pragma once
#include <wx/wx.h>
#include <wx/grid.h>
#include <wx/notebook.h>

class LearnNotebook:public wxFrame
{
public:
	LearnNotebook(wxWindow* parent, wxWindowID id, const wxString& title);
};

class ExcelGrid :public wxGrid
{
public:
	ExcelGrid(wxNotebook* parent);
};


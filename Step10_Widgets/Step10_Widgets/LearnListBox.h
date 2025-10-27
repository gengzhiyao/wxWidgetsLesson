#pragma once
#include <wx/wx.h>

class Panel :public wxPanel
{
public:
	Panel(wxWindow* parent);
	wxListBox* listbox;
	void OnItemNew(wxCommandEvent& event);
	void OnItemDelete(wxCommandEvent& event);
	void OnItemClear(wxCommandEvent& event);
	void OnItemRename(wxCommandEvent& event);
};

class LearnListBox:public wxFrame
{
public:
	LearnListBox(wxWindow* parent, wxWindowID id, const wxString& title);
	Panel* m_groundPanel;
};


#define ID_ITEMNEW 110
#define ID_ITEMDELETE 111
#define ID_ITEMCLEAR 112
#define ID_ITEMRENAME 113
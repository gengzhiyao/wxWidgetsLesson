#pragma once
#include <wx/wx.h>
#include <wx/treectrl.h>
#include <wx/dirctrl.h>
#include <wx/dir.h>
#include <wx/splitter.h>
#include <wx/dnd.h>
#include <wx/listctrl.h>

class UseDrahApp :public wxApp
{
public:
	virtual bool OnInit() override;
};

class DragFrame:public wxFrame
{
public:
	DragFrame(wxWindow* parent, wxWindowID id, const wxString& title);

	void OnSelect(wxCommandEvent& event);
	void OnDragInit(wxListEvent& event);
public:
	wxListCtrl* listctl1;
	wxListCtrl* listctl2;
	wxGenericDirCtrl* genericDirCtl;
};

/// @brief 对于文件拖放，wxwidgets中有预定义的wxTextDropTarget类
class MyTextDropTarget :public wxTextDropTarget
{
public:
	MyTextDropTarget(wxListCtrl* owner);
	virtual bool OnDropText(wxCoord x, wxCoord y, const wxString& data);

	wxListCtrl* m_owner;
};

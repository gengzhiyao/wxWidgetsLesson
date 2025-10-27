#include "MenuAndTool.h"
#include <wx/menu.h>
#include <wx/sizer.h>

bool MenuAndTool::OnInit()
{
	MyFrame* fundmentalFrame = new MyFrame(nullptr, wxID_ANY, "fundmental");
	fundmentalFrame->Show();
	UseSizer* useSizer = new UseSizer(nullptr, wxID_ANY, "Use Sizer");
	useSizer->Show();
	return true;
}

IMPLEMENT_APP(MenuAndTool);

MyFrame::MyFrame(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent, id, title)
{
	//菜单栏
	wxMenuBar* menubar = new wxMenuBar();
	wxMenu* file = new wxMenu();
	file->Append(wxID_NEW, "&New");
	file->Append(wxID_OPEN, "&Open");
	file->Append(wxID_SAVE, "&Save");
	file->Append(wxID_EXIT, wxT("&Exit"));
	file->AppendSeparator();
	wxMenu* imp = new wxMenu();
	imp->Append(wxID_ANY, wxT("Import newsfeed list..."));
	imp->Append(wxID_ANY, wxT("Import bookmarks.."));
	file->AppendSubMenu(imp, "Import");
	wxMenu* about = new wxMenu();
	about->Append(wxID_ANY, "About");
	menubar->Append(file,"&File");
	menubar->Append(about, "&About");
	SetMenuBar(menubar);
	Bind(wxEVT_MENU, &MyFrame::OnExMenuClk, this, wxID_EXIT);
}

void MyFrame::OnExMenuClk(wxCommandEvent& event)
{
	Destroy();
}

UseSizer::UseSizer(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent, id, title)
{
	//wxFrame控件有一个特殊的内置Sizer，我们只能在这个wxFrame这个容器内放置一个控件，这个控件会占据frame除菜单栏和状态栏等的全部区域。
	wxTextCtrl* textCtrl = new wxTextCtrl(this,wxID_ANY,"",wxDefaultPosition,wxSize(250,150));
	Centre();///是Center的别名函数，功能一模一样
}
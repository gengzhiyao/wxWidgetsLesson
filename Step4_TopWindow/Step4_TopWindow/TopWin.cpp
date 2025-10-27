#include "TopWin.h"
#include "wx/mdi.h"
#include <wx/wxprec.h>
#include <wx/artprov.h>
#include "XPM.xpm"
#ifndef WX_PRECOMP
#include <wx/wx.h>
#endif

/// @brief 找到XPM.xmp文件中的这个数组，以便程序使用
extern const char* const XPM_xpm[];

bool TopWin::OnInit()
{
	ParentWindow* parentwin = new ParentWindow(nullptr, wxID_ANY, "parentwindow");
	wxMenuBar* menubar = new wxMenuBar();
	parentwin->SetMenuBar(menubar);    ///强制规定：一个父窗口必须拥有一个菜单栏
	ChildWindow* childwin = new ChildWindow(parentwin, wxID_ANY, "childwindow");
	parentwin->Show(true);
	childwin->Show(true);
	MyFrame* frame = new MyFrame(nullptr, wxID_ANY, "frame");
	frame->Show();

	MyPanel* panel = new MyPanel(frame, wxID_ANY);
	panel->InitDialog();

	//以下展示创建notebook窗口
	MyFrame* notebookFrame = new MyFrame(nullptr, wxID_ANY, "notebookUser");
	wxBitmap bitmap(XPM_xpm);
	wxIcon icon; icon.CopyFromBitmap(bitmap);
	notebookFrame->SetIcon(icon);
	MyNotebook* notebook = new MyNotebook(notebookFrame, wxID_ANY);
	MyPanel* notebookpanel1 = new MyPanel(notebook, wxID_ANY);
	MyPanel* notebookpanel2 = new MyPanel(notebook, wxID_ANY);
	MyPanel* notebookpanel3 = new MyPanel(notebook, wxID_ANY);
	notebook->AddPage(notebookpanel1, "Page 1", true);
	notebook->AddPage(notebookpanel2, "Page 2", false);
	notebook->AddPage(notebookpanel3, "Page 3", false);
	notebookFrame->Show();
	return true;
}

/// @brief 展示如何使用png图片和ico资源作为窗口的图标
/// @param parent 
/// @param id 
/// @param title 
MyFrame::MyFrame(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent, id, title)
{
	/**
	* 目前，如果想使用图片资源，只有两种解决方式
	* 1. 程序中直接使用图片的名字作为参数
	* 2. 由于在将资源添加进VS的资源文件时，resource.h文件会自动为该资源文件进行编码
	* 因此，当使用这样方法-> SetIcon(wxIcon("IDI_ICON1", wxBITMAP_TYPE_ICO_RESOURCE));时，
	* 其中的IDI_ICON1在预编译阶段被替换为了数字，导致找不到资源；解决的办法就是将resource.h的自动产生的宏定义注释掉
	* 
	* !!!另外，资源文件中给png文件的类型是PNG，为了正确使用，你需要在rc文件中将PNG改为RCDATA形式
	* 如    IDB_PNG1                RCDATA              "Png.png"
	* 另外，处理PNG资源时，还要添加：  wxImage::AddHandler(new wxPNGHandler);  必须注册PNG处理器
	*/
	//SetIcon(wxIcon("myico.ico",wxBITMAP_TYPE_ICO));
	SetIcon(wxIcon("IDI_ICON1", wxBITMAP_TYPE_ICO_RESOURCE));
}

wxIMPLEMENT_APP(TopWin);

ParentWindow::ParentWindow(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxMDIParentFrame(parent, id, title)
{
	// 初始化wxWidgets应用后
	wxImage::AddHandler(new wxPNGHandler); // 必须注册PNG处理器

	// 加载位图
	wxBitmap bitmap;
	if (bitmap.LoadFile("IDB_PNG1", wxBITMAP_TYPE_PNG_RESOURCE))
	{
		wxIcon icon;
		icon.CopyFromBitmap(bitmap);
		SetIcon(icon);
	}
	else
	{
		wxLogError("无法加载PNG资源");
	}
}

ChildWindow::ChildWindow(wxMDIParentFrame* parent, wxWindowID id, const wxString& title)
	:wxMDIChildFrame(parent,id,title)
{

}

MyPanel::MyPanel(wxWindow* parent, wxWindowID id)
	:wxPanel(parent, id)
{
	this->Bind(wxEVT_INIT_DIALOG, &MyPanel::InitHandler, this);
}

void MyPanel::InitHandler(wxInitDialogEvent& event)
{
	//wxMessageBox("init mypanel");
}
 
MyNotebook::MyNotebook(wxWindow* parent, wxWindowID id)
	:wxNotebook(parent, id)
{

}

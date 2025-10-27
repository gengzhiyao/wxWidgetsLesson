// wxWidgets "Hello World" Program
// For compilers that support precompilation, includes "wx/wx.h".
#include <wx/wxprec.h>
#include <wx/artprov.h>
#include "Step1.h"
#ifndef WX_PRECOMP
#include <wx/wx.h>
#endif

bool MyApp::OnInit()
{
	MyFrame* frame = new MyFrame();
	frame->Show(true);

	auto frame1 = new Framework("TowxWidgets");
	frame1->Show(true);

	auto sonOfFramework = new SonOfFramework(frame1, wxID_ANY, "Son");
	sonOfFramework->Show(true);

	auto otherFrame = new OtherFrame("Other Frame");
	otherFrame->Show(true);
	return true;
}

Framework::Framework(const wxString& title) : wxFrame(nullptr, wxID_ANY, title)
{
	auto menuFile = new wxMenu();
	menuFile->Append(wxID_EXIT, "&Exit\tCtrl-Q", "Quit this program");
	auto menuHelp = new wxMenu();
	menuHelp->Append(wxID_ABOUT, "&About\tF1", "Show about dialog");
	auto menuOpen = new wxMenu();
	menuOpen->Append(wxID_OPEN, "&Open\tF2", "Open File ...");
	auto menuBar = new wxMenuBar();
	menuBar->Append(menuFile, "&File");
	menuBar->Append(menuHelp, "&Help");
	menuBar->Append(menuOpen, "&OpenFile");
	SetMenuBar(menuBar);
	CreateStatusBar();
	SetStatusText("Welcome to wxWidgets!");

	Bind(wxEVT_MENU, &Framework::OnClose, this, wxID_EXIT);
	Bind(wxEVT_MENU, &Framework::OnClick, this, wxID_ABOUT);
	Bind(wxEVT_MENU, &Framework::OpenFile, this, wxID_OPEN);
};
Framework::~Framework() {};
void Framework::OnClose(wxCommandEvent& event)
{
	Close(true);
	wxTheApp->Exit();
};
void Framework::OnClick(wxCommandEvent& event)
{
	wxLogMessage("About: Hello world from wxWidgets!");
};

void Framework::OpenFile(wxCommandEvent& event)
{
	wxMessageBox("openfile");
}

enum { ID_Hello = 1 };

wxIMPLEMENT_APP(MyApp);

MyFrame::MyFrame() : wxFrame(nullptr, wxID_ANY, "Hello World",wxPoint(100,10),wxSize(200,200))
{
	wxMenu* menuFile = new wxMenu;
	menuFile->Append(ID_Hello, "&Hello...\tCtrl-H",
		"Help string shown in status bar for this menu item");
	menuFile->AppendSeparator();
	menuFile->Append(wxID_EXIT);
	wxMenu* menuHelp = new wxMenu;   wxMenu* a = new wxMenu();  a->Append(wxID_ABORT, "dianji", "这是提示");
	menuHelp->Append(wxID_ABOUT);
	wxMenuBar* menuBar = new wxMenuBar;
	menuBar->Append(menuFile, "&File");
	menuBar->Append(menuHelp, "&Help");   menuBar->Append(a, "&new");
	SetMenuBar(menuBar);
	CreateStatusBar();
	SetStatusText("Welcome to wxWidgets!");
	wxButton* button = new wxButton(this, wxID_ANY, "click");
	button->Bind(wxEVT_BUTTON, &MyFrame::OnExit, this);
	Bind(wxEVT_MENU, &MyFrame::OnHello, this, ID_Hello);
	Bind(wxEVT_MENU, &MyFrame::OnAbout, this, wxID_ABOUT);
	Bind(wxEVT_MENU, &MyFrame::OnExit, this, wxID_EXIT);
	Bind(wxEVT_CLOSE_WINDOW, &MyFrame::OnCloseWin, this, wxID_CLOSE);

	wxToolBar* toolBar = CreateToolBar();  // 使用框架的 CreateToolBar() 方法，会自动为其添加父窗口。
	//也可以使用构造函数为其指定父窗口

	// 添加工具项（例如：一个工具按钮）
	toolBar->AddTool(wxID_NEW, "New", wxArtProvider::GetBitmap(wxART_NEW));
	toolBar->AddTool(wxID_OPEN, "Open", wxArtProvider::GetBitmap(wxART_FILE_OPEN));
	toolBar->AddTool(wxID_EXIT, "Exit", wxArtProvider::GetBitmap(wxART_QUIT));

	// 必须调用 Realize()
	toolBar->Realize();
}
void MyFrame::OnExit(wxCommandEvent& event)
{
	//Close(true);
	Destroy();
	wxTheApp->Exit();
}

void MyFrame::OnCloseWin(wxCloseEvent& event)
{
	Destroy();
	wxTheApp->Exit();
}
void MyFrame::OnAbout(wxCommandEvent& event)
{
	wxMessageBox("This is a wxWidgets Hello World example", "About Hello World",wxOK | wxICON_INFORMATION);
}
void MyFrame::OnHello(wxCommandEvent& event)
{
	wxLogMessage("Hello world from wxWidgets!");
}

SonOfFramework::SonOfFramework(const wxString& title)
	: wxFrame(nullptr, wxID_ANY, title)
{
	auto menuFile = new wxMenu();
	menuFile->Append(wxID_EXIT, "&Exit\tCtrl-Q", "Quit this program");
	auto menuEdit = new wxMenu();
	menuEdit->Append(wxID_EDIT, "&Edit\tCtrl-E", "Edit the current file");
	auto menuBar = new wxMenuBar();
	menuBar->Append(menuFile, "&File");
	menuBar->Append(menuEdit, "&Edit");
	SetMenuBar(menuBar);
	CreateStatusBar();
}

SonOfFramework::SonOfFramework(wxWindow* parent, wxWindowID id,
	const wxString& title, const wxPoint& pos,
	const wxSize& size)
	: wxFrame(parent, id, title, pos, size)
{
	auto menuFile = new wxMenu();
	menuFile->Append(wxID_EXIT, "&Exit\tCtrl-Q", "Quit this program");
	auto menuEdit = new wxMenu();
	menuEdit->Append(wxID_EDIT, "&Edit\tCtrl-E", "Edit the current file");
	auto menuBar = new wxMenuBar();
	menuBar->Append(menuFile, "&File");
	menuBar->Append(menuEdit, "&Edit");
	SetMenuBar(menuBar);
	CreateStatusBar();

	Bind(wxEVT_MENU, &SonOfFramework::OnQuit, this, wxID_EXIT);
	Bind(wxEVT_MENU, &SonOfFramework::OnEdit, this, wxID_EDIT);
};

void SonOfFramework::OnQuit(wxCommandEvent& event) { Close(true); };

void SonOfFramework::OnEdit(wxCommandEvent& event)
{
	wxLogMessage("Edit the File...");
};

OtherFrame::OtherFrame() {}

OtherFrame::~OtherFrame() {}

OtherFrame::OtherFrame(const wxString& title)
	: wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxSize(250, 150))
{
	// 创建一个面板
	auto* panel = new wxPanel(this, wxID_ANY);

	// 创建按钮
	auto* button =
		new wxButton(panel, 33, L"按我!", wxPoint(60, 40), wxSize(100, 30));
	auto* button2 =
		new wxButton(panel, 25, L"别按!", wxPoint(220, 40), wxSize(100, 30));

	// 绑定按钮点击事件
	// 这里要表达的意思是：所有范围内的按钮点击事件都将被处理，都会出发这个Lambda表达式。
	// 与其他不同的地方在于，这里是使用了Lambda表达式来处理事件，而不是通过绑定成员函数的形式。
	Bind(wxEVT_BUTTON,
		[](wxCommandEvent& event)
		{
			if (event.GetId() == 25)
			{
				wxMessageBox(wxT("都叫你别按！"), wxT("别按"), wxOK | wxICON_INFORMATION);
			}
			else
			{
				wxMessageBox(wxT("你好！"), wxT("按我"), wxOK | wxICON_INFORMATION);
			}
		},
		20, 40);
}

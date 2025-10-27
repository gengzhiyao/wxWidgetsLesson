#pragma once
#include <wx/wxprec.h>
class Step1
{
};

class MyApp : public wxApp
{
public:
	virtual bool OnInit();  // 程序入口点，虚函数，在该函数中可以在创建窗口之前进行初始化操作，比如链接数据库。
	// 每个程序只能拥有一个程序入口点，但可以有多个窗口。例如可以在OnInit函数中创建多个窗口对象，在应用程序启动时显示这些窗口。
};

class MyFrame : public wxFrame
{
public:
	MyFrame();

private:
	void OnHello(wxCommandEvent& event);
	void OnExit(wxCommandEvent& event);
	void OnCloseWin(wxCloseEvent& event);
	void OnAbout(wxCommandEvent& event);
};

class Framework : public wxFrame
{
public:
	Framework(const wxString& title);
	Framework(wxWindow* parent, wxWindowID id = wxID_ANY,
		const wxString& title = "wxWidgets Framework",
		const wxPoint& pos = wxDefaultPosition,
		const wxSize& size = wxDefaultSize,
		long style = wxDEFAULT_FRAME_STYLE | wxTAB_TRAVERSAL);
	~Framework();
	void OnClose(wxCommandEvent& event);
	void OnClick(wxCommandEvent& event);
	void OpenFile(wxCommandEvent& event);
private:
};

class SonOfFramework : public wxFrame
{
public:
	SonOfFramework(const wxString& title);
	SonOfFramework(wxWindow* parent, wxWindowID id = wxID_ANY,
		const wxString& title = "1",
		const wxPoint& pos = wxDefaultPosition,
		const wxSize& size = wxDefaultSize);
	void OnQuit(wxCommandEvent& event);
	void OnEdit(wxCommandEvent& event);
};

class OtherFrame : public wxFrame
{
public:
	OtherFrame();
	OtherFrame(const wxString& title);
	~OtherFrame();

private:
};
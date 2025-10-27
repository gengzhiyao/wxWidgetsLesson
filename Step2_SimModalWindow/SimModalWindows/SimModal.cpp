#include <wx/wxprec.h>
#include <wx/artprov.h>
#include "SimModal.h"
#include "wx/evtloop.h"
#ifndef WX_PRECOMP
#include <wx/wx.h>
#endif

bool myApplication::OnInit()
{
	MainFrame* mainframe = new MainFrame(NULL, wxID_ANY, "main window. ");
	mainframe->Show(true);
	return true;
}

wxIMPLEMENT_APP(myApplication);

MainFrame::MainFrame(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent, id, title)
{
	wxButton* btn = new wxButton(this, IDOpen, "open modal");
	btn->Bind(wxEVT_BUTTON, &MainFrame::OnOpenClk, this, IDOpen);
}

void MainFrame::OnOpenClk(wxCommandEvent& event)
{
	mymodal = new ModalFrame(this, wxID_ANY, "this is a modal window. ");
	mymodal->ShowModal();
	
}

ModalFrame::ModalFrame(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent, id, title)
{
	wxButton* btn = new wxButton(this, IDClose, "close modal.");
	btn->Bind(wxEVT_BUTTON, &ModalFrame::OnCloseClk, this, IDClose);
	this->Bind(wxEVT_CLOSE_WINDOW, &ModalFrame::OnWindowClose, this);
}

void ModalFrame::OnCloseClk(wxCommandEvent& event)
{
	if (modalLoop)
	{
		modalLoop->Exit();
		//wxMessageBox("退出循环");
		//delete modalLoop;//这里不用手动delete了，因为delete this会自动将这个成员处理掉
	}
	Destroy();
	//delete this;
}

void ModalFrame::OnWindowClose(wxCloseEvent& event)
{
	wxMessageBox("X");
}

void ModalFrame::ShowModal()
{
	modalLoop = new wxModalEventLoop(this);//为当前窗口创建一个阻塞式的本地事件处理循环
	//wxMessageBox("开启模态");
	this->Show();
	modalLoop->Run();///不要在构造函数中执行Run方法，这样会阻塞对象的创建过程
	//wxMessageBox("关闭模态");
	//delete modalLoop;
	//modalLoop = nullptr;
	delete this;
}



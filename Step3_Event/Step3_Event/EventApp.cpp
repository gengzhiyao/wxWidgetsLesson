#include "EventApp.h"
#include <wx/wxprec.h>
#include <wx/artprov.h>
#ifndef WX_PRECOMP
#include <wx/wx.h>
#endif

//事件有两种类型：基本事件和命令事件 命令事件在不被捕获的情况下会向上传播，但基本事件不会 在事件被捕获之后，可以调用skip方法，使事件继续向上传播

enum IDNumber
{
	myIDClick1 = 10001,
	myIDClick2 = 10002,
	myIDClick3 = 10003,
	myIDClick4 = 10004,
};

bool EventApp::OnInit()
{
	EventFrame* eventframe=new EventFrame(NULL, wxID_ANY, "Default");
	eventframe->SetSize(400, 300);
	eventframe->Show();

	return true;
}

wxIMPLEMENT_APP(EventApp);

EventFrame::EventFrame(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent, id, title, wxDefaultPosition, wxSize(400, 300))
{
	auto* panel = new wxPanel(this, myIDClick4);
	wxButton* btn1 = new wxButton(panel, myIDClick1, "btn1",wxPoint(10,10),wxSize(50,20));
	///以下是覆盖行为
	Bind(wxEVT_BUTTON, &EventFrame::OnClick1, this, myIDClick1); 
	//btn1->Connect(wxEVT_BUTTON, wxCommandEventHandler(EventFrame::OnClick1));
	//Connect(wxEVT_BUTTON, wxCommandEventHandler(EventFrame::OnClick1));
	Bind(wxEVT_BUTTON, &EventFrame::OnClick2, this, myIDClick1);

	///以下是同一个ID绑定不同的事件类型
	//实际上，panel->Bind(wxEVT_LEFT_DOWN, &EventFrame::OnMouseEnter, this);也是可以的，因为panel本身就包含了ID
	panel->Bind(wxEVT_ENTER_WINDOW, &EventFrame::OnMouseEnter, this, myIDClick4);
	panel->Bind(wxEVT_LEFT_DOWN, &EventFrame::OnMouseClick, this, myIDClick4);
	
	wxButton* btn2 = new wxButton(panel, myIDClick3, "btn2", wxPoint(80, 10), wxSize(50, 20));
	//Connect(wxEVT_BUTTON, wxCommandEventHandler(EventFrame::OnClick1));

	///关于skip()函数的使用机制
	/**
	* 1. 对用同一个ID绑定多个不同类型事件处理器的情况：只要两个事件类型不同，即使不调用skip方法，事件也会向两条支线分别进行传递，skip只影响同一事件的传播机制
	* 2. 基本事件和命令事件的事件传递方式不一样，只有命令事件可以向父容器进行传播
	* 3.  ****对于覆盖行为**** wxwidgets默认只绑定OnClick2事件  但是！若在OnClick1方法中声明了Skip方法，这就告知了编译器说：不要终止该事件，要继续查找并触发下一个匹配的事件处理器，因此，一旦OnClick1中调用了Skip方法，两个事件处理器都会被调用。
	* 可以使用veto方法否决事件
	*/
}

void EventFrame::OnClick1(wxCommandEvent& event)
{
	int id = event.GetId();
	if (id==myIDClick1)
	{
		wxMessageBox("OnClick1 "+wxString::Format(wxT("%i"),id));
	}
	else if (id==myIDClick2)
	{
		wxMessageBox("OnClick1:myIDClick2");
	}
	else if (id == myIDClick3)
	{
		wxMessageBox("OnClick1:myIDClick3");
	}
}

void EventFrame::OnClick2(wxCommandEvent& event)
{
	int id = event.GetId();
	if (id == myIDClick1)
	{
		wxMessageBox("OnClick2:myIDClick1");
	}
	else if (id == myIDClick2)
	{
		wxMessageBox("OnClick2:myIDClick2");
	}
}

void EventFrame::OnMouseEnter(wxMouseEvent& event)
{
	wxMessageBox("enter");
}

void EventFrame::OnMouseClick(wxMouseEvent& event)
{
	wxMessageBox("click");
}

///关于窗口的Close和Destroy方法的区别：
/**
* 调用Close方法会触发wxEVT_CLOSE_WINDDOW事件；但调用Destroy方法不会发出任何事件，会强制销毁窗口，立刻清理资源
* 如果要执行保存文件的逻辑，在点击X号时，应该要弹出对话框，这个对话框应是wxEVT_CLOSE_WINDDOW触发的，并在相应的事件处理器中调用Destroy方法，清理资源
*/
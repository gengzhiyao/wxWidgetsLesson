#include "UseWidgetApp.h"
#include "Slider.h"
#include "LearnListBox.h"
#include "LearnNotebook.h"
#include "LearnScrollWindow.h"

#define 学习ScrolledWindow

bool UseWidgetApp::OnInit()
{
	auto cb1 = new CheckBox(nullptr, wxID_ANY, "CheckBoxFrame");
	auto cb2 = new CheckBox(nullptr, wxID_ANY,"null");
	auto t = new TglBtnHandler(cb2, wxID_ANY, "tglbutton");
	cb1->Show();
	cb2->Show();
#ifdef 学习Slider和绘图
	Slider* sliderframe = new Slider("自定义Slider绘制矩形区域");
	sliderframe->Show();
#endif // 学习Slider和绘图

#ifdef 学习Listbox
	LearnListBox* llb = new LearnListBox(nullptr, wxID_ANY, "ListBox");
	llb->Show();
#endif // 学习Listbox

#ifdef 学习Notebook
	LearnNotebook* nb = new LearnNotebook(nullptr, wxID_ANY, "这是notebook的框架");
	nb->Show();
#endif 

#ifdef 学习ScrolledWindow
	LearnScrollWindow* lsw = new LearnScrollWindow(nullptr, wxID_ANY, "这是scrollwindow的框架");
	lsw->Show();
#endif 

	return true;
}

IMPLEMENT_APP(UseWidgetApp);

CheckBox::CheckBox(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent, id, title)
{
	auto panel = new wxPanel(this);
	wxBoxSizer* bs = new wxBoxSizer(wxVERTICAL);
	
	wxCheckBox* checkbox = new wxCheckBox(panel, wxID_ANY, "checkbox");
	wxToggleButton* tglbtn = new wxToggleButton(panel, wxID_ANY, "togglebtn");
	bs->Add(checkbox, 1, wxEXPAND);
	bs->Add(tglbtn, 1, wxEXPAND);

	panel->SetSizer(bs);

	checkbox->Bind(wxEVT_CHECKBOX, &CheckBox::OnCheckBoxChange, this);
	tglbtn->Bind(wxEVT_TOGGLEBUTTON, &CheckBox::OnTglBtnChange, this);
	//panel->Bind(wxEVT_TOGGLEBUTTON, &CheckBox::OnTglBtnChange, this);///子控件事件绑定到父控件的处理程序，由父控件处理
	///其实直接绑定的话，是需要创建wxToggleButton的派生类，去处理产生的wxEVT_TOGGLEBUTTON事件，示例在下面代码中
}

void CheckBox::OnCheckBoxChange(wxCommandEvent& event)
{
	if (dynamic_cast<wxCheckBox*>(event.GetEventObject())->GetValue())
	{
		wxMessageBox("TRUE");
		this->SetTitle("Checked");
	}
	else
	{
		this->SetTitle("Non Check");
	}
}

void CheckBox::OnTglBtnChange(wxCommandEvent& event)
{
	wxColour color;

	auto parent = dynamic_cast<wxToggleButton*>(event.GetEventObject())->GetParent();

	if (event.IsChecked())
	{
		color.Set(wxT("#25eded"));
		parent->SetBackgroundColour(color);
	}
	else
	{
		color.Set("#ffffff");
		parent->SetBackgroundColour(color);
	}
	parent->Refresh();
}

#pragma region 直接绑定示例程序
/// @brief 直接绑定示例程序，要创建wxToggleButton对象
/// @param parent 
/// @param id 
/// @param label 
TglBtnHandler::TglBtnHandler(wxWindow* parent, wxWindowID id, const wxString& label)
	:wxToggleButton(parent, id, "this is togglebutton")
{
	Bind(wxEVT_TOGGLEBUTTON, &TglBtnHandler::TglHandler, this);
}

void TglBtnHandler::TglHandler(wxCommandEvent& event)
{
	wxMessageBox("wxToggleButton as eventHandler. ");
}
#pragma endregion


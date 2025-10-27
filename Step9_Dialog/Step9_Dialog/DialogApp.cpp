#include "DialogApp.h"

bool DialogApp::OnInit()
{
	auto useMsgDlg = new UseDialog(nullptr, wxID_ANY, "useMsgDlg");
	useMsgDlg->Show();
	return true;
}

IMPLEMENT_APP(DialogApp);

UseDialog::UseDialog(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent,id,title)
{
	wxPanel* panel = new wxPanel(this);
	wxBoxSizer* bs = new wxBoxSizer(wxVERTICAL);

	auto buttonMsg = new wxButton(panel, wxID_ANY, "MsgBtn");
	auto buttonFile = new wxButton(panel, wxID_ANY, "FileBtn");
	bs->Add(buttonMsg, 0);
	bs->Add(buttonFile, 0);
	panel->SetSizer(bs);

	buttonMsg->Bind(wxEVT_BUTTON, &UseDialog::OnMsgBtnClk, this);
	buttonFile->Bind(wxEVT_BUTTON, &UseDialog::OnFileBtnClk, this);


}

/// @brief 使用messagedialog对话框
/// @param event 
void UseDialog::OnMsgBtnClk(wxCommandEvent& event)
{
	wxMessageDialog* msgDlg = new wxMessageDialog(nullptr, "这里放置提示", "这里放置标题", wxOK | wxICON_ERROR);
	msgDlg->ShowModal();
}

/// @brief 打开文件选择对话框
/// @param event 
void UseDialog::OnFileBtnClk(wxCommandEvent& event)
{
	wxFileDialog* fileDlg = new wxFileDialog(nullptr);
	fileDlg->ShowModal();
}

//自定义对话框：继承wxDialog，调用showmodal方法

//DECLARE_EVENT_TABLE()
//BEGIN_EVENT_TABLE
//END_EVENT_TABLE
//wxBEGIN_EVENT_TABLE


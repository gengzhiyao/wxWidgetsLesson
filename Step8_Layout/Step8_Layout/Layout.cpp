#include "Layout.h"
#include <wx/wx.h>

bool Layout::OnInit()
{
	UseBoxSizer* sizerFrame = new UseBoxSizer(nullptr, wxID_ANY, "sizerFrame");
	sizerFrame->Show();

	UseGridSizer* gridSizer = new UseGridSizer(nullptr, wxID_ANY, "GridSizer");
	gridSizer->Show();
	return true;
}

IMPLEMENT_APP(Layout);

UseBoxSizer::UseBoxSizer(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent,id,title)
{
	wxColor col1;
	col1.Set(wxT("#252323"));

	wxPanel* groundPanel = new wxPanel(this, wxID_ANY);
	groundPanel->SetBackgroundColour(col1);

	//垂直布局用于管理两个水平布局
	wxBoxSizer* vsizer = new wxBoxSizer(wxVERTICAL);
	wxBoxSizer* hsizer1 = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer* hsizer2 = new wxBoxSizer(wxHORIZONTAL);

	auto button = new wxButton(groundPanel, wxID_ANY,"button");
	hsizer1->Add(button,1,wxEXPAND);
	vsizer->Add(hsizer1, 1, wxEXPAND);//hsizer1填满剩余空间

	wxButton* button1 = new wxButton(groundPanel, wxID_ANY,"OK");
	wxButton* button2 = new wxButton(groundPanel, wxID_ANY,"Cancel");

	hsizer2->Add(button1);
	hsizer2->Add(button2);

	vsizer->Add(hsizer2, 0, wxALIGN_RIGHT | wxALL, 10);//表示 hsizer2不拉伸，保持原始高度
	groundPanel->SetSizer(vsizer);
}

UseGridSizer::UseGridSizer(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent, id, title,wxDefaultPosition,wxSize(200,200))
{
	wxPanel* panel = new wxPanel(this);
	wxGridSizer* gridsizer = new wxGridSizer(2, 3, 2);

	gridsizer->Add(new wxButton(panel, wxID_OK),1,wxEXPAND|wxALL,5);
	gridsizer->Add(new wxButton(panel, wxID_CANCEL), 1, wxEXPAND | wxALL, 5);
	gridsizer->Add(new wxButton(panel, wxID_DELETE), 1, wxEXPAND | wxALL, 5);
	gridsizer->Add(new wxButton(panel, wxID_HELP), 1, wxEXPAND | wxALL, 5);
	gridsizer->Add(new wxButton(panel, wxID_STOP), 1, wxEXPAND | wxALL, 5);
	gridsizer->Add(new wxButton(panel, wxID_NEW), 1, wxEXPAND | wxALL, 5);

	panel->SetSizer(gridsizer);
	Center();
}
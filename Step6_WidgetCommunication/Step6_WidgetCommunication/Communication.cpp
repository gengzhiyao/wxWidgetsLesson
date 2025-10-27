#include "Communication.h"
#include <wx/wx.h>

bool MyApp::OnInit()
{
	Communication* communication = new Communication(nullptr, wxID_ANY, "Widgets Communication Example");
	communication->Show(true);
	return true;
}

IMPLEMENT_APP(MyApp)

LeftPanel::LeftPanel(wxWindow* parent)
	:wxPanel(parent,-1, wxPoint(0, 0), wxSize(200, 200),wxBORDER_SUNKEN)
{
	btnPlus = new wxButton(this, ID_Plus, wxT("Plus"));
	btnMinus = new wxButton(this, ID_Minus, wxT("Minus"),wxPoint(0,100),wxDefaultSize);

	
}

void LeftPanel::OnPlusClk(wxCommandEvent& event)
{
	Communication* parent = (Communication*)this->GetParent();
	parent->m_rightPanel->countText->SetLabel(wxString::Format(wxT("%d"), ++count));
}

void LeftPanel::OnMinusClk(wxCommandEvent& event)
{
	Communication* parent = (Communication*)this->GetParent();
	parent->m_rightPanel->countText->SetLabel(wxString::Format(wxT("%d"), --count));
}

RightPanel::RightPanel(wxWindow* parent)
	:wxPanel(parent, -1, wxPoint(250, 0), wxSize(200, 200), wxBORDER_SUNKEN)
{
	countText = new wxStaticText(this, wxID_ANY, wxT("0"));
	countText->Center();
}

Communication::Communication(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent,id,title)
{
	m_LeftPanel = new LeftPanel(this);
	m_rightPanel = new RightPanel(this);

	wxBoxSizer* boxsizer = new wxBoxSizer(wxHORIZONTAL);
	boxsizer->Add(m_LeftPanel, 1, wxEXPAND | wxALL, 5);
	boxsizer->Add(m_rightPanel, 1, wxEXPAND | wxALL, 5);

	m_LeftPanel->btnPlus->Bind(wxEVT_BUTTON, &LeftPanel::OnPlusClk, m_LeftPanel,ID_Plus);
	m_LeftPanel->btnMinus->Bind(wxEVT_BUTTON, &LeftPanel::OnMinusClk, m_LeftPanel, ID_Minus);
}

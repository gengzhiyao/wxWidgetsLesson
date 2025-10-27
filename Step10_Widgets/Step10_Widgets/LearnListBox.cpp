#include "LearnListBox.h"

LearnListBox::LearnListBox(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent, id, title)
{
	m_groundPanel = new Panel(this);
}

Panel::Panel(wxWindow* parent)
	:wxPanel(parent)
{
	wxBoxSizer* hbox = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer* vbox = new wxBoxSizer(wxVERTICAL);
	listbox = new wxListBox(this, wxID_ANY);

	wxPanel* buttonPanel = new wxPanel(this, wxID_ANY);

	wxButton* buttonNew = new wxButton(buttonPanel, ID_ITEMNEW, "New");
	wxButton* buttonDelete = new wxButton(buttonPanel, ID_ITEMDELETE, "Delete");
	wxButton* buttonClear = new wxButton(buttonPanel, ID_ITEMCLEAR, "Clear");
	wxButton* buttonRename = new wxButton(buttonPanel, ID_ITEMRENAME, "Rename");

	vbox->Add(buttonNew, 1, wxEXPAND | wxALL, 5);
	vbox->Add(buttonDelete, 1, wxEXPAND | wxALL, 5);
	vbox->Add(buttonClear, 1, wxEXPAND | wxALL, 5);
	vbox->Add(buttonRename, 1, wxEXPAND | wxALL, 5);

	buttonPanel->SetSizer(vbox);

	hbox->Add(listbox, 1, wxEXPAND | wxALL, 10);
	hbox->Add(buttonPanel, 1,wxEXPAND);

	SetSizer(hbox);

	Bind(wxEVT_BUTTON, &Panel::OnItemNew, this, ID_ITEMNEW);
	Bind(wxEVT_BUTTON, &Panel::OnItemDelete, this, ID_ITEMDELETE);
	Bind(wxEVT_BUTTON, &Panel::OnItemClear, this, ID_ITEMCLEAR);
	Bind(wxEVT_BUTTON, &Panel::OnItemRename, this, ID_ITEMRENAME);
}

void Panel::OnItemNew(wxCommandEvent& event)
{
	wxString str = wxGetTextFromUser("input item");
	if (str.Len())
	{
		listbox->Append(str);
	}
	
}
void Panel::OnItemDelete(wxCommandEvent& event) {
	listbox->Delete(
		[this]()->unsigned int
		{
			if (listbox->GetSelection() >=0)
				 return listbox->GetSelection();
		}());
}

void Panel::OnItemClear(wxCommandEvent& event) {}
void Panel::OnItemRename(wxCommandEvent& event) {}
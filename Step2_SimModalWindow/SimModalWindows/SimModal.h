#pragma once
#include <wx/wxprec.h>
#include <wx/evtloop.h>

class myApplication :public wxApp
{
public:
	virtual bool OnInit();
};

enum ID
{
	IDClose = 10000,
	IDOpen = 10001,

};

class ModalFrame:public wxFrame
{
public:
	ModalFrame();
	ModalFrame(wxWindow* parent, wxWindowID id, const wxString& title);
	void ShowModal();
private:
	void OnCloseClk(wxCommandEvent& event);
	wxModalEventLoop* modalLoop = nullptr;
	void OnWindowClose(wxCloseEvent& event);
};

class MainFrame :public wxFrame
{
public:
	MainFrame(wxWindow* parent, wxWindowID id, const wxString& title);
	void OnOpenClk(wxCommandEvent& event);
	ModalFrame* mymodal;
};

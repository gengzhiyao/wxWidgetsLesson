#include "Slider.h"

Slider::Slider(const wxString& title)
	:wxFrame(nullptr, wxID_ANY, title)
{
	panel = new Mypanel(this);
	Center();
}

Mypanel::Mypanel(wxFrame* parent)
	:wxPanel(parent, wxID_ANY)
{
	fill = 0;
	slider = new wxSlider(this, ID_SLIDER, 0, 0, 140, wxPoint(50, 30), wxSize(-1, 140), wxSL_VERTICAL);

	slider->Bind(wxEVT_SLIDER, &Mypanel::OnScroll, this);
	this->Bind(wxEVT_PAINT, &Mypanel::OnPaint, this);
	///wxEVT_PAINT事件产生的时间：
	/**
	* 1. 窗口首次创建时
	* 2. 窗口被缩小或遮挡后重新恢复或窗口大小改变
	* 3. 手动调用refresh和update方法时
	*/
}

void Mypanel::OnScroll(wxCommandEvent& event)
{
	fill = slider->GetValue();
	Refresh();//触发wxEVT_PAINT事件
}

void Mypanel::OnPaint(wxPaintEvent& event)
{
	wxPaintDC dc(this);

	wxPen pen(wxColour(212, 212, 212));
	dc.SetPen(pen);
	dc.DrawRectangle(wxRect(140, 30, 80, 140));
	
	wxBrush brush1(wxColour(197, 108, 0));
	dc.SetBrush(brush1);
	dc.DrawRectangle(wxRect(140, 30, 80, fill));
}
#include "GDIApp.h"

bool GDIApp::OnInit()
{
	Line* line = new Line(nullptr, wxID_ANY, "绘制一条线");
	line->Show();
	Pen* pen = new Pen(nullptr, wxID_ANY, "绘制矩形");
	pen->Show();
	MultiShape* shape = new MultiShape(nullptr, wxID_ANY, "绘制多边形");
	shape->Show();
	return true;
}

IMPLEMENT_APP(GDIApp);

Line::Line(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent, id, title)
{
	Bind(wxEVT_PAINT, &Line::OnPaint, this);
}

/// @brief 要开始绘制图形，就需要先创建一个DC对象
/// @param event 
void Line::OnPaint(wxPaintEvent& event)
{
	wxPaintDC dc(this);
	wxCoord x1 = 50, y1 = 60, x2 = 190, y2 = 60;
	dc.DrawLine(x1, y1, x2, y2);//这里绘制一条线
	dc.DrawText(wxT("这里是被绘制的文字"), wxPoint(80, 80));
	OutputDebugString(_T("change window size\n"));
	dc.DrawPoint(wxPoint(10, 10));//这里绘制一个点
}

Pen::Pen(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent, id, title)
{
	Bind(wxEVT_PAINT, &Pen::OnPaint, this);
}

void Pen::OnPaint(wxPaintEvent& event)
{
	wxPaintDC dc(this);
	wxColour colour1, colour2;
	colour1.Set(wxT("#abeeee"));
	colour2.Set(wxT("#000000"));

	//brush是用来填充的，pen是用来绘制边框的
	wxBrush brush(wxColour(197, 108, 0), wxBRUSHSTYLE_TRANSPARENT);
	dc.SetBrush(brush);
	dc.DrawRectangle(wxRect(10, 10, 100, 100));

	wxBrush brush1(wxColour(197, 108, 0), wxBRUSHSTYLE_SOLID);
	dc.SetPen(wxPen(wxColour(197, 108, 0), 1, wxPENSTYLE_SOLID));
	dc.DrawRectangle(120, 10, 100, 100);
	dc.DrawRectangle(150, 50, 100, 100);
	wxRegion region1(120, 10, 100, 100);
	wxRegion region2(150, 50, 100, 100);

	region1.Intersect(region2);//取交集
	wxRect intersect = region1.GetBox();//得到交集，作为矩形
	dc.SetDeviceClippingRegion(region1);//裁剪绘图区域，所有后续的绘图操作（如画线、填充、文本渲染）只会影响 region1定义的区域，超出部分被**隐藏**
	dc.SetBrush(brush1);
	dc.DrawRectangle(intersect);
	dc.DestroyClippingRegion();

	/**
	* ************以下是解释为什么需要SetDeviceClippingRegion裁剪绘图区域*************
	wxRegion region3(120, 10, 100, 100);       // 矩形区域
	wxRegion region4 = CreateCircleRegion();   // 圆形区域
	region3.Intersect(region4);                // 交集可能是非矩形
	wxRect intersect1 = region3.GetBox();       // 外接矩形（不精确！）
	// 直接绘制会覆盖非交集部分
	dc.DrawRectangle(intersect); //圆形区域外多出直角部分
	// 裁剪后绘制则精确匹配形状
	dc.SetDeviceClippingRegion(region1);
	dc.DrawRectangle(intersect); // 仅填充圆形和矩形的重叠部分
	*/
	
}

MultiShape::MultiShape(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent, id, title)
{
	Bind(wxEVT_PAINT, &MultiShape::OnPaint, this);
}

void MultiShape::OnPaint(wxPaintEvent& event)
{
	wxPaintDC dc(this);

	wxPoint lines[] = { wxPoint(20, 260), wxPoint(100, 260),
		  wxPoint(20, 210), wxPoint(100, 210) };
	wxPoint polygon[] = { wxPoint(130, 140), wxPoint(180, 170),
			wxPoint(180, 140), wxPoint(220, 110), wxPoint(140, 100) };
	wxPoint splines[] = { wxPoint(240, 170), wxPoint(280, 170),
			wxPoint(285, 110), wxPoint(325, 110) };

	dc.DrawEllipse(wxRect(50, 50, 80, 40));
	dc.DrawArc(240, 40, 340, 40, 290, 20);
	dc.DrawPolygon(4, polygon);//多边形
	dc.DrawSpline(4, splines);//样条曲线
	dc.DrawLines(4, lines);
}
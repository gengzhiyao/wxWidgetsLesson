#include "LearnScrollWindow.h"
#include <wx/scrolwin.h>

LearnScrollWindow::LearnScrollWindow(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent, id, title)
{
	wxImage::AddHandler(new wxPNGHandler);
	wxScrolledWindow* scrwin = new wxScrolledWindow(this);

	//wxBitmap只是一个图像数据的容器，本身不显示任何内容
	//wxStaticBitmap是一个可视化控件，用于显示图像
	wxBitmap bmp("electriccar.png", wxBITMAP_TYPE_PNG);
	///涉及到构造函数的隐式转换
	/**
	* wxStaticBitmap(wxWindow *parent,wxWindowID id,const wxBitmapBundle& label);
	* 第三参数的构造函数wxBitmapBundle(const wxBitmap& bitmap);
	* 传入的bmp是wxBitmap类型
	* 转换过程：
	* 1. 编译器根据传入的bmp对象创建临时对象：
	* wxBitmapBundle temp(bmp);
	* 2. 将此临时对象传入第三参数：
	* wxStaticBitmap* sb = new wxStaticBitmap(parent, id, temp);
	*/
	wxStaticBitmap* sb = new wxStaticBitmap(scrwin, wxID_ANY, bmp);

	int width = bmp.GetWidth();
	int height = bmp.GetHeight();

	scrwin->SetScrollbars(10, 10, width / 10, height / 10);
	scrwin->Scroll(50, 20);
}

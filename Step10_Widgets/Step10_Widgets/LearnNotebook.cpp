#include "LearnNotebook.h"
#include <wx/notebook.h>

/// @brief wxGrid才是负责显示表格的组件，wxNotebook是纯分页容器，管理页面切换和页面顺序
/// @param parent 
ExcelGrid::ExcelGrid(wxNotebook* parent)
	:wxGrid(parent,wxID_ANY)
{
	CreateGrid(30, 30);
	SetRowLabelSize(50);
	SetColLabelSize(25);
	SetRowLabelAlignment(wxALIGN_RIGHT, wxALIGN_CENTER);//设置每行的标签在竖直方向居中，在水平方向靠右对齐
	SetLabelFont(wxFont(10, wxFONTFAMILY_MODERN, wxFONTSTYLE_SLANT, wxFONTWEIGHT_MEDIUM));

	for (int i = 0; i < 30; i++)
	{
		this->SetRowSize(i, 25);
	}
}

LearnNotebook::LearnNotebook(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent,id,title)
{
	//wxPanel* panel = new wxPanel(this);
	wxNotebook* nb = new wxNotebook(this, wxID_ANY,wxDefaultPosition,wxDefaultSize,wxNB_BOTTOM);

	wxMenuBar* menubar = new wxMenuBar();
	wxMenu* file = new wxMenu();
	file->Append(wxID_EXIT, "&Exit");
	menubar->Append(file, "&File");
	SetMenuBar(menubar);

	//创建了三个excel表格
	ExcelGrid* mygrid1 = new ExcelGrid(nb);
	ExcelGrid* mygrid2 = new ExcelGrid(nb);
	ExcelGrid* mygrid3 = new ExcelGrid(nb);

	//添加表格 还有insert delete功能等
	nb->AddPage(mygrid1, "Sheet1");
	nb->AddPage(mygrid2, "Sheet2");
	nb->AddPage(mygrid3, "Sheet3");


}
#include "DragFrame.h"
#include <wx/splitter.h>
#include <wx/dnd.h>

bool UseDrahApp::OnInit()
{
	DragFrame* df = new DragFrame(nullptr, wxID_ANY, "文本拖放功能演示");
	df->Show();
	return true;
}

IMPLEMENT_APP(UseDrahApp);

DragFrame::DragFrame(wxWindow* parent, wxWindowID id, const wxString& title)
	:wxFrame(parent, id, title)
{
	auto* spl1 = new wxSplitterWindow(this);
	auto* spl2 = new wxSplitterWindow(spl1);

	genericDirCtl = new wxGenericDirCtrl(spl1, wxID_ANY, "D:\\Tools\\resource_hacker", wxDefaultPosition, wxDefaultSize, wxDIRCTRL_DIR_ONLY);
	listctl1 = new wxListCtrl(spl2);
	listctl2 = new wxListCtrl(spl2);

	MyTextDropTarget* mtd = new MyTextDropTarget(listctl2);//创建拖放目标对象
	listctl2->SetDropTarget(mtd);//将该对象绑定到listctl2

	wxTreeCtrl* tree = genericDirCtl->GetTreeCtrl();

	spl2->SplitHorizontally(listctl1, listctl2, this->GetSize().y / 2);
	spl1->SplitVertically(genericDirCtl, spl2, this->GetSize().x / 2);

	listctl1->Bind(wxEVT_LIST_BEGIN_DRAG, &DragFrame::OnDragInit, this);
	tree->Bind(wxEVT_TREE_SEL_CHANGED, &DragFrame::OnSelect, this);
}

MyTextDropTarget::MyTextDropTarget(wxListCtrl* owner)
{
	m_owner = owner;
}

/// @brief 目录树中被选择的目录会自动在listctl1中展开
/// @param event 
void DragFrame::OnSelect(wxCommandEvent& event)
{
	wxString filename;
	wxString path = genericDirCtl->GetPath();
	//遍历该目录下的所有文件，将其填充到listctl1中
	wxDir dir(path);
	bool cont = dir.GetFirst(&filename, wxEmptyString, wxDIR_FILES);

	int i = 0;

	listctl1->ClearAll();
	listctl2->ClearAll();

	while (cont)
	{
		listctl1->InsertItem(i, filename);
		cont = dir.GetNext(&filename);
		i++;
	}
}

/// @brief 拖动初始化，用户拖动时产生wxEVT_LIST_BEGIN_DRAG事件
/// @param event 
void DragFrame::OnDragInit(wxListEvent& event)
{
	wxString text = listctl1->GetItemText(event.GetIndex());
	wxTextDataObject tdo(text);//文本数据对象
	wxDropSource ds(tdo, listctl1);//拖放源对象
	ds.DoDragDrop(wxDrag_CopyOnly);
}

/// @brief 当用户在支持拖放的控件上释放鼠标时，系统会自动调用该函数，这里需要我们自己实现松开之后的逻辑
/// @param x 
/// @param y 
/// @param data 
/// @return 
bool MyTextDropTarget::OnDropText(wxCoord x, wxCoord y, const wxString& data)
{
	m_owner->InsertItem(0, data);
	return true;
}


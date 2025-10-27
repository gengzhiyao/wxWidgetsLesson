#include <wx/string.h>
#include <wx/wx.h>
#include "myconsole.h"
#include <wx/cmdline.h>

int main(int argc, char** argv)
{
    // 手动初始化 wxWidgets
    wxInitializer init;
    if (!init.IsOk())
    {
        fprintf(stderr, "Failed to initialize wxWidgets\n");
        return 1;
    }
    wxString str;
    int myvalue = 1;
    wxPuts("Hello from console!");
    str.sprintf(wxT("*%d*"), myvalue);
    //str.Printf
    wxPuts(str);

    wxDateTime now = wxDateTime::Now();
    wxPuts(now.Format(wxT("%X")));
    system("pause");
    return 0;
}


//class MyConsoleApp : public wxAppConsole
//{
//public:
//    virtual int OnRun() override
//    {
//        wxPuts("Hello from wxWidgets console!");
//
//        
//    }
//};
//
//wxIMPLEMENT_APP_CONSOLE(MyConsoleApp);    ///控制台初始化宏



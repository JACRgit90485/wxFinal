/***************************************************************
 * Name:      wxFinalApp.cpp
 * Purpose:   Code for Application Class
 * Author:    Julio Cardero (jcard209@fiu.edu)
 * Created:   2026-04-06
 * Copyright: Julio Cardero ()
 * License:
 **************************************************************/

#include "wx_pch.h"
#include "wxFinalApp.h"

#include <wx/frame.h>
#include <wx/bitmap.h>

#include <wx/dcclient.h>
#include <wx/dcmemory.h>

#include <wx/image.h>

//(*AppHeaders
#include "wxFinalMain.h"
#include <wx/image.h>
//*)

IMPLEMENT_APP(wxFinalApp);

bool wxFinalApp::OnInit()
{
    //(*AppInitialize
    bool wxsOK = true;
    wxInitAllImageHandlers();
    if ( wxsOK )
    {
        wxFinalFrame* Frame = new wxFinalFrame(0);
        Frame->Show();
        SetTopWindow(Frame);
    }
    //*)

    return wxsOK;

}

class FinalApp : public wxApp { //new class for saving logic, inherits from wxApp class
    public:
    virtual bool OnInit() { //bool because it returns either true or false if the app starts or not

        wxInitAllImageHandlers(); // allows the use of handlers for images like PNG or JPEG

        wxFinalFrame* frame = new wxFinalFrame(NULL); //pointer to the main window class
        frame->Show(true); // tells operating system to draw the window in monitor
        return true; //true since everything is set correctly and works
    }
};

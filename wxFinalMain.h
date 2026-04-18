/***************************************************************
 * Name:      wxFinalMain.h
 * Purpose:   Defines Application Frame
 * Author:    Julio Cardero (jcard209@fiu.edu)
 * Created:   2026-04-06
 * Copyright: Julio Cardero ()
 * License:
 **************************************************************/

#ifndef WXFINALMAIN_H
#define WXFINALMAIN_H

#include <wx/frame.h>
#include <wx/bitmap.h>

#include <wx/dcclient.h>
#include <wx/dcmemory.h>

#include <wx/image.h>

//(*Headers(wxFinalFrame)
#include <wx/button.h>
#include <wx/choice.h>
#include <wx/frame.h>
#include <wx/menu.h>
#include <wx/panel.h>
#include <wx/sizer.h>
#include <wx/slider.h>
#include <wx/statusbr.h>
//*)

class wxFinalFrame: public wxFrame
{
    public:

        wxFinalFrame(wxWindow* parent,wxWindowID id = -1);
        virtual ~wxFinalFrame();

        wxColour BrushColor; //has the brush colors based on the wxColor
        wxBrush BGColor; //has the background colors based on wxBrush

    private:

        //(*Handlers(wxFinalFrame)
        void OnQuit(wxCommandEvent& event);
        void OnAbout(wxCommandEvent& event);
        void OnCanvasPaint(wxPaintEvent& event);
        void OnReset(wxCommandEvent& event);
        void OnSave(wxCommandEvent& event);
        void OnSlider1CmdScroll(wxScrollEvent& event);
        void OnBrushSize(wxScrollEvent& event);
        void OnBrushSliderCmdScroll(wxScrollEvent& event);
        void OnBrushSliderSize(wxCommandEvent& event);
        void OnBrushEraserSelect(wxCommandEvent& event);
        void OnBackGroundColorSelect(wxCommandEvent& event);
        //*)

        //(*Identifiers(wxFinalFrame)
        static const wxWindowID ID_BUTTON1;
        static const wxWindowID ID_BUTTON2;
        static const wxWindowID ID_CHOICE2;
        static const wxWindowID ID_SLIDER1;
        static const wxWindowID ID_CHOICE1;
        static const wxWindowID ID_PANEL1;
        static const wxWindowID idMenuQuit;
        static const wxWindowID idMenuAbout;
        static const wxWindowID ID_STATUSBAR1;
        //*)

        //(*Declarations(wxFinalFrame)
        wxButton* Reset;
        wxButton* Save;
        wxChoice* BackGroundColor;
        wxChoice* BrushEraserSelect;
        wxPanel* Canvas;
        wxSlider* BrushSlider;
        wxStatusBar* StatusBar1;
        //*)


    wxBitmap Buffer;  // canvas memory (connects the memory to be held in the canvas)
    wxPoint LastPosition;  // mouse tracking
    bool Drawing;   // checks if mouse button is being held
    int BrushSize; // brush slider size value

    // declarations for event functions to be defined in source without type
    void OnPaint(wxPaintEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnMouseEvent(wxMouseEvent& event);

        DECLARE_EVENT_TABLE()
};

#endif // WXFINALMAIN_H

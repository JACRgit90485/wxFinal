/***************************************************************
 * Name:      wxFinalMain.cpp
 * Purpose:   Code for Application Frame
 * Author:    Julio Cardero (jcard209@fiu.edu)
 * Created:   2026-04-06
 * Copyright: Julio Cardero ()
 * License:
 **************************************************************/

 // header file and library paths
#include "wx_pch.h"
#include "wxFinalMain.h"
#include <wx/msgdlg.h>

#include <wx/frame.h> // file for application window
#include <wx/bitmap.h> // file for the bitmap (array of pixels that can be modified)

#include <wx/dcclient.h> // 'Device Context' (holds brushes to paint directly into screen)
#include <wx/dcmemory.h> // file for saving what is drawn onto the screen into memory

#include <wx/image.h> // file for manipulating image data and saving image data

//(*InternalHeaders(wxFinalFrame)
#include <wx/intl.h>
#include <wx/string.h>
//*)

//helper functions
enum wxbuildinfoformat {
    short_f, long_f };

wxString wxbuildinfo(wxbuildinfoformat format)
{
    wxString wxbuild(wxVERSION_STRING);

    if (format == long_f )
    {
#if defined(__WXMSW__)
        wxbuild << _T("-Windows");
#elif defined(__UNIX__)
        wxbuild << _T("-Linux");
#endif

#if wxUSE_UNICODE
        wxbuild << _T("-Unicode build");
#else
        wxbuild << _T("-ANSI build");
#endif // wxUSE_UNICODE
    }

    return wxbuild;
}

//(*IdInit(wxFinalFrame)
const wxWindowID wxFinalFrame::ID_BUTTON1 = wxNewId();
const wxWindowID wxFinalFrame::ID_BUTTON2 = wxNewId();
const wxWindowID wxFinalFrame::ID_CHOICE2 = wxNewId();
const wxWindowID wxFinalFrame::ID_SLIDER1 = wxNewId();
const wxWindowID wxFinalFrame::ID_CHOICE1 = wxNewId();
const wxWindowID wxFinalFrame::ID_PANEL1 = wxNewId();
const wxWindowID wxFinalFrame::idMenuQuit = wxNewId();
const wxWindowID wxFinalFrame::idMenuAbout = wxNewId();
const wxWindowID wxFinalFrame::ID_STATUSBAR1 = wxNewId();
//*)

BEGIN_EVENT_TABLE(wxFinalFrame,wxFrame)
    //(*EventTable(wxFinalFrame)
    //*)
END_EVENT_TABLE()

wxFinalFrame::wxFinalFrame(wxWindow* parent,wxWindowID id)
{
    //(*Initialize(wxFinalFrame)
    wxBoxSizer* BoxSizer1;
    wxBoxSizer* BoxSizer2;
    wxMenu* Menu1;
    wxMenu* Menu2;
    wxMenuBar* MenuBar1;
    wxMenuItem* MenuItem1;
    wxMenuItem* MenuItem2;

    Create(parent, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxDEFAULT_FRAME_STYLE, _T("wxID_ANY"));
    SetClientSize(wxSize(30,205));
    BoxSizer1 = new wxBoxSizer(wxVERTICAL);
    BoxSizer2 = new wxBoxSizer(wxHORIZONTAL);
    Reset = new wxButton(this, ID_BUTTON1, _("Erase All"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON1"));
    BoxSizer2->Add(Reset, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    Save = new wxButton(this, ID_BUTTON2, _("Save"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON2"));
    BoxSizer2->Add(Save, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    BackGroundColor = new wxChoice(this, ID_CHOICE2, wxDefaultPosition, wxDefaultSize, 0, 0, 0, wxDefaultValidator, _T("ID_CHOICE2"));
    BackGroundColor->SetSelection( BackGroundColor->Append(_("Default Board")) );
    BackGroundColor->Append(_("Black Board"));
    BackGroundColor->Append(_("Red Board"));
    BackGroundColor->Append(_("Green Board"));
    BackGroundColor->Append(_("Blue Board"));
    BoxSizer2->Add(BackGroundColor, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    BrushSlider = new wxSlider(this, ID_SLIDER1, 5, 1, 20, wxDefaultPosition, wxSize(150,74), 0, wxDefaultValidator, _T("ID_SLIDER1"));
    BrushSlider->SetMaxSize(wxSize(-1,-1));
    BoxSizer2->Add(BrushSlider, 1, wxALL|wxEXPAND, 5);
    BrushEraserSelect = new wxChoice(this, ID_CHOICE1, wxDefaultPosition, wxDefaultSize, 0, 0, 0, wxDefaultValidator, _T("ID_CHOICE1"));
    BrushEraserSelect->SetSelection( BrushEraserSelect->Append(_("Black Brush")) );
    BrushEraserSelect->Append(_("Red Brush"));
    BrushEraserSelect->Append(_("Green Brush"));
    BrushEraserSelect->Append(_("Blue Brush"));
    BrushEraserSelect->Append(_("White Brush"));
    BoxSizer2->Add(BrushEraserSelect, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    BoxSizer1->Add(BoxSizer2, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    Canvas = new wxPanel(this, ID_PANEL1, wxDefaultPosition, wxSize(339,206), wxTAB_TRAVERSAL, _T("ID_PANEL1"));
    BoxSizer1->Add(Canvas, 3, wxALL|wxEXPAND, 5);
    SetSizer(BoxSizer1);
    MenuBar1 = new wxMenuBar();
    Menu1 = new wxMenu();
    MenuItem1 = new wxMenuItem(Menu1, idMenuQuit, _("Quit\tAlt-F4"), _("Quit the application"), wxITEM_NORMAL);
    Menu1->Append(MenuItem1);
    MenuBar1->Append(Menu1, _("&File"));
    Menu2 = new wxMenu();
    MenuItem2 = new wxMenuItem(Menu2, idMenuAbout, _("About\tF1"), _("Show info about this application"), wxITEM_NORMAL);
    Menu2->Append(MenuItem2);
    MenuBar1->Append(Menu2, _("Help"));
    SetMenuBar(MenuBar1);
    StatusBar1 = new wxStatusBar(this, ID_STATUSBAR1, 0, _T("ID_STATUSBAR1"));
    int __wxStatusBarWidths_1[1] = { -1 };
    int __wxStatusBarStyles_1[1] = { wxSB_NORMAL };
    StatusBar1->SetFieldsCount(1,__wxStatusBarWidths_1);
    StatusBar1->SetStatusStyles(1,__wxStatusBarStyles_1);
    SetStatusBar(StatusBar1);
    Layout();

    Connect(ID_BUTTON1, wxEVT_COMMAND_BUTTON_CLICKED, (wxObjectEventFunction)&wxFinalFrame::OnReset);
    Connect(ID_BUTTON2, wxEVT_COMMAND_BUTTON_CLICKED, (wxObjectEventFunction)&wxFinalFrame::OnSave);
    Connect(ID_CHOICE2, wxEVT_COMMAND_CHOICE_SELECTED, (wxObjectEventFunction)&wxFinalFrame::OnBackGroundColorSelect);
    Connect(ID_SLIDER1, wxEVT_SCROLL_TOP|wxEVT_SCROLL_BOTTOM|wxEVT_SCROLL_LINEUP|wxEVT_SCROLL_LINEDOWN|wxEVT_SCROLL_PAGEUP|wxEVT_SCROLL_PAGEDOWN|wxEVT_SCROLL_THUMBTRACK|wxEVT_SCROLL_THUMBRELEASE|wxEVT_SCROLL_CHANGED, (wxObjectEventFunction)&wxFinalFrame::OnSlider1CmdScroll);
    Connect(ID_SLIDER1, wxEVT_SLIDER, (wxObjectEventFunction)&wxFinalFrame::OnBrushSliderSize);
    Connect(ID_CHOICE1, wxEVT_COMMAND_CHOICE_SELECTED, (wxObjectEventFunction)&wxFinalFrame::OnBrushEraserSelect);
    Canvas->Connect(wxEVT_PAINT, (wxObjectEventFunction)&wxFinalFrame::OnCanvasPaint, NULL, this);
    Connect(idMenuQuit, wxEVT_COMMAND_MENU_SELECTED, (wxObjectEventFunction)&wxFinalFrame::OnQuit);
    Connect(idMenuAbout, wxEVT_COMMAND_MENU_SELECTED, (wxObjectEventFunction)&wxFinalFrame::OnAbout);
    //*)

    this->SetTitle("wxFinal Drawing Board"); //sets title on top of window
    this->SetSize(1000, 500); //starts the program to be 500 by 500

    BrushSize = BrushSlider->GetValue();
    //ties brush size to the brush slider and gets the int value, default line thickness is 5 as set by wxSlider

    BrushColor = *wxBLACK; // default tool is black 'brush'
    Drawing = false;

    BGColor = *wxWHITE_BRUSH;//default color for board background is white

    //Yes I am aware that background uses the color for brush and the brush uses the general color

    Canvas->Bind(wxEVT_PAINT, &wxFinalFrame::OnPaint, this); //binding mouse events to the drawing canvas
    //this allows for the custom mouse actions to be performed while on the drawing canvas itself

    Canvas->Bind(wxEVT_SIZE, &wxFinalFrame::OnSize, this);
    //binds canvas to change according to size of window

    Canvas->Bind(wxEVT_LEFT_DOWN, &wxFinalFrame::OnMouseEvent, this);
    //binding hold down left mouse button

    Canvas->Bind(wxEVT_LEFT_UP, &wxFinalFrame::OnMouseEvent, this);
    //binding release of left mouse button

    Canvas->Bind(wxEVT_MOTION, &wxFinalFrame::OnMouseEvent, this);
    //binding movement of mouse
    // using the keyword 'this' to make sure the functions are being ran on the proper memory address
}


wxFinalFrame::~wxFinalFrame()
{
    //(*Destroy(wxFinalFrame)
    //*)
}

void wxFinalFrame::OnQuit(wxCommandEvent& event) //closes program
{
    Close();
}

void wxFinalFrame::OnAbout(wxCommandEvent& event)
{
    wxString msg = wxbuildinfo(long_f);
    wxMessageBox(msg, _("wxFinal: simple drawing board for EEL 3370.")); //displays what the program is
    SetStatusText("Hello its " + wxDateTime::Now().Format("%c using " + wxbuildinfo(short_f)),0);
    //display date and time in status bar
}

void wxFinalFrame::OnCanvasPaint(wxPaintEvent& event)
{
}

void wxFinalFrame::OnReset(wxCommandEvent& event) //reset painting canvas
{
    if (!Buffer.IsOk()) return;//SAFETY CHECK
        // paints the entire memory canvas the background color when reset
        wxMemoryDC memDC(Buffer);
        memDC.SetBackground(BGColor); // background color with brush (for making canvas BGColor)
        memDC.Clear();

        // forces the screen to show the new blank canvas
        Canvas->Refresh(false);
}

void wxFinalFrame::OnSave(wxCommandEvent& event) //to save the file
{

    wxFileDialog saveFileDialog(this,"Save the drawing.","File Save", // default directory for saving
        "wxDrawingTest.png", // Default file name
        "PNG files (*.png)|*.png", // only saves as PNG
        wxFD_SAVE | wxFD_OVERWRITE_PROMPT);

    if (saveFileDialog.ShowModal() == wxID_CANCEL) { //opens a window while saving
        return;
    }

    bool success = Buffer.ConvertToImage().SaveFile(saveFileDialog.GetPath(), wxBITMAP_TYPE_PNG);
    //bool because it is either successful or not

    if (success) { //success or error saving message
        wxMessageBox("Image has been saved.", "Success", wxICON_INFORMATION); //show success message box with icon
    } else {
        wxMessageBox("Failed to save image.", "Error", wxICON_ERROR); //show error message box with icon
    }
}

void wxFinalFrame::OnMouseEvent(wxMouseEvent& event) //mouse button logic
{
    // event with dot (.) operator is used to pass the event as reference for mouse button
    if (event.LeftDown()) {
        // mouse button is being held down, starts drawing process
        Drawing = true;
        LastPosition = event.GetPosition();
        Canvas->CaptureMouse(); //locks mouse to the window even if the user drags it outside the window
    }
    else if (event.LeftUp()) {
        // mouse button is released, no more drawing
        if (Drawing) {
            Drawing = false;
            if (Canvas->HasCapture()) Canvas->ReleaseMouse(); //allows mouse to go out of window
            //BIG ISSUE IF NOT INCLUDED
        }
    }
    else if (event.Dragging() && event.LeftIsDown()) { //&& AND operator, useful to make sure everything is happening
        // mouse moving while holding button
        if (Drawing && Buffer.IsOk()) { //NEW SAFETY CHECK
            wxPoint CurrentPosition = event.GetPosition(); //using wxPoint for x and y coordinate tracking of mouse in canvas

            // draw into memory (buffer)
            wxMemoryDC memDC(Buffer);
            memDC.SetPen(wxPen(BrushColor, BrushSize)); // pen set by slider and selection adjusted by user
            //(default is 5 thick and WXBLACK, but that is already set in wxFinalFrame)
            memDC.DrawLine(LastPosition, CurrentPosition); //draws the line based on position of mouse movement

            // update the position tracker
           LastPosition = CurrentPosition;

            // screen updates
            // false indicates to not erase background (refreshing)
            Canvas->Refresh(false);
        }
    }
}

void wxFinalFrame::OnPaint(wxPaintEvent& event) //automatically allows user to display what is being drawn
{
    // draws into screen
    wxPaintDC screenDC(Canvas);
    if (!Buffer.IsOk()) {return;} //SAFETY CHECK TO NOT CRASH
        screenDC.DrawBitmap(Buffer, 0, 0, false); //displays in computer's screen what is actually being drawn

}

void wxFinalFrame::OnSize(wxSizeEvent& event) //bitmap resizing logic (very important!!!)
{
    wxSize newSize = event.GetSize(); //gets the new size of the canvas for wxSize
    if (newSize.x == 0 || newSize.y == 0) return; // prevents crashing on minimize

    // create a new blank bitmap matching window size
    wxBitmap newBuffer(newSize.x, newSize.y);

    // makes entire canvas the background color and saves it into memory
    wxMemoryDC memDC(newBuffer);
    memDC.SetBackground(BGColor);
    memDC.Clear();

    //NEW LINE BECAUSE PROGRAM STARTED CRASHING
  if (Buffer.IsOk()) {
        wxMemoryDC oldDC(Buffer);
        // if canvas size is changed, this transfers what was already drawn into it through memory
        memDC.Blit(0, 0, Buffer.GetWidth(), Buffer.GetHeight(), &oldDC, 0, 0);
    }

// P.S. the canvas will erase parts that are shrunk to be replaced with the background color again
    // save the new canvas size into memory
    Buffer = newBuffer;
    Refresh(false);
    event.Skip();
}


void wxFinalFrame::OnSlider1CmdScroll(wxScrollEvent& event)// ignore
{
}

void wxFinalFrame::OnBrushSize(wxScrollEvent& event)// ignore
{
}

void wxFinalFrame::OnBrushSliderCmdScroll(wxScrollEvent& event) // ignore
{
}

void wxFinalFrame::OnBrushSliderSize(wxCommandEvent& event)
// adjust brush slider size (connects brush slider to brush size)
{
    BrushSize = BrushSlider->GetValue();
}

void wxFinalFrame::OnBrushEraserSelect(wxCommandEvent& event) //color selector functions
{
    if (!Buffer.IsOk()) return;//SAFETY CHECK
    int selection = BrushEraserSelect->GetSelection();
// if statements for selection using wxColor pointers
    if (selection == 0) {
        BrushColor = *wxBLACK; // 0 is black brush
    }
     if (selection == 1) {
        BrushColor = *wxRED; // 1 is red brush
    }
     if (selection == 2) {
        BrushColor = *wxGREEN; // 2 is green brush
    }
     if (selection == 3) {
        BrushColor = *wxBLUE; // 3 is blue brush
    }
     if (selection == 4) {
        BrushColor = *wxWHITE; // 4 is white brush
    }
}

void wxFinalFrame::OnBackGroundColorSelect(wxCommandEvent& event) //change canvas color
{
    if (!Buffer.IsOk()) return;//SAFETY CHECK
    int selection2 = BackGroundColor->GetSelection(); //this selector is similar to the brush color selector

   BGColor = *wxWHITE_BRUSH;

    if (selection2 == 0) {
     BGColor = *wxWHITE_BRUSH; //0 is white background
    }
    if (selection2 == 1) {
     BGColor = *wxBLACK_BRUSH; //1 is black background
    }
    if (selection2 == 2) {
     BGColor = *wxRED_BRUSH; //2 is red background
    }
    if (selection2 == 3) {
     BGColor = *wxGREEN_BRUSH; //3 is green background
    }
    if (selection2 == 4) {
     BGColor = *wxBLUE_BRUSH; //4 is blue background
    }

    //this background color selector erases the canvas completely
    // so I added a warning message

    int answer = wxMessageBox( // brings up warning message with yes or no
        "Changing the background color will reset the canvas. Proceed?",
        "Warning Message",
        wxYES_NO | wxICON_WARNING // Yes/No buttons and a warning icon
    );
    if (answer == wxNO) {
        return;
    }
    if (answer == wxYES) {
        wxMemoryDC memDC(Buffer);
    memDC.SetBackground(BGColor);
    memDC.Clear();
    Canvas->Refresh(false); //same function as reset, but now with color change
    }
}

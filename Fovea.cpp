// For compilers that support precompilation, includes "wx/wx.h".
#include "Fovea.h"
#include "MainFrame.h"

#include <wx/wxprec.h>
#include <wx/splash.h>
#include <wx/bitmap.h>

// Assorted Macros
wxIMPLEMENT_APP(Fovea);

bool Fovea::OnInit()
{
  wxBitmap bitmap;
  wxImage::AddHandler(new wxPNGHandler); // Loads the (type 15) PNG image handler for bitmap.LoadFile
  if (bitmap.LoadFile("robot.png", wxBITMAP_TYPE_PNG))
  {
    //wxSplashScreen* splash = new wxSplashScreen(bitmap, wxSPLASH_CENTRE_ON_SCREEN | wxSPLASH_TIMEOUT, 10, NULL, -1, wxDefaultPosition, wxDefaultSize, wxBORDER_SIMPLE | wxSTAY_ON_TOP);
  }
  wxYield();
  MainFrame* frame = new MainFrame("Fovea 2", wxPoint(50, 50), wxSize(450, 340));
  frame->Show(true);
  return true;
}





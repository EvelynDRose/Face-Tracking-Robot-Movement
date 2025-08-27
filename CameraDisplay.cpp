#include <wx/msgdlg.h>
#include <wx/chartype.h> // Has wxT() macro to convert everything to the right text format for wxWidgets
#include "CameraDisplay.h"
#include "ImageUtilities.h"
#include <windows.h>

#define RADIUS 15 // Distance from camera in inches. Note that the face detection model works best with medium sized faces.
  
CameraDisplay::CameraDisplay(wxFrame* parent, CameraController* cc) : wxPanel(parent), m_CameraController(cc)
{

}
void CameraDisplay::DisplayStart(wxStatusBar* statusBar, double* angleX, NetworkConnector* networkConnector)
{
  if (m_CameraController != nullptr)
  {
    
    //Creating panel
    SetSize(GetSize().x, GetSize().y);
    wxClientDC canvas(this); // draws on canvas
    canvas.DrawBitmap(wxBitmap(GetParent()->GetSize().x, GetParent()->GetSize().y - statusBar->GetSize().y - 10), 0, 0, 0);
    Center(); // Centers panel in window

    m_DisplayMode = Mode::On;
    int lastFrame = -1;
    int lastX = 0;
    int lastMove = NULL;

    // Set panel to the right size by getting a frame and setting panel to those dimensions.
    if (m_CurrentFrame == 0)  m_Image = ImageUtilities::wxImageFromCVMat(m_Frame0);
    else m_Image = ImageUtilities::wxImageFromCVMat(m_Frame1);

    ShowWithEffect(wxSHOW_EFFECT_EXPAND);

    while (m_DisplayMode == Mode::On)
    {
      if (lastFrame != m_CurrentFrame && networkConnector->isConnected()) // Only set frame and repaint if there isa new frame to process.
      {
        lastFrame = m_CurrentFrame;
        if (m_CurrentFrame == 0)  m_Image = ImageUtilities::wxImageFromCVMat(m_Frame0);
        else m_Image = ImageUtilities::wxImageFromCVMat(m_Frame1);

        // Finding the center of canvas for drawing image
        wxPoint point((GetSize().x/2) - (m_Image.GetWidth()/2), (GetSize().y/2) - (m_Image.GetHeight() / 2));
        if (lastMove == NULL)
          lastMove = point.x;

        ///// BLUR ///// 
        //if (lastX != (int)*angleX)
        //{
        //  // Blur larger image first if it moved
        //  wxImage bitmapToImage = canvas.GetAsBitmap().ConvertToImage(); // Converting to image because opencv is easier to use
        //  cv::Mat imgMat(bitmapToImage.GetHeight(), bitmapToImage.GetWidth(), CV_8UC3, bitmapToImage.GetData()), bgr;
        //  cv::GaussianBlur(imgMat, bgr, cv::Size(5,5), 0); // Changing increasing size will make the blur more noticable
        //  
        //  cv::Mat rgb;
        //  cv::cvtColor(bgr, rgb, cv::COLOR_BGR2RGB); // Converts the image to rgb because openCV is stupid and does bgr :P

        //  wxImage bluredImage = ImageUtilities::wxImageFromCVMat(rgb);

        //  canvas.DrawBitmap(bluredImage, 0, 0, 0);
        //  lastX = (int)*angleX;
        //}

        if (!networkConnector->Send((int)(*angleX)) && networkConnector->isConnected()) // Not connected
          statusBar->SetStatusText("Conntected: No", 0);
        else // Working correctly
          statusBar->SetStatusText("Conntected: Yes", 0);

        if (!networkConnector->RecvCheck() && networkConnector->isConnected()) // checks if robot recieved 
          continue;

        // Moving camera to correct arc length
        int move = point.x + (((int)*angleX) * RADIUS);
        int interval = 10; // How often the frame is drawn to screen
        // Draw Camera on canvas
        if (move > lastMove && m_DebugMode == CameraDisplay::Mode::Off) // right of last frame
        {
          for (int i = lastMove; i < move; i += interval) // Drag loop
          {
            cv::Mat mat(m_CameraController->GetNeckCam());
            m_Image = ImageUtilities::wxImageFromCVMat(mat);
            canvas.DrawBitmap(m_Image, i, point.y, false);
          }
        }
        else if (move < abs(lastMove) && m_DebugMode == CameraDisplay::Mode::Off) // left of last frame
        {
          for (int i = lastMove; i > move; i -= interval) // drag loop
          {
            cv::Mat mat(m_CameraController->GetNeckCam());
            m_Image = ImageUtilities::wxImageFromCVMat(mat);
            canvas.DrawBitmap(m_Image, i, point.y, false);
          }
        }
        lastMove = move;

        // Draw large image on canvas
        canvas.DrawBitmap(m_Image, move, point.y, false);

        if (m_DebugMode == CameraDisplay::Mode::On) statusBar->SetStatusText("X: " + std::to_string((int)(*angleX)) + "°", 2);
        else statusBar->SetStatusText("", 2);
      }
    }
  }
  else
  {
    wxMessageDialog* errorMsgBox = new wxMessageDialog(NULL, wxT("Camera controller not found! \nPointer is null. Panic?"), wxT("Camera Error"), wxOK | wxICON_ERROR);
    errorMsgBox->ShowModal();
  }
}
void CameraDisplay::DisplayStop()
{
  m_DisplayMode = Mode::Off;
  // Turned off. Hide panel.
  HideWithEffect(wxSHOW_EFFECT_EXPAND);
}
void CameraDisplay::DebugToggle() // Debug mode is when the lines for facetracking are shown
{
  if (m_DebugMode == Mode::Off) m_DebugMode = Mode::On;
  else m_DebugMode = Mode::Off;
}
CameraDisplay::Mode CameraDisplay::DebugMode()
{
  return m_DebugMode;
}
CameraDisplay::Mode CameraDisplay::DisplayMode()
{
  return m_DisplayMode;
}
void CameraDisplay::AcceptNewFrame(cv::Mat &&newFrame)
{
  if (m_CurrentFrame == 0)
  {
    m_Frame1 = newFrame.clone();
    m_CurrentFrame = 1;
  }
  else
  {
    m_Frame0 = newFrame.clone();
    m_CurrentFrame = 0;
  }
}
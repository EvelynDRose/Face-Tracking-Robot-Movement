#include "MainFrame.h"
#include <wx/wxprec.h>
#include <opencv2/highgui.hpp>
#include <string>
#include <locale>
#include <codecvt>
#include <thread>
#include <iostream>
#pragma comment(lib, "opencv_world451.lib")

#include <wx/msgdlg.h>
#include <wx/chartype.h>

// Assorted Macros for wxWidgets
BEGIN_EVENT_TABLE(MainFrame, wxFrame)
EVT_MENU(ID_CameraSelect, MainFrame::OnCameraSelect)
EVT_MENU(ID_CameraToggle, MainFrame::OnCameraToggle)
EVT_MENU(ID_Connect, MainFrame::OnConnect)
EVT_MENU(ID_DesktopVersion, MainFrame::OnDesktop)
EVT_MENU(ID_DebugToggle, MainFrame::OnDebugToggle)
EVT_MENU(ID_ShowTestFrame, MainFrame::OnShowTestFrame)
EVT_MENU(wxID_EXIT, MainFrame::OnExit)
EVT_MENU(wxID_ABOUT, MainFrame::OnAbout)
END_EVENT_TABLE()

MainFrame::MainFrame(const wxString& title, const wxPoint& pos, const wxSize& size) : wxFrame(NULL, wxID_ANY, title, pos, size, wxMAXIMIZE | wxDEFAULT_FRAME_STYLE)
{
  // Setup Menu and Status Bar
  InitMenu();
  CreateStatusBar(3);
  // Instantiate assorted window classes
  m_CameraSelector = new CameraSelectorFrame(this);
  m_CameraController = new CameraController(m_CameraSelector);
  m_CameraDisplay = new CameraDisplay(this, m_CameraController);
  m_FaceController = new FaceController(m_CameraController, m_CameraDisplay);
  m_NetworkConnector = new NetworkConnector();
}
void MainFrame::InitMenu()
{
  // Creating the tool bar
  m_MainMenuBar = new wxMenuBar();
  wxMenu* file = new wxMenu();
  file->Append(wxID_EXIT);
  m_CameraMenu = new wxMenu();
  m_CameraMenu->Append(ID_CameraSelect, "Select Camera", "Selects Camera");
  m_CameraMenu->Append(ID_CameraToggle, "Camera &On \tCtrl-O", "Turns Camera On/Off", wxITEM_CHECK);
  m_CameraMenu->Append(ID_DesktopVersion, "Desktop Version", "Use the desktop version of Fovea", wxITEM_CHECK);
  m_CameraMenu->Append(ID_Connect, "Connect Robot", "Tries to connect to robot");
  wxMenu* test = new wxMenu();
  test->Append(ID_DebugToggle, "Camera Debug", "Turn on Debug display for camera.", wxITEM_CHECK);
  test->Append(ID_ShowTestFrame, "Show Test Frame", "Show a test frame from the camera.");
  wxMenu* help = new wxMenu();
  help->Append(wxID_ABOUT, "About", "Fovea, version 2.0");
  m_MainMenuBar->Append(file, "&File");
  m_MainMenuBar->Append(m_CameraMenu, "&Camera");
  m_MainMenuBar->Append(test, "&Test");
  m_MainMenuBar->Append(help, "&Help");
  SetMenuBar(m_MainMenuBar);

  // Status bar set up
  int widths[4] = { 300, 300, 300, 300 };
  m_StatusBar->SetStatusWidths(4, widths);
  m_StatusBar->SetMinHeight(35);
  wxFont myFont(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL);
  m_StatusBar->SetFont(myFont);
  // Setting default status bar
  m_StatusBar->SetStatusText("Conntected: No", 0);
  m_StatusBar->SetStatusText("Face Found: No", 1);
}
void MainFrame::OnExit(wxCommandEvent& event)
{
  Destroy();
}
void MainFrame::OnAbout(wxCommandEvent& event)
{
  wxMessageBox("Fovea is a product of TITIL. \nVersion 2.0",
    "Fovea", wxOK | wxICON_INFORMATION);
}
void MainFrame::OnCameraSelect(wxCommandEvent& event)
{
  if (m_CameraController->Mode() == CameraController::CameraMode::CameraOn) // Resets camera toggle
    OnCameraToggle(event);
  m_CameraSelector->Show(true);
  m_CameraMenu->Check(1, false); // Unchecks camera toggle
}
void MainFrame::OnCameraToggle(wxCommandEvent& event) 
{
  // Turns Camera on/off
  if (m_CameraController->Mode() == CameraController::CameraMode::CameraOn)
  {
    if (m_FaceController->Mode() == FaceController::Modes::On)//stops face controller first
      m_FaceController->Stop();
    if (m_CameraDisplay->DisplayMode() == CameraDisplay::Mode::On)
      m_CameraDisplay->DisplayStop();

    m_CameraController->StopCamera();
  }
  else
  {
    if (desktop)
      m_CameraController->StartNeckCamera();
    m_CameraController->StartCamera();

    m_CameraDisplayThread = new std::thread(&CameraDisplay::DisplayStart, m_CameraDisplay, m_StatusBar, m_FaceController->XAddress(), m_NetworkConnector);

    // Start new thread for face controler and update to status bar
    m_FaceControllerThread = new std::thread(&FaceController::Start, m_FaceController, m_StatusBar, m_CameraDisplay, &desktop, m_NetworkConnector);

    m_FaceControllerThread->detach();
    m_CameraDisplayThread->detach();
  }
}
void MainFrame::OnConnect(wxCommandEvent& event) 
{
  thread* connectThread = new std::thread(&FaceController::Connect, m_FaceController, m_StatusBar, m_NetworkConnector);
  connectThread->detach();
}
void MainFrame::OnDesktop(wxCommandEvent& event)
{
  if (desktop)
    desktop = false;
  desktop = true;
}
void MainFrame::OnDebugToggle(wxCommandEvent& event)// This just turns on and off debug mode for camera display
{
  m_CameraDisplay->DebugToggle();
}
//remove this function later maybe... :) I find it unnessisary for anyone who isn't a developer debugging the code.
void MainFrame::OnShowTestFrame(wxCommandEvent& event)
{
  if (!m_CameraMenu->IsChecked(ID_CameraToggle)) m_CameraMenu->Check(ID_CameraToggle, true);
  std::wstring wTitle = L"Test Frame from ";
  wTitle += m_CameraSelector->GetCameraName();
  std::string sTitle = std::wstring_convert<std::codecvt_utf8<wchar_t>, wchar_t>().to_bytes(wTitle);
  cv::imshow(sTitle, m_CameraController->GetFrame());
}
MainFrame::~MainFrame()
{
  // Stopping all processes before close
  m_FaceController->Stop();
  m_CameraDisplay->DisplayStop();
  m_CameraController->StopCamera();

  // Memory deallocation, may have to check if all of it is being cleared with valgrind
  delete(m_NetworkConnector);
  delete(m_CameraSelector);
  delete(m_CameraController);
  delete(m_CameraDisplay);
  delete(m_FaceController);
  delete(m_FaceControllerThread);
  delete(m_CameraDisplayThread);
}
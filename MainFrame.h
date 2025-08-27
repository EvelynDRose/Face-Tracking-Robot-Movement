#pragma once
#include <wx/wxprec.h>
#include <wx/frame.h>
#include "CameraSelectorFrame.h"
#include "CameraController.h"
#include "CameraDisplay.h"
#include "FaceController.h"
#include "NetworkConnector.h"
#include <thread>
#include <string>
class MainFrame : public wxFrame
{
public:
  MainFrame(const wxString& title, const wxPoint& pos, const wxSize& size);
  ~MainFrame();
  enum { ID_CameraMenu, ID_CameraToggle, ID_Connect, ID_DesktopVersion, ID_FaceTrackerToggle, ID_CameraDisplayToggle, ID_CameraSelect, ID_DebugToggle, ID_ShowTestFrame };

private:
  wxMenuBar* m_MainMenuBar;
  wxMenu* m_CameraMenu;
  CameraSelectorFrame* m_CameraSelector;
  CameraController* m_CameraController;
  CameraDisplay* m_CameraDisplay;
  FaceController* m_FaceController;
  NetworkConnector* m_NetworkConnector;
  wxStatusBar* m_StatusBar = CreateStatusBar(4, wxSB_NORMAL);
  bool desktop = false;

  std::thread* m_FaceControllerThread;
  std::thread* m_CameraDisplayThread;

  void InitMenu();
  void OnExit(wxCommandEvent& event);
  void OnCameraSelect(wxCommandEvent& event);
  void OnCameraToggle(wxCommandEvent& event);
  void OnConnect(wxCommandEvent& event);
  void OnDesktop(wxCommandEvent& event);
  void OnDebugToggle(wxCommandEvent& event);
  void OnShowTestFrame(wxCommandEvent& event);
  void OnAbout(wxCommandEvent& event);
  DECLARE_EVENT_TABLE();
};


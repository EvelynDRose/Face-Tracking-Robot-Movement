#pragma once
#include <wx/wxprec.h>
#include <wx/frame.h>
#include <mfapi.h>
#include <string>

// This is the class to display a window to select which webcam you want to use. (Useful for people with multiple webcams)
class CameraSelectorFrame : public wxFrame
{
public:
  CameraSelectorFrame(wxWindow* parent, const wxString& title=L"Select a Camera");
  int DeviceID();
  std::wstring GetCameraName();

private:
  wxRadioBox* m_radioBox;
  int deviceID = 0;
  std::wstring name = L"Default Camera 0";
  void OnRadioBoxClick(wxCommandEvent& evt);
  void OnClose(wxCloseEvent& event);

  wxDECLARE_EVENT_TABLE();
};


#include "CameraSelectorFrame.h"
#include <mfidl.h>
#include <mfapi.h>
#include <wx/radiobox.h>
#include <wx/frame.h>
#pragma comment(lib, "Mf.lib")
#pragma comment(lib, "Mfplat.lib")

wxBEGIN_EVENT_TABLE(CameraSelectorFrame, wxFrame)
EVT_RADIOBOX(wxID_ANY, CameraSelectorFrame::OnRadioBoxClick)
EVT_CLOSE(CameraSelectorFrame::OnClose)
wxEND_EVENT_TABLE()

CameraSelectorFrame::CameraSelectorFrame(wxWindow* parent, const wxString& title) : wxFrame(parent, wxID_ANY, title)
{
  // Get map of devices
  UINT32 count = 0;
  IMFActivate** ppDevices = NULL;
  IMFAttributes* pconfig = NULL;

  // Set up for the Radio Box for Radio Buttons
  wxPanel* panel = new wxPanel(this, wxID_ANY);  // Create a top-level panel to hold all the contents of the frame
  wxArrayString buttonLabels;

  // Get a list of video capture devices
  MFCreateAttributes(&pconfig, 1);
  pconfig->SetGUID(MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE, MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_GUID);
  MFEnumDeviceSources(pconfig, &ppDevices, &count);
  
  // Add all possible cameras to the radio button list.
  for (UINT32 i = 0; i < count; ++i)
  {
    WCHAR* friendlyName = NULL;
    UINT32 number;
    ppDevices[i]->GetAllocatedString(MF_DEVSOURCE_ATTRIBUTE_FRIENDLY_NAME, &friendlyName, &number);
    buttonLabels.Add(friendlyName);
  }

  if (count == 0) buttonLabels.Add("No cameras detected. Kablooie!");
  m_radioBox = new wxRadioBox(panel, wxID_ANY, "Select one of the options", wxDefaultPosition, wxDefaultSize, buttonLabels, count, wxRA_VERTICAL);

  // Set up the sizer for the panel
  wxBoxSizer* panelSizer = new wxBoxSizer(wxVERTICAL);
  panelSizer->Add(m_radioBox, 1, wxEXPAND | wxALL, 15);
  panelSizer->AddSpacer(15);
  panel->SetSizer(panelSizer);

  // Set up the sizer for the frame and resize the frame according to its contents
  wxBoxSizer* topSizer = new wxBoxSizer(wxVERTICAL);
  topSizer->SetMinSize(215, 100);
  topSizer->Add(panel, 1, wxEXPAND);
  SetSizerAndFit(topSizer);

}

int CameraSelectorFrame::DeviceID()
{
  return deviceID;
}

std::wstring CameraSelectorFrame::GetCameraName()
{
  return name;
}

void CameraSelectorFrame::OnRadioBoxClick(wxCommandEvent& evt)
{
  name = m_radioBox->GetString(evt.GetSelection());
  deviceID = evt.GetSelection();
  this->Show(false);
}
// Override the close event so closing this window doesn't nuke it.
void CameraSelectorFrame::OnClose(wxCloseEvent& event)
{
  this->Show(false);
}


#pragma once
#include <wx/wxprec.h>
#include <wx/bitmap.h>
#include <wx/event.h>
#include <wx/panel.h>
#include <wx/image.h>
#include <wx/dragimag.h>
#include "CameraController.h"
#include "NetworkConnector.h"
#include <math.h>
#include "Timing.h"

#define FACETRACKINGDEBUG_FPS 30

class CameraDisplay : public wxPanel
{
public:
  CameraDisplay(wxFrame* parent, CameraController* cc);
  enum class Mode { On, Off };
  void DisplayStart(wxStatusBar* statusBar, double* angleX, NetworkConnector*);
  void DisplayStop();
  Mode DebugMode();
  Mode DisplayMode();
  void AcceptNewFrame(cv::Mat&& newFrame);
  void DebugToggle();


private:
  CameraController* m_CameraController;
  Mode m_DebugMode = Mode::Off;
  Mode m_DisplayMode = Mode::Off;
  Mode m_MoveToggle = Mode::On;
  cv::Mat m_Frame0 = cv::Mat(1000, 1000, CV_8UC1);
  cv::Mat m_Frame1 = cv::Mat(1000, 1000, CV_8UC1);;
  int m_CurrentFrame = 0;
  wxImage m_Image;
  int ptX, ptY;
};


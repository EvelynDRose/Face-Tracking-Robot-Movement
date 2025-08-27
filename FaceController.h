#pragma once

#include "FaceTracker.h"
#include "CameraController.h"
#include "CameraDisplay.h"
#include "NetworkConnector.h"
#include <opencv2/core/mat.hpp>
#include <wx/notifmsg.h>
#include "Timing.h"

#define FACETRACKING_FPS 30

class FaceController : public wxPanel
{
public:
  enum class Modes { On, Off };
  FaceController(CameraController* cc, CameraDisplay* ftdb);
  void Start(wxStatusBar* statusBar, CameraDisplay* display, bool*, NetworkConnector*);
  void Stop();
  // Getters
  Modes Mode() { return m_Mode; }
  double* XAddress() { return &angleX; }
  void Connect(wxStatusBar*, NetworkConnector*);

private:
  Modes m_Mode = Modes::Off;
  CameraController* m_CameraController;
  FaceTracker* m_FaceTracker;
  CameraDisplay* m_CameraDisplay;
  double angleX;
  bool GiveUpOnNetwork = true;
};


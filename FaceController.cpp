#include "FaceController.h"
#include <string>
#include "ImageUtilities.h"

#include <dlib/cuda/cuda_dlib.h>

#define MAXMOVEMENTANGLE 15
#define JITTERLEVEL 7

// Got this from VDEngineering on Youtube :)
// www.youtube.com/watch?v=ruB917YmtgE
double kalman(double U)
{
  static const double R = 100; // Increasing this will make the data smoother :)
  static const double H = 1.00; // Increasing this value decreases the height of the data (closer to 0)
  // Dont change these values
  static double Q = 10;
  static double P = 0;
  static double Uhat = 0;
  static double K = 0;

  K = (P * H) / (H * P * H + R);
  Uhat = Uhat + K * (U - H * Uhat);
  P = (1 - K * H) * P + Q;

  return Uhat;
}
FaceController::FaceController(CameraController* cameraController, CameraDisplay* cameraDisplay) : m_CameraController(cameraController), m_CameraDisplay(cameraDisplay)
{
  m_FaceTracker = new FaceTracker();
}
void FaceController::Start(wxStatusBar* statusBar, CameraDisplay* display, bool* desktop, NetworkConnector* networkConnector)
{
  m_Mode = Modes::On;
  double projectedX, projectedY; // Nose points to make the pinnoccio nose projection to show face angle
  double angleY, angleZ; // 3D angles for the face.
  double kal = 0, prevKal;

  if (m_CameraController->Mode() != CameraController::CameraMode::CameraOn) m_CameraController->StartCamera();
  while (m_Mode == Modes::On)
  {
    boolean debug = false;
    if (m_CameraDisplay->DebugMode() == CameraDisplay::Mode::On) debug = true;

    if (m_CameraDisplay->DebugMode() == CameraDisplay::Mode::On) //When debug is on show webcam camera
    {
      m_CameraDisplay->AcceptNewFrame(m_FaceTracker->GetFaceOrientation(m_CameraController->GetFrame(), projectedX, projectedY, angleX, angleY, angleZ, statusBar, debug));
    }
    else // When debug is off, show robot camera
    {
      m_FaceTracker->GetFaceOrientation(m_CameraController->GetFrame(), projectedX, projectedY, angleX, angleY, angleZ, statusBar, debug);
      if (*desktop) // this is desktop version, it gets the display of the second camera
        m_CameraDisplay->AcceptNewFrame(m_CameraController->GetNeckCam());
      else // this is robot version (default), it gets the display of the camera from the robot
        if (networkConnector->isConnected()) m_CameraDisplay->AcceptNewFrame(networkConnector->Receive());
    }

    // Smooth data
    prevKal = kal;
    kal = kalman(angleX);

    // Filter data by jitter and max movement
    if (kal < (prevKal + JITTERLEVEL) && kal >(prevKal - JITTERLEVEL)) kal = prevKal; // Jitter threshold
    if (kal > (prevKal + MAXMOVEMENTANGLE)) kal = prevKal + MAXMOVEMENTANGLE;
    else if (kal < (prevKal - MAXMOVEMENTANGLE)) kal = prevKal - MAXMOVEMENTANGLE;

    if (kal > 45) kal = 45;
    if (kal < -45) kal = -45;

    angleX = kal;
  }
}
void FaceController::Connect(wxStatusBar* statusBar, NetworkConnector* networkConnector)
{
   wxNotificationMessage notice("Connect", "Please connect the robot to the computer now", NULL);
  notice.Show();
  if (!networkConnector->Connect())
  {
    notice.SetMessage("Wasn't able to connect to robot. Please try again... :(");
    notice.Show();
    GiveUpOnNetwork = true;
  }
  else
  {
    notice.SetMessage("Connection Successful! :D");
    notice.Show();
    statusBar->SetStatusText("Conntected: Yes", 0);
    GiveUpOnNetwork = false;
  }
  notice.Close();
}
void FaceController::Stop()
{
  m_Mode = Modes::Off;
}
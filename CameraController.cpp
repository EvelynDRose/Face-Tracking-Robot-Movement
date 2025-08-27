#include "CameraController.h"
#include "opencv2/core.hpp"
#pragma comment(lib, "opencv_world451.lib")
CameraController::CameraController(CameraSelectorFrame* csf) : m_CameraSelector(csf)
{
}

void CameraController::StartCamera()
{
  FaceCamera.open(m_CameraSelector->DeviceID());
  FaceCamera.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
  FaceCamera.set(cv::CAP_PROP_FRAME_HEIGHT, 720);
  if (!FaceCamera.isOpened())
  {
    wxMessageBox("Critical Error", "Failed to open camera. Do you have a camera?", wxOK | wxICON_ERROR);
    return;
  }
  m_CameraMode = CameraMode::CameraOn;
}

void CameraController::StartNeckCamera()
{
  NeckCamera.open(1);
  FaceCamera.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
  FaceCamera.set(cv::CAP_PROP_FRAME_HEIGHT, 720);
  if (!NeckCamera.isOpened())
  {
    wxMessageBox("Critical Error", "Failed to open camera. Do you have a camera?", wxOK | wxICON_ERROR);
    return;
  }
}

void CameraController::StopCamera()
{
  if(NeckCamera.isOpened())
    NeckCamera.release();
  FaceCamera.release();
  m_CameraMode = CameraMode::CameraOff;
}

CameraController::CameraMode CameraController::Mode()
{
  return m_CameraMode;
}

cv::Mat CameraController::GetFrame()
{
  if (m_CameraMode == CameraMode::CameraOff)
  {
    StartCamera();
  }
  cv::Mat frame;
  FaceCamera.read(frame);
  return frame;
}

cv::Mat CameraController::GetNeckCam()
{
  cv::Mat frame;
  NeckCamera.read(frame);
  return frame;
}

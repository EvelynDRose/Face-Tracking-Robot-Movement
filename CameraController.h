#pragma once
#include "CameraSelectorFrame.h"
#include <opencv2/opencv.hpp>
#include "Timing.h"

class CameraController
{
public:
  CameraController(CameraSelectorFrame* csf);
  enum class CameraMode { CameraOn, CameraOff };
  void StartCamera();
  void StartNeckCamera();
  void StopCamera();
  CameraMode Mode();
  cv::Mat GetFrame();
  cv::Mat GetNeckCam();


private:
  CameraSelectorFrame* m_CameraSelector;
  cv::VideoCapture FaceCamera;
  cv::VideoCapture NeckCamera; // for desktop version only
  CameraMode m_CameraMode = CameraMode::CameraOff;
};


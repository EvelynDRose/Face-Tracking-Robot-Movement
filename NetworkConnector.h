#pragma once
#include <wx/wx.h>
#include <string>
#include <opencv2/core/mat.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc/imgproc.hpp>

class NetworkConnector
{
public:
  NetworkConnector();
  bool Connect();
  bool isConnected() { return m_Connected; }
  bool Send(int x);
  bool RecvCheck();
  cv::Mat Receive();
  ~NetworkConnector();

private:
  bool m_Connected = false;
  SOCKET m_ConnectionSocket = INVALID_SOCKET;
  char* connectedIP;
};


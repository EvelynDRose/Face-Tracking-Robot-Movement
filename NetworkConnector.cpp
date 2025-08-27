#include "NetworkConnector.h"
#include <string>

#define DEFAULT_BUFLEN 512
#define DEFAULT_PORT 8137
#define IPADDRESS "10.237.46.113"
#pragma comment(lib, "ws2_32.lib")
#pragma warning(disable:4996) 

NetworkConnector::NetworkConnector()
{

}

bool NetworkConnector::Connect()
{
  WSADATA wsaData;
  int wsResult;
  SOCKET sock;
  sockaddr_in serverAdd, clientAdd;

  // Initialize Winsock
  wsResult = WSAStartup(MAKEWORD(2, 2), &wsaData);

  // Setup remote socket
  serverAdd.sin_family = AF_INET;
  serverAdd.sin_addr.s_addr = INADDR_ANY;
  serverAdd.sin_port = htons(DEFAULT_PORT);

  // Create a SOCKET for connecting to server
  sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

  //bind
  if (bind(sock, (SOCKADDR*)&serverAdd, sizeof(serverAdd)) < 0)
  {
    wxMessageBox("Can't bind to IP/port!");
    m_ConnectionSocket = INVALID_SOCKET;
    return false;
  }

  //Listen
  std::cout << "Listening" << std::endl;
  if (listen(sock, 3) < 0)
  {
    wxMessageBox("Can't Listen");
    m_ConnectionSocket = INVALID_SOCKET;
    return false;
  }

  struct timeval tv;
  tv.tv_sec = 30; // duration before time out (in seconds)
  tv.tv_usec = 0;
  fd_set rfds;
  FD_ZERO(&rfds);
  FD_SET(sock, &rfds);

  int iResult = select(sock+1, &rfds, (fd_set*)0, (fd_set*)0, &tv);

  m_ConnectionSocket = accept(sock, NULL, NULL);

  // Check and see if our connection went south.
  if (m_ConnectionSocket == INVALID_SOCKET) {
    WSACleanup();
    m_Connected = false;
    return false;
  }
  m_Connected = true;
  return true;
}

bool NetworkConnector::Send(int x)
{
  if (m_Connected)
  {
    std::string data = std::to_string(x) + "|"; // Add separator so the robot doen't merge numbers.
    if (send(m_ConnectionSocket, data.c_str(), (int)strlen(data.c_str()), 0) != SOCKET_ERROR)
    {
      return true;
    }
  }
  return false;
}

bool NetworkConnector::RecvCheck()
{
  if (m_Connected)
  {
    char check[20];
    if (recv(m_ConnectionSocket, check, 20, 0) > 0)
      return true;
  }
  return false;
}

cv::Mat NetworkConnector::Receive()
{
  cv::Mat rgb;
  if (m_Connected)
  {
    int size = 0;
    int iResult1 = 0;
    std::vector<byte> byteVector; // Using vector because its easier to decode at the end.

    // Receive until the peer shuts down the connection
    char len[6] = {};

    iResult1 = recv(m_ConnectionSocket, len, 6, 0); //recv size first for while loop later to receive all data

    if (iResult1 > 0) {
      std::string tem = len;
      if (!tem.empty() && std::find_if(tem.begin(), tem.end(), [](unsigned char c) { return !std::isdigit(c); }) == tem.end()) // Checks if string can convert to int
        size = stoi(tem);

      // loop to receive all bytes from send since they are sent in sections. ~20000 bytes at a time
      while (size > 0)
      {
        byte* image = new byte[size];
        int iResult2 = 0;
        iResult2 = recv(m_ConnectionSocket, (char*)image, size, 0); //recv image bytes

        if (iResult2 > 0)
        {
          std::vector<byte> holder(image, image + iResult2);
          byteVector.insert(byteVector.end(), holder.begin(), holder.end()); // Concatanates vector of the received portion to the whole image vector
          size -= iResult2;
        }
      }
      cv::Mat bgr = cv::imdecode(byteVector, 1); // Decodes the image in color. Can either PNG or JPEG
      cv::cvtColor(bgr, rgb, cv::COLOR_BGR2RGB); // Converts the image to rgb because openCV is stupid and does bgr :P

    }
    else if (iResult1 == 0)
      printf("Connection closing...\n");
    else {
      printf("recv failed: %d\n", WSAGetLastError());
      closesocket(m_ConnectionSocket);
      WSACleanup();
    }
  }
  return rgb;
}

NetworkConnector::~NetworkConnector()
{
  shutdown(m_ConnectionSocket, 1);
  closesocket(m_ConnectionSocket);
  WSACleanup();
}

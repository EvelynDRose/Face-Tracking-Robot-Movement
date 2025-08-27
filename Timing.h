#pragma once
#include <ctime>
#include <string>
#include <fstream>
using namespace std;

class Timing
{
private:
  clock_t lastTime = clock(); 
  clock_t lastLastTime = clock();
  std::ofstream logFile;

public:
  Timing(string filename="Foveawx.txt");
  ~Timing();
  void init() { lastTime = clock(); }
  void debugPrint();
  void debugPrint(string s);
  void update() { lastLastTime = lastTime; lastTime = clock(); }
  void debugPrintAndUpdate();
  void debugPrintAndUpdate(string s);

};

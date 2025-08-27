#include "Timing.h"
#include <sstream>
#include <iostream>
#include <string>


using namespace std;

Timing::Timing(string filename)
{
  logFile.open(filename);
}
void Timing::debugPrintAndUpdate()
{
  debugPrint();
  update();
}

void Timing::debugPrintAndUpdate(string s)
{
  debugPrint(s);
  update();
}

void Timing::debugPrint()
{
  logFile << "Time Taken: " << ((clock() - lastTime) / (double)(CLOCKS_PER_SEC / 1000)) << " ms\n";
  logFile.flush();
}

void Timing::debugPrint(string s)
{
  logFile<< s.c_str() << " Elapsed time: " << (clock() - lastTime) / (double)(CLOCKS_PER_SEC / 1000) << " ms\n";
  logFile.flush();
}

Timing::~Timing()
{
  logFile.close();
}
#include "ImageUtilities.h"

wxImage ImageUtilities::wxImageFromCVMat(cv::Mat& source)
{
  cv::Mat convertedMat;
  if (source.channels() == 1) { cvtColor(source, convertedMat, cv::COLOR_GRAY2RGB); }
  else if (source.channels() == 4) { cvtColor(source, convertedMat, cv::COLOR_BGRA2RGB); }
  else { cvtColor(source, convertedMat, cv::COLOR_BGR2RGB); }

  long convertedMatSize = convertedMat.rows * convertedMat.cols * convertedMat.channels();
  wxImage returnImage(convertedMat.cols, convertedMat.rows, (unsigned char*)malloc(convertedMatSize), false);
  unsigned char* convertedMatData = convertedMat.data;
  unsigned char* returnImageData = returnImage.GetData();
  for (long i = 0; i < convertedMatSize; i++) { returnImageData[i] = convertedMatData[i]; }

  return returnImage;
}



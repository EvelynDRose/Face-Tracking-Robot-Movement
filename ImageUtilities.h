#pragma once
#include <wx/image.h>
#include <opencv2/imgproc.hpp>

class ImageUtilities
{
public:
  static wxImage wxImageFromCVMat(cv::Mat& source); // Honestly, this will OFTEN be an rvalue.
};


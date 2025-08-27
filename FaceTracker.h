#pragma once

#include <dlib/image_processing.h>
#include <dlib/image_processing/frontal_face_detector.h>
#include <dlib/image_processing/render_face_detections.h>
#include <dlib/opencv/cv_image.h>
#include <opencv2/imgproc.hpp>
#include <opencv2/calib3d/calib3d.hpp>
#include <vector>
#include <ctime>
#include <opencv2/core/mat.hpp>
#include <wx/frame.h>

#include <iostream>
#include <string>
#include <stdlib.h>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>

#include <dlib/opencv.h>
#include <dlib/dnn.h>

#include <wx/wxprec.h>

#include "Timing.h"

#define IMAGECOLS 1920
#define IMAGEROWS 1080

using namespace dlib;

// ----------------------------------------------------------------------------------------

template <long num_filters, typename SUBNET> using con5d = con<num_filters,5,5,2,2,SUBNET>;
template <long num_filters, typename SUBNET> using con5  = con<num_filters,5,5,1,1,SUBNET>;

template <typename SUBNET> using downsampler  = relu<affine<con5d<32, relu<affine<con5d<32, relu<affine<con5d<16,SUBNET>>>>>>>>>;
template <typename SUBNET> using rcon5  = relu<affine<con5<45,SUBNET>>>;

using net_type = loss_mmod<con<1,9,9,1,1,rcon5<rcon5<rcon5<downsampler<input_rgb_image_pyramid<pyramid_down<6>>>>>>>>;

// ----------------------------------------------------------------------------------------

class FaceTracker
{
public:
  FaceTracker();
  cv::Mat GetFaceOrientation(cv::Mat &&currentFrame, double &projectedX, double &projectedY, double& angleX, double& angleY, double& angleZ, wxStatusBar* statusBar, boolean debug);
  cv::Mat DrawFaceLines(std::vector<dlib::full_object_detection> faces, int matRows, int matCols, cv::Scalar lineColor, cv::Scalar backgroundColor);

private:
  dlib::shape_predictor pose_model;
  net_type mmodFaceDetector;
  void findOrientation(dlib::full_object_detection facePoints, cv::Mat& rotVector, cv::Mat& transVector, int imageColumns = IMAGECOLS, int imageRows = IMAGEROWS);
};

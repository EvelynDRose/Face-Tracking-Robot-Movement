
#include "FaceTracker.h"
#define FACEDETECTION "mmod_human_face_detector.dat"
#define FACELANDMARKS "shape_predictor_68_face_landmarks_GTX.dat"
#define SCALE .40 // 20% is way too small to have reliable face detection, 30% seems like a good scale

FaceTracker::FaceTracker()
{
  // Load Face landmarks file.
  try
  {
    dlib::deserialize(FACELANDMARKS) >> pose_model;
    dlib::deserialize(FACEDETECTION) >> mmodFaceDetector; // Either something wrong with mmonFaceDetector, or the model, or the two are just incompatable together for some reason
  }
  catch (dlib::serialization_error e)
  {
    OutputDebugStringA(e.info.c_str());
  }
}

void FaceTracker::findOrientation(dlib::full_object_detection facePoints, cv::Mat& rotVector, cv::Mat& transVector, int imageColumns, int imageRows)
{
  // source Face
  std::vector<cv::Point2d> sourceFace;
  sourceFace.push_back(cv::Point2d(facePoints.part(30).x(), facePoints.part(30).y())); // Nose Tip
  sourceFace.push_back(cv::Point2d(facePoints.part( 8).x(), facePoints.part( 8).y())); // Chin
  sourceFace.push_back(cv::Point2d(facePoints.part(36).x(), facePoints.part(36).y())); // Left Eye
  sourceFace.push_back(cv::Point2d(facePoints.part(45).x(), facePoints.part(45).y())); // Right Eye
  sourceFace.push_back(cv::Point2d(facePoints.part(48).x(), facePoints.part(48).y())); // Left Mouth Corner
  sourceFace.push_back(cv::Point2d(facePoints.part(54).x(), facePoints.part(54).y())); // Right Mouth corner

  // 3D model points.
  std::vector<cv::Point3d> modelMatrix;
  modelMatrix.push_back(cv::Point3d(0.0f, 0.0f, 0.0f));               // Nose tip
  modelMatrix.push_back(cv::Point3d(0.0f, -330.0f, -65.0f));          // Chin
  modelMatrix.push_back(cv::Point3d(-225.0f, 170.0f, -135.0f));       // Left eye left corner
  modelMatrix.push_back(cv::Point3d(225.0f, 170.0f, -135.0f));        // Right eye right corner
  modelMatrix.push_back(cv::Point3d(-150.0f, -150.0f, -125.0f));      // Left Mouth corner
  modelMatrix.push_back(cv::Point3d(150.0f, -150.0f, -125.0f));       // Right mouth corner

  // Camera Model
  cv::Mat cameraMatrix = (cv::Mat_<double>(3.0, 3.0) << imageColumns, 0, imageColumns / 2, 0, imageColumns, imageRows / 2, 0, 0, 1);

  cv::Mat distCoeffs = cv::Mat::zeros(4, 1, cv::DataType<double>::type);

  // Orientation Results: Rotation and translation
  cv::solvePnP(modelMatrix, sourceFace, cameraMatrix, distCoeffs, rotVector, transVector);
}

cv::Mat FaceTracker::DrawFaceLines(std::vector<dlib::full_object_detection> faces, int matRows, int matCols, cv::Scalar lineColor, cv::Scalar backgroundColor)
{
  cv::Mat returnImage(matRows, matCols, CV_8UC3, backgroundColor);
  for (size_t i = 0; i < faces.size(); ++i)
  {
    if (faces[i].num_parts() == 68)
    {
      for (unsigned long j = 1; j <= 16; ++j) // Ear to ear around chin
        cv::line(returnImage, cv::Point(faces[i].part(j - 1).x(), faces[i].part(j - 1).y()), cv::Point(faces[i].part(j).x(), faces[i].part(j).y()), lineColor);
      for (unsigned long j = 18; j <= 21; ++j) // Left Eyebrow
        cv::line(returnImage, cv::Point(faces[i].part(j - 1).x(), faces[i].part(j - 1).y()), cv::Point(faces[i].part(j).x(), faces[i].part(j).y()), lineColor);
      for (unsigned long j = 23; j <= 26; ++j) // Right Eyebrow
        cv::line(returnImage, cv::Point(faces[i].part(j - 1).x(), faces[i].part(j - 1).y()), cv::Point(faces[i].part(j).x(), faces[i].part(j).y()), lineColor);
      for (unsigned long j = 28; j <= 30; ++j) // Top of nose
        cv::line(returnImage, cv::Point(faces[i].part(j - 1).x(), faces[i].part(j - 1).y()), cv::Point(faces[i].part(j).x(), faces[i].part(j).y()), lineColor);
      for (unsigned long j = 31; j <= 35; ++j) // Bottom of nose
        cv::line(returnImage, cv::Point(faces[i].part(j - 1).x(), faces[i].part(j - 1).y()), cv::Point(faces[i].part(j).x(), faces[i].part(j).y()), lineColor);
      for (unsigned long j = 37; j <= 41; ++j) // Left Eye
        cv::line(returnImage, cv::Point(faces[i].part(j - 1).x(), faces[i].part(j - 1).y()), cv::Point(faces[i].part(j).x(), faces[i].part(j).y()), lineColor);
      for (unsigned long j = 43; j <= 47; ++j) // Right Eye
        cv::line(returnImage, cv::Point(faces[i].part(j - 1).x(), faces[i].part(j - 1).y()), cv::Point(faces[i].part(j).x(), faces[i].part(j).y()), lineColor);
      for (unsigned long j = 49; j <= 59; ++j) // Lips, Outer
        cv::line(returnImage, cv::Point(faces[i].part(j - 1).x(), faces[i].part(j - 1).y()), cv::Point(faces[i].part(j).x(), faces[i].part(j).y()), lineColor);
      for (unsigned long j = 61; j <= 67; ++j) // Lips, inside
        cv::line(returnImage, cv::Point(faces[i].part(j - 1).x(), faces[i].part(j - 1).y()), cv::Point(faces[i].part(j).x(), faces[i].part(j).y()), lineColor);
    }
  }
  return returnImage;
}
cv::Mat FaceTracker::GetFaceOrientation(cv::Mat &&currentFrame, double& projectedX, double& projectedY, double& angleX, double& angleY, double& angleZ, wxStatusBar* statusBar, boolean debug)
{
  cv::Mat rotVector = cv::Mat::zeros(3, 1, CV_64F);
  cv::Mat transVector = cv::Mat::zeros(3, 1, CV_64F);
  cv::Mat combinedImage; // Return value.

  // Find the face
  try
  {
    // convert from OpenCv format to DLib format.
    cv::Mat resizedImage; 
    double scale = (400.0 / currentFrame.size().height); // scale for smaller image, height = 400 is good for qucik and accurate face detection. anything < 300 is bad
    cv::resize(currentFrame, resizedImage, cv::Size((int)(currentFrame.size().width * scale), (int)(currentFrame.size().height * scale))); // Resizing image for faster face detection
    dlib::cv_image<dlib::bgr_pixel> dimg(resizedImage); // detection image, this is a scaled down image of the camera input. Making this smaller allows the face detection to be faster
    dlib::cv_image<dlib::bgr_pixel> pimg(currentFrame); // pose_model image

    dlib::matrix<dlib::rgb_pixel> detectMatrix;
    dlib::assign_image(detectMatrix, dimg);

    // Detect faces 
    std::vector<dlib::mmod_rect> mmod = mmodFaceDetector(detectMatrix); // 100~ ms
    //converting mmod_rect to rect
    std::vector<dlib::rectangle> faces;
    for (auto&& d : mmod)
    {
      faces.push_back(dlib::scale_rect(d.rect, 1 / scale));
    }

    // Find the pose of each face.
    std::vector<dlib::full_object_detection> shapes;
    for (unsigned long i = 0; i < faces.size(); ++i)
      shapes.push_back(pose_model(pimg, faces[i]));

    if (shapes.size() > 0)
    {
      // Face detection box
      if (debug) cv::rectangle(currentFrame, cv::Rect(cv::Point2i(shapes[0].get_rect().left(), shapes[0].get_rect().top()), cv::Point2i(shapes[0].get_rect().right() + 1, shapes[0].get_rect().bottom() + 1)), cv::Scalar(0, 0, 255), 2, 7, 0);

      cv::Mat faceOutlines;
      findOrientation(shapes[0], rotVector, transVector, currentFrame.cols, currentFrame.rows);

      if (debug) faceOutlines = DrawFaceLines(shapes, currentFrame.rows, currentFrame.cols, cv::Scalar(255, 255, 0), cv::Scalar(0, 0, 0));
  
      std::vector<cv::Point3d> nose_end_point3D;
      std::vector<cv::Point2d> nose_end_point2D;
      nose_end_point3D.push_back(cv::Point3d(0, 0, 1000.0));
      cv::Mat cameraMatrix = (cv::Mat_<double>(3.0, 3.0) << currentFrame.cols, 0, currentFrame.cols / 2, 0, currentFrame.cols, currentFrame.rows / 2, 0, 0, 1);

      cv::Mat distCoeffs = cv::Mat::zeros(4, 1, cv::DataType<double>::type);
      projectPoints(nose_end_point3D, rotVector, transVector, cameraMatrix, distCoeffs, nose_end_point2D);

      if (debug) cv::line(faceOutlines, cv::Point(shapes[0].part(30).x(), shapes[0].part(30).y()), nose_end_point2D[0], cv::Scalar(255, 255, 0), 4);

      projectedX = (shapes[0].part(30).x() - nose_end_point2D[0].x) / 1000; // Image is reversed.
      projectedY = (nose_end_point2D[0].y - shapes[0].part(30).y()) / 1000;

      if(debug) addWeighted(currentFrame, 1.0, faceOutlines, 1, 0.0, combinedImage);
      else combinedImage = currentFrame.clone();

      // Do the math to get X, Y and Z angles from the rotation and translation vectors.
      cv::Mat rotationMatrix = cv::Mat::zeros(3, 3, CV_64FC1);
      cv::Rodrigues(rotVector, rotationMatrix); // convert Rotation vector to rotation matrix.
      double* _r = rotationMatrix.ptr<double>();

      double projectionMatrix[12] = { _r[0],_r[1],_r[2],0,
                        _r[3],_r[4],_r[5],0,
                        _r[6],_r[7],_r[8],0 };

      cv::Mat camMatrix, rotMatrix, transVect, rotMatrixX, rotMatrixY, rotMatrixZ;
      cv::Vec3d eulerAngles;
      cv::decomposeProjectionMatrix(cv::Mat(3, 4, CV_64FC1, projectionMatrix), camMatrix, rotMatrix, transVect, rotMatrixX, rotMatrixY, rotMatrixZ, eulerAngles);
      angleX = eulerAngles[1]; // Roll
      angleY = eulerAngles[0]; // Pitch
      angleZ = eulerAngles[2]; // Roll


      statusBar->SetStatusText("Face Found: Yes", 1);
      
    }
    else
    {
      combinedImage = currentFrame.clone();
      statusBar->SetStatusText("Face Found: No", 1);
    }

  }
  catch (dlib::fatal_error e)
  {
    OutputDebugStringA(e.info.c_str());
  }  

  return combinedImage;
}

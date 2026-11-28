#ifndef CAMERA_BASE_HPP
#define CAMERA_BASE_HPP
#include <opencv2/opencv.hpp>
class CameraBase
{
public:
    virtual ~CameraBase() = default;
    virtual bool open() = 0;
    virtual bool close() = 0;
    virtual bool capture(cv::Mat & out_img) = 0;
    virtual bool isOpened() const = 0;
};
#endif

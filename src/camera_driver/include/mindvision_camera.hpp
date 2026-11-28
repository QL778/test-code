#ifndef MINDVISION_CAMERA_HPP
#define MINDVISION_CAMERA_HPP
#include "camera_base.hpp"
#include "MVSDK.h"
class MindVisionCamera : public CameraBase
{
public:
    MindVisionCamera();
    ~MindVisionCamera() override;
    bool open() override;
    bool close() override;
    bool capture(cv::Mat & out_img) override;
    bool isOpened() const override;
private:
    MV_HANDLE m_handle = -1;
    bool m_opened = false;
};
#endif

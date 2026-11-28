#ifndef HIK_CAMERA_HPP
#define HIK_CAMERA_HPP
#include "camera_base.hpp"
#include <MvCameraControl.h>
class HikCamera : public CameraBase
{
public:
    HikCamera();
    ~HikCamera() override;
    bool open() override;
    bool close() override;
    bool capture(cv::Mat & out_img) override;
    bool isOpened() const override;
private:
    void* m_handle = nullptr;
    bool m_opened = false;
};
#endif

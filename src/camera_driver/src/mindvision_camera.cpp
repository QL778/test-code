#include "mindvision_camera.hpp"
MindVisionCamera::MindVisionCamera(){}
MindVisionCamera::~MindVisionCamera(){ close(); }
bool MindVisionCamera::open()
{
    if(m_opened) return true;
    MV_CAMERA_LIST cam_list;
    MV_GetCameraList(&cam_list);
    if(cam_list.dwNum == 0) return false;
    m_handle = MV_OpenCamera(&cam_list.CameraInfo[0]);
    if(m_handle < 0) return false;
    MV_StartGrab(m_handle);
    m_opened = true;
    return true;
}
bool MindVisionCamera::close()
{
    if(!m_opened) return true;
    MV_StopGrab(m_handle);
    MV_CloseCamera(m_handle);
    m_handle = -1;
    m_opened = false;
    return true;
}
bool MindVisionCamera::capture(cv::Mat & out_img)
{
    if(!m_opened) return false;
    MV_FRAME_DATA frame;
    if(MV_GetFrame(m_handle, &frame, 1000) != MV_OK)
        return false;
    out_img = cv::Mat(frame.stFrameInfo.dwHeight, frame.stFrameInfo.dwWidth, CV_8UC3, frame.pBuffer);
    MV_ReleaseFrame(m_handle, &frame);
    return true;
}
bool MindVisionCamera::isOpened() const { return m_opened; }
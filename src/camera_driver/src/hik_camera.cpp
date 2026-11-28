#include "hik_camera.hpp"
#include <cstring>
HikCamera::HikCamera(){}
HikCamera::~HikCamera(){ close(); }
bool HikCamera::open()
{
    if(m_opened) return true;
    MV_CC_DEVICE_INFO_LIST dev_list;
    memset(&dev_list,0,sizeof(dev_list));
    if(MV_CC_EnumDevices(MV_GIGE_DEVICE | MV_USB_DEVICE, &dev_list) != MV_OK)
        return false;
    if(dev_list.nDeviceNum == 0) return false;
    if(MV_CC_CreateHandle(&m_handle, dev_list.pDeviceInfo[0]) != MV_OK)
        return false;
    if(MV_CC_OpenDevice(m_handle) != MV_OK)
        return false;
    if(MV_CC_StartGrabbing(m_handle) != MV_OK)
        return false;
    m_opened = true;
    return true;
}
bool HikCamera::close()
{
    if(!m_opened) return true;
    MV_CC_StopGrabbing(m_handle);
    MV_CC_CloseDevice(m_handle);
    MV_CC_DestroyHandle(m_handle);
    m_handle = nullptr;
    m_opened = false;
    return true;
}
bool HikCamera::capture(cv::Mat & out_img)
{
    if(!m_opened) return false;
    MV_FRAME_OUT frame;
    memset(&frame,0,sizeof(frame));
    if(MV_CC_GetImageBuffer(m_handle, &frame, 1000) != MV_OK)
        return false;
    if(frame.stFrameInfo.enPixelType == PixelType_Gvsp_BGR8_Packed)
    {
        out_img = cv::Mat(frame.stFrameInfo.nHeight, frame.stFrameInfo.nWidth, CV_8UC3, frame.pBufAddr);
    }
    else
    {
        out_img = cv::Mat(frame.stFrameInfo.nHeight, frame.stFrameInfo.nWidth, CV_8UC1, frame.pBufAddr);
    }
    MV_CC_FreeImageBuffer(m_handle, &frame);
    return true;
}
bool HikCamera::isOpened() const { return m_opened; }
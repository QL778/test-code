#include <opencv2/opencv.hpp>
#include "armor_core/detector.hpp"
#include <iostream>

int main(int argc, char** argv)
{
    cv::Mat src = cv::imread("/home/ql/ITL_L3B_10_armor_offline.jpeg");
    if(src.empty())
    {
        std::cerr << "图片读取失败！检查路径" << std::endl;
        return -1;
    }

    ArmorParam param;
    param.target_color = 0;   // 0=红色装甲，1=蓝色装甲
    param.red_thresh = 40;
    param.blue_thresh = 40;
    param.min_ratio = 2.0;
    param.max_ratio = 6.0;
    param.max_angle_diff = 15;

    ArmorDetector detector;
    std::vector<Armor> armors = detector.detect(src, param);
    std::cerr << "检测到装甲数量：" << armors.size() << std::endl;

    // 绘制装甲
    for(auto &arm : armors)
    {
        cv::Point2f l_pts[4], r_pts[4];
        arm.left.points(l_pts);
        arm.right.points(r_pts);
        std::vector<cv::Point2f> armor_pts = {l_pts[2], l_pts[1], r_pts[0], r_pts[3]};
        for(int k = 0; k < 4; k++)
        {
            cv::line(src, armor_pts[k], armor_pts[(k+1)%4], cv::Scalar(0,255,0), 2);
        }
        // 去掉原来会崩溃的polylines，改用line画灯条
        for(int k=0;k<4;k++)
        {
            cv::line(src, l_pts[k], l_pts[(k+1)%4], cv::Scalar(0,0,255),1);
            cv::line(src, r_pts[k], r_pts[(k+1)%4], cv::Scalar(255,0,0),1);
        }
    }

    cv::imshow("result", src);
    cv::waitKey(0);
    cv::destroyAllWindows();
    return 0;
}

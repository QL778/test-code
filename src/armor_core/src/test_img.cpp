#include <opencv2/opencv.hpp>
#include "armor_core/detector.hpp"
#include <iostream>

int main()
{
    cv::Mat img = cv::imread("ITL_L3B_10_armor_offline.jpeg");

    if (img.empty())
    {
        std::cout << "图片读取失败！" << std::endl;
        return -1;
    }

    ArmorDetector det;
    auto armors = det.detect(img);

    for (auto &a : armors)
    {
        cv::line(img, a.points[0], a.points[1], cv::Scalar(0, 255, 0), 2);
        cv::line(img, a.points[1], a.points[2], cv::Scalar(0, 255, 0), 2);
        cv::line(img, a.points[2], a.points[3], cv::Scalar(0, 255, 0), 2);
        cv::line(img, a.points[3], a.points[0], cv::Scalar(0, 255, 0), 2);

        cv::putText(img,
                    std::to_string(a.number),
                    a.points[0],
                    cv::FONT_HERSHEY_SIMPLEX,
                    1.0,
                    cv::Scalar(0, 0, 255),
                    2);
    }

    std::cout << "检测到装甲总数：" << armors.size() << std::endl;
    for (const auto &a : armors)
    {
        std::cout << "装甲编号：" << a.number << std::endl;
    }

    cv::imshow("detect_result", img);
    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}

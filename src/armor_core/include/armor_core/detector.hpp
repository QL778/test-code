#ifndef ARMOR_CORE__DETECTOR_HPP_
#define ARMOR_CORE__DETECTOR_HPP_

#include <opencv2/opencv.hpp>
#include <vector>

struct Armor
{
    cv::Point2f points[4];
    int number;
};

class ArmorDetector
{
public:
    ArmorDetector();
    ~ArmorDetector();
    std::vector<Armor> detect(const cv::Mat &img);

private:
    float binary_thresh_;
    int morph_size_;
};

#endif

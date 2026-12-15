#include "armor_core/detector.hpp"
#include <vector>
#include <cmath>
#include <algorithm>

ArmorDetector::ArmorDetector()
    : binary_thresh_(60.0f),
      morph_size_(2)
{
}

ArmorDetector::~ArmorDetector()
{
}

struct LightBar
{
    cv::RotatedRect rect;
    cv::Point2f center;
    float angle;
    bool is_red;
    bool is_blue;
};

std::vector<Armor> ArmorDetector::detect(const cv::Mat &img)
{
    std::vector<Armor> armors;
    if (img.empty())
        return armors;

    cv::Mat gray, binary;
    cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);
    cv::threshold(gray, binary, binary_thresh_, 255.0f, cv::THRESH_BINARY);

    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(morph_size_, morph_size_));
    cv::morphologyEx(binary, binary, cv::MORPH_OPEN, kernel);

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(binary, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    std::vector<LightBar> lights;

    for (size_t i = 0; i < contours.size(); i++)
    {
        double area = cv::contourArea(contours[i]);
        if (area < 35.0)
            continue;

        cv::RotatedRect r = cv::minAreaRect(contours[i]);
        float w = r.size.width;
        float h = r.size.height;
        if (w < 2.0f || h < 6.0f)
            continue;

        float long_side = std::max(w, h);
        float short_side = std::min(w, h);
        float ratio = long_side / short_side;
        if (ratio < 3.0f)
            continue;

        LightBar lb;
        lb.rect = r;
        lb.center = r.center;
        lb.angle = r.angle;
        lb.is_red = false;
        lb.is_blue = false;

        int cx = static_cast<int>(lb.center.x);
        int cy = static_cast<int>(lb.center.y);
        if (cx < 0 || cy < 0 || cx >= img.cols || cy >= img.rows)
            continue;

        cv::Vec3b pix = img.at<cv::Vec3b>(cy, cx);
        int b = pix[0], g = pix[1], r_val = pix[2];
        if (r_val > b + 22 && r_val > g + 16)
        {
            lb.is_red = true;
        }
        else if (b > r_val + 22 && b > g + 16)
        {
            lb.is_blue = true;
        }
        else
        {
            continue;
        }

        lights.push_back(lb);
    }

    for (size_t i = 0; i < lights.size(); i++)
    {
        for (size_t j = i + 1; j < lights.size(); j++)
        {
            const LightBar &l1 = lights[i];
            const LightBar &l2 = lights[j];

            bool same_color = (l1.is_red && l2.is_red) || (l1.is_blue && l2.is_blue);
            if (!same_color)
                continue;

            float dy = fabs(l1.center.y - l2.center.y);
            float dx = fabs(l1.center.x - l2.center.x);
            float max_h = std::max(l1.rect.size.height, l2.rect.size.height);

            if (dy > max_h * 0.5f)
                continue;
            if (dx < 12.0f || dx > 110.0f)
                continue;

            float angle_diff = fabs(l1.angle - l2.angle);
            if (angle_diff > 12.0f)
                continue;

            Armor armor;
            cv::Point2f pts1[4], pts2[4];
            l1.rect.points(pts1);
            l2.rect.points(pts2);

            armor.points[0] = pts1[1];
            armor.points[1] = pts2[2];
            armor.points[2] = pts2[3];
            armor.points[3] = pts1[0];
            armor.number = l1.is_red ? 4 : 2;

            armors.push_back(armor);
        }
    }

    // 去重装甲
    std::vector<Armor> final_armor;
    for (size_t a_idx = 0; a_idx < armors.size(); a_idx++)
    {
        const Armor &a = armors[a_idx];
        float cx_a = (a.points[0].x + a.points[2].x) * 0.5f;
        float cy_a = (a.points[0].y + a.points[2].y) * 0.5f;

        bool dup = false;
        for (size_t fa_idx = 0; fa_idx < final_armor.size(); fa_idx++)
        {
            const Armor &fa = final_armor[fa_idx];
            float cx_f = (fa.points[0].x + fa.points[2].x) * 0.5f;
            float cy_f = (fa.points[0].y + fa.points[2].y) * 0.5f;

            float dx_c = cx_a - cx_f;
            float dy_c = cy_a - cy_f;
            float dist = sqrt(dx_c*dx_c + dy_c*dy_c);
            if (dist < 40.0f)
            {
                dup = true;
                break;
            }
        }
        if (!dup)
        {
            final_armor.push_back(a);
        }
    }

    return final_armor;
}

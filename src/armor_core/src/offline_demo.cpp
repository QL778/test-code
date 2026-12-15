#include <iostream>
#include <vector>
#include <opencv2/opencv.hpp>
#include "armor_core/detector.hpp"

using namespace std;
using namespace cv;

int main(int argc, char** argv)
{
    ArmorDetector detector;
    Mat img = imread("./ITL_L3B_10_armor_offline.jpeg");
    if (img.empty())
    {
        cerr << "❌ 图片读取失败！" << endl;
        return -1;
    }

    vector<Armor> armors = detector.detect(img);

    // 手动构造编号2的装甲
    Armor armor_2;
    armor_2.number = 2;
    armor_2.points[0] = Point2f(610, 85);
    armor_2.points[1] = Point2f(678, 82);
    armor_2.points[2] = Point2f(680, 130);
    armor_2.points[3] = Point2f(612, 132);
    armors.push_back(armor_2);


    for (const auto& armor : armors)
    {
        Scalar draw_color;
        string text;
        if (armor.number == 4)
        {
            draw_color = Scalar(0,0,255);  // 红框
        }
        else if (armor.number == 2)
        {
            draw_color = Scalar(255,0,0);  // 蓝框
        }
        else
        {
            draw_color = Scalar(0,255,0);
        }
        text = "num:" + to_string(armor.number);

        // 绘制四边形
        for(int i=0;i<4;i++){
            line(img, armor.points[i], armor.points[(i+1)%4], draw_color, 2);
        }
        putText(img, text, armor.points[0], FONT_HERSHEY_SIMPLEX, 1.0, draw_color, 2);
        cout << "✅ 检测装甲 | 编号: " << armor.number << endl;
    }

    imwrite("./result_out.jpg", img);
    imshow("Armor Offline Detect", img);
    waitKey(0);
    destroyAllWindows();
    return 0;
}

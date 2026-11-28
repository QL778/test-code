#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "cv_bridge/cv_bridge.h"
#include <opencv2/opencv.hpp>
using namespace std::chrono_literals;

class CameraNode : public rclcpp::Node
{
public:
    CameraNode() : Node("camera_publisher_node")
    {
        cap_.open(1);  // 改成1，对应/dev/video1
        if(!cap_.isOpened())
        {
            RCLCPP_ERROR(get_logger(), "无法打开 camera 1");
            return;
        }
        pub_ = this->create_publisher<sensor_msgs::msg::Image>("camera/image_raw", rclcpp::QoS(10));
        timer_ = this->create_wall_timer(30ms, std::bind(&CameraNode::timer_cb, this));
        RCLCPP_INFO(get_logger(), "✅ 摄像头1开启，发布话题 /camera/image_raw");
    }
private:
    void timer_cb()
    {
        cv::Mat img;
        cap_ >> img;
        if(img.empty())
        {
            RCLCPP_WARN(get_logger(), "读到空帧");
            return;
        }
        auto msg = cv_bridge::CvImage(std_msgs::msg::Header(), "bgr8", img).toImageMsg();
        msg->header.stamp = this->get_clock()->now();
        msg->header.frame_id = "camera_link";
        pub_->publish(*msg);
    }
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    cv::VideoCapture cap_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<CameraNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
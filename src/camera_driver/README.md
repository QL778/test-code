# camera_driver ROS2 工业相机节点
支持：海康威视（MVS SDK）、迈德威视（MVSDK）工业相机
## 1. 相机型号与依赖
- 海康：MV系列USB/GigE相机，依赖 MVS SDK
- 迈德威视：MV系列USB/GigE相机，依赖 MVSDK
- ROS2：Humble
- 依赖包：rclcpp sensor_msgs cv_bridge OpenCV

## 2. 构建
```bash
colcon build --packages-select camera_driver
source install/setup.bash
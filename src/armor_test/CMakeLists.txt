cmake_minimum_required(VERSION 3.8)
project(armor_test)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(armor_core REQUIRED)
find_package(OpenCV REQUIRED)

add_executable(test_img src/test_img.cpp)
ament_target_dependencies(test_img
  rclcpp
  cv_bridge
  sensor_msgs
  armor_core
  OpenCV
)

install(TARGETS
  test_img
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()

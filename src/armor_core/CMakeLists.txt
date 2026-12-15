cmake_minimum_required(VERSION 3.8)
project(armor_core)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(OpenCV REQUIRED)

add_library(armor_det_lib
  src/detector.cpp
)
target_include_directories(armor_det_lib PUBLIC
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
  "$<INSTALL_INTERFACE:include/${PROJECT_NAME}>")
ament_target_dependencies(armor_det_lib
  rclcpp
  OpenCV
)

add_executable(offline_demo
  src/offline_demo.cpp
)
target_link_libraries(offline_demo armor_det_lib)
ament_target_dependencies(offline_demo
  rclcpp
  OpenCV
)

install(TARGETS
  armor_det_lib
  offline_demo
  EXPORT export_${PROJECT_NAME}
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib
  RUNTIME DESTINATION lib/${PROJECT_NAME}
  INCLUDES DESTINATION include
)

install(DIRECTORY
  include/
  DESTINATION include
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()
endif()

ament_export_targets(export_${PROJECT_NAME})
ament_export_dependencies(rclcpp OpenCV)
ament_package()

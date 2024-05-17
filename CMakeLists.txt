cmake_minimum_required(VERSION 3.8)
project(moos_bridge)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(MOOS REQUIRED)
include_directories($(MOOS_INCLUDE_DIRS))
link_directories($(MOOS_LIBRARY_DIRS))
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

include_directories(include)
add_executable(bridge src/Bridge.cpp)
ament_target_dependencies(bridge rclcpp std_msgs)

install(TARGETS
  bridge
  DESTINATION lib/${PROJECT_NAME})

ament_package()

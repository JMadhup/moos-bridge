cmake_minimum_required(VERSION 3.8)
project(moos_bridge)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(MOOS REQUIRED)
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(Boost REQUIRED COMPONENTS thread)


include_directories(
  include
  ${MOOS_INCLUDE_DIRS}
  ${rclcpp_INCLUDE_DIRS}
  ${Boost_INCLUDE_DIRS}
  ${std_msgs_INCLUDE_DIRS}
  )
link_directories(${MOOS_LIBRARY_DIRS})

# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

add_executable(bridge 
src/MOOSNode.cpp
src/Bridge.cpp)

add_executable(counter
  src/counter.cpp
  )

ament_target_dependencies(bridge rclcpp std_msgs)
ament_target_dependencies(counter rclcpp std_msgs)

target_link_libraries(bridge
  ${rclcpp_LIBRARIES}
  ${std_msgs_LIBRARIES}
  ${Boost_LIBRARIES}
  ${MOOS_LIBRARIES}
)
install(DIRECTORY
  launch
  config
  DESTINATION share/${PROJECT_NAME}/
)
install(TARGETS
  bridge
  counter
  DESTINATION lib/${PROJECT_NAME})

ament_package()

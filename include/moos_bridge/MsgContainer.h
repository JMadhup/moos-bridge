#ifndef _MSG_CONTAINER_H_ 
#define _MSG_CONTAINER_H_

#include "rclcpp/rclcpp.hpp"
#include <string.h>

using namespace std;

class MsgContainer{
public:
    // from MOOS to ROS
    MsgContainer(rclcpp::PublisherBase::SharedPtr new_pub, std::string new_moosName, std::string new_rosName, std::string new_moosType, std::string new_rosType)
    : pub(new_pub), moosName(new_moosName), rosName(new_rosName), moosType(new_moosType), rosType(new_rosType) {}

    // from ROS to MOOS
    MsgContainer(rclcpp::SubscriptionBase::SharedPtr new_sub, std::string new_moosName, std::string new_rosName)
    : sub(new_sub), moosName(new_moosName), rosName(new_rosName) {}

    rclcpp::PublisherBase::SharedPtr pub;
    rclcpp::SubscriptionBase::SharedPtr sub;

    std::string moosName;
    std::string rosName;
    std::string moosType;
    std::string rosType;
};


#endif

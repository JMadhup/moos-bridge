#include "rclcpp/rclcpp.hpp"

// Standard Library Headers
#include <sstream>
#include <iostream>
#include <fstream>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <vector>
//#include <map>
#include <string>

// MOOS Includes
#include <MOOS/libMOOS/App/MOOSApp.h>
#include <moos_bridge/MOOSNode.h>
#include <moos_bridge/MsgContainer.h>

// BOOST Includes
#include <boost/thread.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>

// RapidXML Parser
#include "rapidxml/rapidxml.hpp"
#include "rapidxml/rapidxml_print.hpp"

// ROS TYPES
// Note: Add includes here to handle new data type conversion
#include "std_msgs/msg/int32.hpp"
#include "std_msgs/msg/int64.hpp"
#include "std_msgs/msg/float32.hpp"
#include "std_msgs/msg/float64.hpp"
#include "std_msgs/msg/string.hpp"

#define FAIL 1
#define SUCCESS 0

//Declare namespaces in use
using namespace rapidxml;
using namespace std;

vector<MsgContainer> subVec;

/*
 * MOOS to ROS Interface
 */
MOOSNode MOOSApp;
void MOOSInit(const char * sMissionFile){
     const char * sMOOSName = "MOOS_ROS_BRIDGE";

     MOOSApp.Run(sMOOSName, sMissionFile);
}

/*
 * ROS to MOOS Interface
 */

/*
//Might have to use this in the future with a boost::bind call during subscribe time.
//http://ros-users.122217.n3.nabble.com/How-to-identify-the-subscriber-or-the-topic-name-related-to-a-callback-td2391327.html
//http://mirror.umd.edu/roswiki/ROS%282f%29TCPROS.html
//http://answers.ros.org/question/9590/how-to-bind-a-callback-to-include-a-messageevent/
//
//Instead, using ros::TransportHints().unreliable()); to force other nodes to transmit "topic" as well
//
template <class T, class C>
void callBack(const ros::MessageEvent<T const>& event, const std::string &topic){
ros::M_string header = event.getConnectionHeader();

ros::M_string::iterator it2;

// show content:
int count = 0;
for ( it2=header.begin() ; it2 != header.end(); it2++ ) {
cout << count << ": " << (*it2).first << " => " << (*it2).second << endl;
count++;
}

vector<MsgContainer>::iterator it;
for ( it = subVec.begin() ; it < subVec.end() ; it++ ){
size_t found = topic.find(it->rosName);
if(found!=string::npos){
const C & msg = event.getMessage();
MOOSApp.toMOOS(it->moosName,msg->data);
}
}
}
*/

template <class T>
void callBack(const typename T::SharedPtr msg){
     //auto header = event->get_connection_header();
     auto topic = msg->get_topic_name();

     // show header content:
     // Uncomment this code and check that the "topic" is actually
     // being transmitted. the .unreliable() code forces the "topic"
     // to be transmitted in ROS Fuerte
     /*
       ros::M_string::iterator it2;
       int count = 0;
       for ( it2=header.begin() ; it2 != header.end(); it2++ ) {
       cout << count << ": " << (*it2).first << " => " << (*it2).second << endl;
       count++;
       }
     */

     vector<MsgContainer>::iterator it;
     for ( it = subVec.begin() ; it < subVec.end() ; it++ ){
	  size_t found = topic.find(it->rosName);
	  if(found!=string::npos){
	       //const auto& msg = event->getMessage();
	       MOOSApp.toMOOS(it->moosName,msg->data);
	  }
     }
}


template <class T>
void binaryStringCallBack(const typename T::SharedPtr msg){
     //auto header = event.getConnectionHeader();
     auto topic = msg->get_topic_name();
     //vector<MsgContainer>::iterator it;
     for (auto it = subVec.begin() ; it < subVec.end() ; it++ ){
          size_t found = topic.find(it->rosName);
          if(found!=string::npos){
               //const C & msg = event.getMessage();
               MOOSApp.toMOOSBinaryString(it->moosName,msg->data);
          }
     }
}


/*
 * Parse the XML file to search for Publishers and Subscribers
 * Create ROS Publishers and Subscribers
 * Also create vectors to hold pointers to publishers and subscribers
 */
int CreateROSPubSub(xml_node<> *node, vector<MsgContainer> *pubVec, vector<MsgContainer> *subVec, rclcpp::Node::SharedPtr& n){

     // MOOS Publishers to ROS Subscribers
     if(strcmp(node->first_node("direction")->value(),"toROS") == SUCCESS){

	  if(strcmp(node->first_node("rostype")->value(),"std_msgs/Int32") == SUCCESS){

	       pubVec->push_back(MsgContainer(n->create_publisher<std_msgs::msg::Int32>(node->first_node("rosname")->value(),1000),
					      node->first_node("moosname")->value(),
					      node->first_node("rosname")->value(),
					      node->first_node("moostype")->value(),
					      node->first_node("rostype")->value()));
	  }
      else if(strcmp(node->first_node("rostype")->value(),"std_msgs/Int64") == SUCCESS){
	       pubVec->push_back(MsgContainer(n->create_publisher<std_msgs::msg::Int64>(node->first_node("rosname")->value(),1000),
					      node->first_node("moosname")->value(),
					      node->first_node("rosname")->value(),
					      node->first_node("moostype")->value(),
					      node->first_node("rostype")->value()));
	  }
      else if(strcmp(node->first_node("rostype")->value(),"std_msgs/String") == SUCCESS){
	       pubVec->push_back(MsgContainer(n->create_publisher<std_msgs::msg::String>(node->first_node("rosname")->value(),1000),
					      node->first_node("moosname")->value(),
					      node->first_node("rosname")->value(),
					      node->first_node("moostype")->value(),
					      node->first_node("rostype")->value()));
	  }
      else if(strcmp(node->first_node("rostype")->value(),"std_msgs/Float32") == SUCCESS){
	       pubVec->push_back(MsgContainer(n->create_publisher<std_msgs::msg::Float32>(node->first_node("rosname")->value(),1000),
					      node->first_node("moosname")->value(),
					      node->first_node("rosname")->value(),
					      node->first_node("moostype")->value(),
					      node->first_node("rostype")->value()));
	  }
      else if(strcmp(node->first_node("rostype")->value(),"std_msgs/Float64") == SUCCESS){
	       pubVec->push_back(MsgContainer(n->create_publisher<std_msgs::msg::Float64>(node->first_node("rosname")->value(),1000),
					      node->first_node("moosname")->value(),
					      node->first_node("rosname")->value(),
					      node->first_node("moostype")->value(),
					      node->first_node("rostype")->value()));
	  }
      else{
	       RCLCPP_INFO(n->get_logger(), "ERROR PARSING XML CONFIG FILE\n");
	       return FAIL;
	  }

	  // ROS Publishers to MOOS Subscribers
	  // In the current release of ROS, the "topic" name is not required to be transmitted with the data, this makes it difficult
	  // for us to decode which message is from where in the callback.  So we force the "topic" name to be transmitted
	  // by setting the comm links to be unreliable. However, this could change in future versions of ROS, need to
	  // keep an eye on this functionality.
     }
     else if (strcmp(node->first_node("direction")->value(), "toMOOS") == SUCCESS) {
        if (strcmp(node->first_node("rostype")->value(), "std_msgs/Int32") == 0) {
            subVec->push_back(MsgContainer(n->create_subscription<std_msgs::msg::Int32>(
                node->first_node("rosname")->value(), 1000, callBack),
                node->first_node("moosname")->value(), node->first_node("rosname")->value()));
        } else if (strcmp(node->first_node("rostype")->value(), "std_msgs/Int64") == SUCCESS) {
            subVec->push_back(MsgContainer(n->create_subscription<std_msgs::msg::Int64>(
                node->first_node("rosname")->value(), std::bind(callBack<std_msgs::msg::Int64>, std::placeholders::_1), rmw_qos_profile_default),
                node->first_node("moosname")->value(), node->first_node("rosname")->value()));
        } else if (strcmp(node->first_node("rostype")->value(), "std_msgs/Float32") == SUCCESS) {
            subVec->push_back(MsgContainer(n->create_subscription<std_msgs::msg::Float32>(
                node->first_node("rosname")->value(), std::bind(callBack<std_msgs::msg::Float32>, std::placeholders::_1), rmw_qos_profile_default),
                node->first_node("moosname")->value(), node->first_node("rosname")->value()));
        } else if (strcmp(node->first_node("rostype")->value(), "std_msgs/Float64") == SUCCESS) {
            subVec->push_back(MsgContainer(n->create_subscription<std_msgs::msg::Float64>(
                node->first_node("rosname")->value(), std::bind(callBack<std_msgs::msg::Float64>, std::placeholders::_1), rmw_qos_profile_default),
                node->first_node("moosname")->value(), node->first_node("rosname")->value()));
        } else if (strcmp(node->first_node("rostype")->value(), "std_msgs/String") == SUCCESS) {
            subVec->push_back(MsgContainer(n->create_subscription<std_msgs::msg::String>(
                node->first_node("rosname")->value(), std::bind(callBack<std_msgs::msg::String>, std::placeholders::_1), rmw_qos_profile_default),
                node->first_node("moosname")->value(), node->first_node("rosname")->value()));
        } else if (strcmp(node->first_node("rostype")->value(), "std_msgs/String/Binary") == SUCCESS) {
            // Binary-string support
            subVec->push_back(MsgContainer(n->create_subscription<std_msgs::msg::String>(
                node->first_node("rosname")->value(), std::bind(binaryStringCallBack<std_msgs::msg::String>, std::placeholders::_1), rmw_qos_profile_default),
                node->first_node("moosname")->value(), node->first_node("rosname")->value()));
        } else {
            RCLCPP_INFO(n->get_logger(), "ERROR PARSING XML CONFIG FILE\n");
            return FAIL;
	  }
     }

     return SUCCESS;
}

int main(int argc, char **argv)
{
     if(argc < 3){
          //RCLCPP_INFO("Invalid number of parameters\n\n");
          //RCLCPP_INFO("argc is %d, but it should be at least 3.\n", argc);
          //RCLCPP_INFO("Usage:\n\trosrun moosros Bridge <moosrosconfig.xml> <mission.moos>");
          return 0;
     }

     //Initialize ROS Communications
     rclcpp::init(argc, argv);
     auto n = std::make_shared<rclcpp::Node>("MOOS_ROS_Bridge");

     //Read in complete XML Document
     string str,strTotal;
     ifstream in;

     //Check for existence of config files
     struct stat stFileInfo;
     int intStat;
     intStat = stat(argv[1],&stFileInfo);
     if(intStat != 0) {
          //RCLCPP_INFO("\n******\nCONFIG FILE MISSING\n%s does not exist!\n******\n",argv[1]);
          return 0;
     }

     //Open file and read the entire file into the strTotal buffer
     in.open(argv[1]);
     getline(in,str);

     while ( in ) {
          strTotal += str;
          getline(in,str);
     }

     //Convert C++ string to char*
     char * xmlDoc = new char [strTotal.size()+1];
     strcpy (xmlDoc, strTotal.c_str());

     //Parse XML Document
     xml_document<> doc;    // character type defaults to char
     doc.parse<0>(xmlDoc);    // 0 means default parse flags

     vector<MsgContainer> pubVec;

     //Get First Topic/Message
     xml_node<> *node = doc.first_node()->first_node();

     if(CreateROSPubSub(node,&pubVec,&subVec,&n) == FAIL)
          return 0;

     //Process all Topics/Messages
     while( (node = node->next_sibling()) != 0 )
          if(CreateROSPubSub(node,&pubVec,&subVec,&n) == FAIL)
               return 0;

     //ros::Rate loop_rate(10);

     //Kick off the MOOS Loop in a separate thread
     //before entering the ROS Loop
     MOOSApp.AssignPublisher(&pubVec);
     boost::thread MOOSThread(MOOSInit, argv[2]);

     //int count = 0;
     //while (ros::ok())
     //{
       //   ros::spinOnce();
         // loop_rate.sleep();
          //++count;
     //}

     rclcpp::spin(n);

     return 0;
}
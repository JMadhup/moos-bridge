# moos-ros-bridge

A communication bridge between the MOOS and ROS2 humble publish-and-subscribe
middleware systems.

## Build Instructions

### Install Dependencies

First, install MOOS as normal. Then, install some extra dependencies from your
package manager:

    $ sudo apt-get install librapidxml-dev

## Build in a colcon workspace

1. Setup a ROS2 colcon workspace, if you don't have one already:

        $ source /opt/ros/humble/setup.bashsh
        $ mkdir -p ~/colcon_ws/src && cd ~/colcon_ws/
        $ colcon build

2. Clone this repo into into `~/catkin_ws/src`:

        $ cd ~/colcon_ws/src
        $ git clone https://github.com/JMadhup/moos-bridge.git

3. Build it:

        $ cd ~/colcon_ws
        $ colcon build
        $ source install/setup.bash

# Run an Example

Start the MOOS Database

    $ MOOSDB

In a different terminal, run a launch file that will start the "Bridge" ROS2
node as well as a ROS2 node that increments a counter in the ROS topic,
"CounterFromROS," with data type, `std_msgs::msg::Int32`. Note that the Bridge ROS2
node requires both a `.moos` file (`bridge.moos`), so that it can connect to
the appropriate MOOS database, and an XML file (`counters.xml`), so that the
Bridge can translate between ROS2 and MOOS data types.

    $ ros2 launch moos_bridge bridge.launch.py

In a new terminal, use `uMS` to observe the "CounterFromROS" topic being
updated in MOOS:

    $ uMS

Make sure HostName is `LOCALHOST` and Port is `9000`. Click on "Connect." You
should see the CounterFromROS variable incrementing.

At this point, the Bridge is also looking for changes in the "CounterFromMOOS"
variable in the MOOS community. Let's monitor the variable in ROS as we change
it using uMS. Open a new terminal and run the `ros2 topic echo` command:

    $ ros2 topic echo /CounterFromMOOS

In the uMS window, CTRL+RightClick on an empty row. Enter the variable name:
CounterFromMOOS. Choose NUMERIC. Enter value: 42. You should see the rostopic
echo program print out the following:

    data: 42

---

## Bridge Configuration

The Bridge is configured using an XML file that specifies the names of ROS and
MOOS topics and the associated data types. Look at
`moos-ros-bridge/config/counters.xml` and
`moos-ros-bridge/config/moosrosconfig.xml` for examples. In the XML file, each
message consists of the following members:

`moosname` - the name of the moos variable

`rosname` - the name of the ros topic

`moostype` - the type of the moos variable

`rostype` - the type of the ros topic

`direction` - the direction of the data over the bridge (either toMOOS or toROS).
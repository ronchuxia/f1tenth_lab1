# Lab 1: Intro to ROS 2

## Written Questions

### Q1: During this assignment, you've probably ran these two following commands at some point: ```source /opt/ros/foxy/setup.bash``` and ```source install/local_setup.bash```. Functionally what is the difference between the two?

Answer: 

`source /opt/ros/foxy/setup.bash` tells the terminal how to find the ROS2 packages that we installed using `rosdep`. 

`source install/local_setup.bash` tells the terminal how to find the package we wrote and built using `colcon build`.

### Q2: What does the ```queue_size``` argument control when creating a subscriber or a publisher? How does different ```queue_size``` affect how messages are handled?

Answer: 

It controls the history depth, which is how many messages are stored in the buffer before old messages are thrown away to make room for new messages.

If the `queue_size` is small, and publisher publishes faster than subscriber consumes, the queue will become full and new messages will overwrite old ones.

### Q3: Do you have to call ```colcon build``` again after you've changed a launch file in your package? (Hint: consider two cases: calling ```ros2 launch``` in the directory where the launch file is, and calling it when the launch file is installed with the package.)

Answer: 

For `ros2 launch src/lab1_pkg/launch/lab1_launch.py`, we don't need to call `colcon build` again. Because the files we run are read directly from the source code.

For `ros2 launch lab1_pkg lab1_launch.py`, we need to call `colcon build` again. Because the files we run are read from the `install` folder.
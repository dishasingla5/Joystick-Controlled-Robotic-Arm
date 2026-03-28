#  Real-time joystick-based multi-DOF control system

##  Overview

This project implements a robotic arm controlled using dual joysticks and an Arduino with PCA9685 PWM driver.

##  Features

* Dual joystick control
* Deadzone filtering for stability
* Supports both positional and continuous servos
* Smooth and stable motion control

##  Hardware Used

* Arduino (Uno/Nano)
* PCA9685 PWM Driver
* Servo Motors (Positional + Continuous)
* Joystick Module
* External 5V Power Supply

##  Working

* Joystick inputs are read via analog pins
* Signals are mapped to servo PWM values
* Deadzone prevents unwanted jitter
* PCA9685 controls multiple servos efficiently

##  Future Improvements

* Add inverse kinematics
* ROS2 integration
* Wireless control

##  Author

Disha Singla

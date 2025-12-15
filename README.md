# Smart Obstacle Avoidance Rover using ESP32

## Description
A smart obstacle avoidance rover built using ESP32, ultrasonic sensor, servo motor, and motor driver. The rover moves forward autonomously and detects obstacles in its path. When an obstacle is detected, it scans the left and right directions using a servo-mounted ultrasonic sensor and chooses the safest direction to navigate.

## Components Used
- ESP32
- 4 DC Motors
- Motor Driver (L298N / L293D)
- Ultrasonic Sensor (HC-SR04)
- Servo Motor
- Battery Pack

## Working Principle
- Rover moves forward continuously.
- On detecting an obstacle, it stops and scans left and right.
- The rover moves backward and turns towards the direction with more free space.
- This process repeats to avoid obstacles intelligently.

## Author
Abhishek

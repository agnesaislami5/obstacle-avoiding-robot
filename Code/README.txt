PROJECT: Autonomous Robot – Line Following, Obstacle Avoidance and Object Handling

DESCRIPTION
This project involves the development of an autonomous robot capable of following a line, detecting and avoiding obstacles, and picking up and releasing objects. The system uses Arduino boards to control the robot's movement, sensors, motors, and gripper mechanism.

PROJECT COMPONENTS

- Arduino boards
- IR line-following sensors
- Ultrasonic sensor
- DC motors and motor driver
- Servo motor (gripper)
- Encoders
- Vertical lifting mechanism
- KY-038 sound sensor
- 16x2 LCD display

PROJECT STRUCTURE

obstacle_avoiding_robot/
│
├── code/
│   ├── arduino1.ino
│   ├── arduino2.ino
│   └── README.txt
│
├── images/
│   └── Project photos
│
└── Report.docx

HOW IT WORKS
The main Arduino controls the robot's movement using IR sensors and detects obstacles with an ultrasonic sensor. Encoders assist with movement control, while the servo motor and vertical motor operate the object-handling mechanism.

The second Arduino reads sound sensor values and displays the corresponding scaled noise level on the LCD.

NOTE
Both Arduino programs should be uploaded to their respective boards. Check the wiring and pin connections before powering the system.

Developed as an academic engineering project.

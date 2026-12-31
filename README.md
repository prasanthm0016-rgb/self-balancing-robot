# 🤖 Self-Balancing Robot 1.0

### Arduino UNO | MPU6050 | L298N | PID Control

## 📌 Project Overview

Self-Balancing Robot 1.0 is a two-wheeled autonomous robot designed to maintain its upright position without external support.

The robot uses an Arduino UNO as its main controller and an MPU6050 motion sensor to continuously measure its tilt angle. Based on the sensor readings, a PID (Proportional-Integral-Derivative) control algorithm calculates the required motor response to maintain balance.

The L298N motor driver controls two DC BO motors, allowing the robot to move forward or backward to correct its position.

**The project was successfully implemented and tested, demonstrating the ability to balance independently on two wheels.**

## 🎯 Project Objectives

- Develop a two-wheeled self-balancing robot.
- Understand the working principle of gyroscope and accelerometer sensors.
- Implement PID control for real-time balancing.
- Establish communication between Arduino and MPU6050 using I2C.
- Control DC motors using the L298N motor driver.
- Understand practical applications of embedded systems and control engineering.

## 🔩 Hardware Components

| S.No | Component | Purpose |
|---|---|---|
| 1 | Arduino UNO SMD | Main microcontroller |
| 2 | MPU6050 | Gyroscope and accelerometer |
| 3 | L298N | Dual H-bridge motor driver |
| 4 | 2 × BO Motors | Robot movement |
| 5 | 2 × 3.7V Li-ion Batteries | Power supply |
| 6 | Robot chassis | Mechanical structure |
| 7 | Connecting wires | Electrical connections |
| 8 | Power switch | Power control |

## 💻 Software and Libraries

**Development Environment:** Arduino IDE

The following libraries were used:

| Library | Application |
|---|---|
| `Wire.h` | I2C communication |
| `I2Cdev.h` | MPU6050 communication support |
| `MPU6050_6Axis_MotionApps20.h` | Motion processing and DMP |
| `PID_v1.h` | PID control algorithm |
| `LMotorController.h` | Motor control support |

## ⚙️ Pin Configuration

### Arduino UNO to L298N

| Arduino Pin | L298N Pin |
|---|---|
| D7 | IN1 |
| D6 | IN2 |
| D5 | IN3 |
| D4 | IN4 |
| D11 | ENA |
| D10 | ENB |

### Arduino UNO to MPU6050

| Arduino Pin | MPU6050 Pin |
|---|---|
| SDA | SDA |
| SCL | SCL |
| 5V | VCC |
| GND | GND |

## 🧠 Working Principle

The robot operates using a closed-loop feedback control system.

**1. Motion Detection**

The MPU6050 sensor measures angular movement using its built-in gyroscope and accelerometer.

**2. Angle Calculation**

The sensor data is processed using the MPU6050 Digital Motion Processor (DMP) to obtain the robot's orientation.

**3. PID Calculation**

The Arduino compares the measured tilt angle with the desired balancing angle.

The PID controller calculates the correction required to maintain balance.

**4. Motor Control**

The calculated PID output is sent to the L298N motor driver, which controls the direction and speed of both motors.

**5. Continuous Feedback**

The process continuously repeats, allowing the robot to correct its position and maintain an upright posture.

## 📐 PID Control Algorithm

The robot uses a PID controller to minimize the difference between the desired angle and actual measured angle.

The PID equation is:

`Output = Kp × Error + Ki × ∫Error dt + Kd × d(Error)/dt`

Where:

- **Kp:** Proportional gain.
- **Ki:** Integral gain.
- **Kd:** Derivative gain.
- **Error:** Difference between the desired and actual tilt angles.

The PID controller adjusts motor responses based on the robot's tilt, helping it maintain stability.

## 🔄 Project Implementation

The project was developed through the following stages:

1. Studied the working principles of the MPU6050 sensor.
2. Interfaced the MPU6050 with Arduino UNO.
3. Tested gyroscope and accelerometer readings.
4. Integrated the L298N motor driver.
5. Connected and tested both BO motors.
6. Implemented the PID control algorithm.
7. Integrated the sensor, controller and motor driver.
8. Tested and adjusted the balancing behaviour.
9. Successfully demonstrated the self-balancing operation.

## ✅ Project Results

The completed robot successfully demonstrated:

- Independent balancing on two wheels.
- Real-time tilt detection using MPU6050.
- Automatic motor correction based on tilt.
- PID-based feedback control.
- Integration of embedded hardware and mechanical components.

## 📚 Skills and Concepts Learned

Through this project, I gained practical experience in:

- Embedded Systems
- Arduino Programming
- C/C++ Fundamentals
- Sensor Interfacing
- I2C Communication Protocol
- PID Control Systems
- Motor Driver Interfacing
- Gyroscope and Accelerometer
- Hardware Integration and Testing
- Troubleshooting and Debugging

## 🚀 Future Improvements

The project can be further improved by introducing:

- ESP32-based wireless control.
- OLED display for real-time sensor monitoring.
- Bluetooth or Wi-Fi connectivity.
- Improved mechanical chassis.
- Advanced PID tuning and sensor filtering.
- Battery voltage monitoring.

## 👨‍💻 Project Information

**Project Name:** Self-Balancing Robot 1.0

**Controller:** Arduino UNO SMD

**Sensor:** MPU6050

**Motor Driver:** L298N

**Control Algorithm:** PID

**Programming Language:** C/C++

**Development Platform:** Arduino IDE

**Project Status:** Successfully Completed ✅

---

### Author

**Prasanth M**

Electronics and Communication Engineering (ECE)

### Keywords

`Arduino` `Self-Balancing-Robot` `MPU6050` `PID-Control` `Embedded-Systems` `Robotics` `L298N` `I2C` `ECE` `C++`

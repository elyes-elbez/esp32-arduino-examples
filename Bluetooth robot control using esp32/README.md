# Bluetooth Robot Control (ESP32) – Master-Slave Setup

## Overview
This project allows you to **control a robot** using two ESP32 boards communicating over **Bluetooth via MAC address**.  

- **Master ESP32**: receives commands from the slave ESP32  
- **Slave ESP32**: connected to buttons; when a button is pressed, the command is sent to the master, which moves the robot accordingly  

Commands include: **Forward, Backward, Left, Right**, controlling the motors on the robot.

## Hardware
- 2x ESP32 boards
- 4 DC motors + motor driver (L298N / TB6612)
- Wheels + chassis
- Push buttons (connected to slave ESP32)
- Battery pack for robot and boards


## Code
- `master_robot.ino` – ESP32 connected to motors, receives Bluetooth commands
- `slave_buttons.ino` – ESP32 with buttons, sends commands to master via MAC address using **BluetoothSerial**

## Usage
1. Upload `master_robot.ino` to the robot ESP32
2. Upload `slave_buttons.ino` to the controller ESP32
3. Ensure the MAC address of the master ESP32 is correctly set in the slave code
4. Power both boards
5. Press buttons on the slave to move the robot in the desired direction

## Notes
- Adjust motor PWM in master code to control speed  
- Make sure the battery voltage matches the motor driver and motors  
- Can be expanded to include sensors for autonomous obstacle avoidance  
- Ensure both ESP32 boards are paired and within Bluetooth range

# Flag Game with Servomotors

## Overview
A simple **mechanical game** using **servomotors** to move flags based random sequences.

## Hardware
- ESP32 or Arduino board
- 4 Servomotors
- Push button for input
- Power source (battery or USB)


## Code
- Moves servo arms to simulate flag movement
- Can be triggered manually or automatically in sequences
- Demonstrates PWM control of multiple servos

## Usage
1. Connect servos and buttons to the correct pins
2. Upload code
3. Press buttons to move the flags, or start automatic sequence
4. Adjust servo limits and speed in code if needed

## Notes
- Ensure servos are powered properly (do not overload ESP32 5V pin)
- Use `Servo.h` library for PWM control

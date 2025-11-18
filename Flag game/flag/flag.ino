#include <Servo.h>

// Define the servo motors
Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;
Servo doorServo;

// Define the limit switches
const int switchPins[] = {2, 4, 7, 8, 12};
const int servoPins[] = {3, 5, 6, 9, 10};

// Define game state variables
bool gameStarted = false;
bool servoMoving = false;
unsigned long lastMoveTime = 0;
int currentServoIndex = 0;

void setup() {
  // Initialize servo motors
  servo1.attach(servoPins[0]);
  servo2.attach(servoPins[1]);
  servo3.attach(servoPins[2]);
  servo4.attach(servoPins[3]);
  doorServo.attach(servoPins[4]);

  // Initialize limit switches as inputs
  for (int i = 0; i < 5; i++) {
    pinMode(switchPins[i], INPUT_PULLUP);
  }
}

void loop() {
  if (!gameStarted)
  {
      servo1.write(0); 
      servo2.write(0);
      servo3.write(0);
      servo4.write(0);    
      doorServo.write(0);
  }
  if (!gameStarted && digitalRead(switchPins[4]) == HIGH) {
    // Start the game when the fifth limit switch is pressed
    gameStarted = true;
    doorServo.write(0);
    delay(500);  // debounce
  }

  if (gameStarted) {
    if(millis() - lastMoveTime >= 8000)
    {
      gameStarted = false;
    }
    if (!servoMoving /*&& millis() - lastMoveTime >= 8000*/) {
      moveNextServo();
      lastMoveTime = millis();
    }   
    if (digitalRead(switchPins[currentServoIndex]) == HIGH) {
      servoMoving = false;
      currentServoIndex++;
      if (currentServoIndex == 4) { 
        openDoor();
        gameStarted = false;
        currentServoIndex = 0;
        delay(5000);  
      }
    }
  }
}

void moveNextServo() {
  servoMoving = true;
  switch (currentServoIndex) {
    case 0:
      servo1.write(90); 
      servo2.write(0);
      servo3.write(0);
      servo4.write(0); 
      break;
    case 1:
      servo1.write(0); 
      servo2.write(90);
      servo3.write(0);
      servo4.write(0);  
      break;
    case 2:
      servo1.write(0); 
      servo2.write(0);
      servo3.write(90);
      servo4.write(0);  
      break;
    case 3:
      servo1.write(0); 
      servo2.write(0);
      servo3.write(0);
      servo4.write(90);  
      break;
  }
  delay(500);  
}

void openDoor() {
  doorServo.write(90);  // Open the door
  delay(20000);  // Wait for the door to open
}

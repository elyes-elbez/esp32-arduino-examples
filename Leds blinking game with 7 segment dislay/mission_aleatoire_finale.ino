// Segment pins a to g
const int segPins[6] = {2, 3, 4, 5, 6, 7 };

// Buttons and LEDs
const int startButton = 8;
const int inputButtons[3] = {9, 10, 11}; // Buttons for 1, 2, 3
const int greenLED =12;
const int redLED = 13;

// Game variables
int sequence[4];
int inputIndex = 0;
bool waitingForInput = false;
const int sequenceLength = 4;

// Segment patterns for digits 1, 2, 3 (common cathode)
const byte digits[3][7] = {
  {0, 1, 1, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 1}, // 2
    {1, 1, 1, 1, 0, 1}  // 3
};
const int sequenceList[10][4] = {
  {1, 2, 1, 3},
  {1, 3, 2, 1},
  {2, 1, 3, 2},
  {2, 3, 1, 2},
  {3, 1, 2, 3},
  {3, 2, 1, 3},
  {1, 2, 3, 2},
  {2, 1, 2, 3},
  {3, 1, 3, 2},
  {2, 3, 2, 1}
};
const int totalSequences = 10;

void clearDisplay() {
  for (int i = 0; i < 7; i++) {
    digitalWrite(segPins[i], LOW);
  }
}

void displayDigit(int n) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(segPins[i], digits[n - 1][i]);
  }
}
void showSequence() {
  for (int i = 0; i < sequenceLength; i++) {
    displayDigit(sequence[i]);
    delay(1000);
    clearDisplay();
    delay(500);
  }
}
void setup() {
  pinMode(startButton, INPUT);
  for (int i = 0; i < 3; i++) pinMode(inputButtons[i], INPUT);
  
  // put your setup code here, to run once:
  for (int i = 0; i < 6; i++) pinMode(segPins[i], OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  digitalWrite(greenLED, HIGH);
  digitalWrite(redLED, HIGH);
}
void generateSequence() {
  int index = random(0, totalSequences);
  for (int i = 0; i < sequenceLength; i++) {
    sequence[i] = sequenceList[index][i];
    Serial.print(sequence[i]);
  }
}


void loop() {
  //
  if (!waitingForInput && digitalRead(startButton) == HIGH) {
    generateSequence();
    showSequence();
    waitingForInput = true;
    inputIndex = 0;
  }
  // Handle user input
  if (waitingForInput) {
    for (int i = 0; i < 3; i++) {
      if (digitalRead(inputButtons[i]) == HIGH) {
        delay(200); // Debounce
        int userValue = i + 1;

     

        if (userValue == sequence[inputIndex]) {
          // Correct step
          digitalWrite(greenLED, LOW);
          delay(400);
          digitalWrite(greenLED, HIGH);
          inputIndex++;

          // Game finished correctly
          if (inputIndex == sequenceLength) {
            waitingForInput = false;
          }
        } else {
          // Incorrect input
          digitalWrite(redLED, LOW);
          delay(1000);
          digitalWrite(redLED, HIGH);
          waitingForInput = false;
        }

        break; // Exit loop to avoid multiple detections
      }
    }
  }
  
}

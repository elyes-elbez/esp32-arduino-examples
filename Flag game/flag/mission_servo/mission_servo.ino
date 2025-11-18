#include <Servo.h>

// Define the servo motors
Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;
Servo doorServo;

//  Define the limit switches
const int switchPins[] = {2, 4, 7, 8, 12};
const int servoPins[] = {3, 5, 6, 9, 10};
int it,waket,choix,count=0 ;
int difference=0;
int waket_tawa=0;
int last_random=20;

void setup() {
  Serial.begin(115200);
  // put your setup code here, to run once:
  servo1.attach(servoPins[0]);
  servo2.attach(servoPins[1]);
  servo3.attach(servoPins[2]);
  servo4.attach(servoPins[3]);
  doorServo.attach(servoPins[4]);
for (int i = 0; i < 5; i++) {
    pinMode(switchPins[i], INPUT);
  }
   randomSeed(analogRead(0));
}

void loop() {
      
  Serial.print(digitalRead(switchPins[0]));
  Serial.print(digitalRead(switchPins[1]));
  Serial.print(digitalRead(switchPins[2]));
  Serial.print(digitalRead(switchPins[3]));
  Serial.println(digitalRead(switchPins[4]));
  // put your main code here, to run repeatedly:
  while (digitalRead(switchPins[4])==0){
     servo1.write(0); 
     servo2.write(0);
     servo3.write(0);
     servo4.write(0);    
     doorServo.write(0);
    }
  while (count!=4)
    { while(last_random==choix)
     {choix= random(4);}
      
      last_random=choix;
     
      
     
      waket_tawa=waket;
      
     //Serial.println("oussama");
      while ( it==0 )
      { waket=millis();
   
      
      
      
      moveNextServo();
      if (millis()-waket_tawa>8000){
        it=1;
      }
      
      
      if  ((digitalRead(switchPins[choix])==1) && it==0){
        count=count+1;
        it=1;
        delay(200);
        
        
        Serial.println("cbon");
        Serial.println(waket);
        }
      
      
      }
      it=0;
      }
    doorServo.write(90);  // Open the door
  delay(20000);  // Wait for the door to open 
   count=0;
    }
    
void moveNextServo() {
  switch (choix) {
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
  delay(20);  
}

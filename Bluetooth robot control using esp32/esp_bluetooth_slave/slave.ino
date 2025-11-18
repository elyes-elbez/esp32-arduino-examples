
#include <BluetoothSerial.h>
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif
BluetoothSerial SerialBT;
int pin1=12;
int pin2=14;
int pin3=27;
int pin4=26;
int ENA=13;
int ENB=25;


void setup() {
    Serial.begin(115200);
    SerialBT.begin("SlaveESP32");
    Serial.println("The device started, now you can pair it with bluetooth!");
    delay(1000);
    pinMode(pin1,OUTPUT);  
    pinMode(pin2,OUTPUT); 
    pinMode(pin3,OUTPUT); 
    pinMode(pin4,OUTPUT); 
    pinMode(ENA,OUTPUT);
    pinMode(ENB,OUTPUT); 
    }
void FWD(){
digitalWrite(pin1,LOW);
digitalWrite(pin2,HIGH);
digitalWrite(pin3,HIGH);
digitalWrite(pin4,LOW);
analogWrite(ENA,80);
analogWrite(ENB,140);
}
void BWD(){
digitalWrite(pin1,HIGH);
digitalWrite(pin2,LOW);
digitalWrite(pin3,LOW);
digitalWrite(pin4,HIGH);
analogWrite(ENA,80);
analogWrite(ENB,140);
}
void RIGHT(){
digitalWrite(pin1,LOW);
digitalWrite(pin2,HIGH);
digitalWrite(pin3,LOW);
digitalWrite(pin4,HIGH);
analogWrite(ENA,80);
analogWrite(ENB,140);
}
void LEFT(){
digitalWrite(pin1,HIGH);
digitalWrite(pin2,LOW);
digitalWrite(pin3,HIGH);
digitalWrite(pin4,LOW);
analogWrite(ENA,80);
analogWrite(ENB,140);
}
void STOP(){
digitalWrite(pin1,LOW);
digitalWrite(pin2,LOW);
digitalWrite(pin3,LOW);
digitalWrite(pin4,LOW);
digitalWrite(ENA,HIGH);
digitalWrite(ENB,HIGH);
  
  }
 
void loop() {
    uint8_t  DATA[4];
    
    // Receive data from master ESP32
    if (SerialBT.available()) {
        //Serial.println(SerialBT.readString());
        SerialBT.readBytes(DATA,4);
        Serial.print(DATA[0]);
        Serial.print(DATA[1]);
        Serial.print(DATA[2]);
        Serial.println(DATA[3]);
       
        if (DATA[0]==1){
          FWD();
        }
        else if (DATA[1]==1){
          BWD();
        }
        else if( DATA[2]==1){
          LEFT();
        }
        else if (DATA[3]==1){
          RIGHT();
        }
        else {STOP();}
      }
}

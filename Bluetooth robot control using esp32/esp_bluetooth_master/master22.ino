
#include <BluetoothSerial.h>
String MACadd = "C8:F0:9E:F4:AB:2E";
uint8_t address[6]={0xC8, 0xF0, 0x9E, 0xF4, 0xAB, 0x2E};
BluetoothSerial SerialBT;
bool connected;
void setup() {
    Serial.begin(115200);
    pinMode(2,INPUT);
    pinMode(12,INPUT);
    pinMode(5,INPUT);
    pinMode(18,INPUT);
    
    SerialBT.begin("SlaveESP32", true); 
    delay(1000);
    Serial.println("The device started in master mode, make sure remote BT device is on!");
    connected=SerialBT.connect(address);
    if(connected) {
    Serial.println("Connected Succesfully!");
    } 
    else {
    while(!SerialBT.connected(10000)) {
      Serial.println("Failed to connect. Make sure remote device is available and in range, then restart app."); 
         }
    }
  
    if (SerialBT.disconnect()) {
      Serial.println("Disconnected Succesfully!");
     }
  // this would reconnect to the name(will use address, if resolved) or address used with connect(name/address).
      SerialBT.connect();  
    }

void loop() {
   uint8_t send_data[4];// Send data to slave ESP32
    send_data[0]=digitalRead(2); 
    send_data[1]=digitalRead(12);
    send_data[2]=digitalRead(5);
    send_data[3]=digitalRead(18);
    SerialBT.write(send_data,4);
    Serial.print(send_data[0]);
    Serial.print(send_data[1]);
    Serial.print(send_data[2]);
    Serial.println(send_data[3]);
   // Serial.println(send_data[0]);
    //if(digitalRead(5)){
     //SerialBT.write(1);
    delay(10);
}

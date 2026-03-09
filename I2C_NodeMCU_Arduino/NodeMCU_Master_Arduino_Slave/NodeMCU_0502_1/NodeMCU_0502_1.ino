#include <Wire.h>
#include <ESP8266WiFi.h>
#include <WiFiClient.h>

const char* ssid      = "ASUS_HH";
const char* password  = "hg#591114";

// 請更換成 Thing Speak WRITE API KEY
const char* apiKey = "4Q5UMRW661WS4PHZ";
const char* resource = "/update?api_key=";

// Thing Speak API server 
const char* server = "api.thingspeak.com";



void setup() {
  Serial.begin(9600); /* begin serial for debug */
  Wire.begin(D1, D2); /* join i2c bus with SDA=D1 and SCL=D2 of NodeMCU */
}
void loop() {
  Wire.beginTransmission(8); /* begin with device address 8 */
  Wire.write("Hello Ardui");  /* sends hello string */
  // Serial.println("teststest");
  Wire.endTransmission();    /* stop transmitting */
  Wire.requestFrom(8, 13); /* request & read data of size 13 from slave */
  while(Wire.available()){
      char c = Wire.read();
    Serial.print(c);
  }
  Serial.println();
  delay(1000);

  
}

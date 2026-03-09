#include <Wire.h>
#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <String.h>
#include <WiFiClientSecure.h>


// 設定網路基地台SSID跟密碼
const char* ssid      = "MakeNTU2023-A-2.4G";
const char* password  = "MakeNTU2023";

// const char* ssid      = "ddm4534";
// const char* password  = "12345678";

const char* resource = "https://makentu-backend.pcwu2022.repl.co/getdata/arduino?";

// server 

// const char* server = "opendata.cwb.gov.tw";
const char* server = "makentu-backend.pcwu2022.repl.co";



int findLocation(String target, String all);
String requestweb(String paravalue);


String Arduino_request = "";
String to_Arduino = "";
String drug_drop = "";

int DrugDrop[6] = {};
String gettime = "";
String getweather = "";
String getgive = "";
String bi = "";

WiFiClientSecure client;

void setup() {
  Serial.begin(9600); /* begin serial for debug */
  Wire.begin(D1, D2); /* join i2c bus with SDA=D1 and SCL=D2 of NodeMCU */
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi Connected.");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  client.setInsecure();
  if (client.connect(server, 443)) {
    Serial.println(F("connected"));
  } 
  else  {
    Serial.println(F("connection failed"));
    return;
  }
}

void loop() {

  // todo: request time, weather, give from server
  client.print(requestweb("ask=twg"));
  int timeout = 5 * 10; // 5 seconds             
  while(!!!client.available() && (timeout-- > 0)){
    delay(100);
  }

  if(!client.available()) {
     Serial.println("No response in ask twg, going back to sleep");
  }
  while(client.available()){
    Serial.write(client.read());
  }
  // todo: send time, weather, give to arduino
  
  // bi += "bi";
  // bi += time;
  // bi += weather;
  // bi += give;
  // Wire.beginTransmission(8); /* begin with device address 8 */
  // Wire.write(bi.c_str());  /* sends hello string */
  // Wire.endTransmission();    /* stop transmitting */

  // Wire.beginTransmission(8); /* begin with device address 8 */
  // Wire.write("ch");  /* sends hello string */
  // // Serial.println("teststest");
  // Wire.endTransmission();    /* stop transmitting */

  // if(Arduino_request.length()==2)
  // {
  //   Arduino_request = "";
  // }
  // delay(50);
  // Wire.requestFrom(8, 20); /* request & read data of size 2 from slave */
  // while(Wire.available()){
  //   char c = Wire.read();
  //   if(c=='!')
  //     break;
  //   Arduino_request += c;
  //   delay(10);
  // }
  // if(Arduino_request.length()!=0)
  //   Serial.println(Arduino_request)

  // else if(Arduino_request == "an")
  // {
  //   // request remaining number from server
  //   // toArduino
  // }
  // else if(Arduino_request[0] == 'd')
  // {
  //   for(int j=2; j<8; j++)
  //   {
  //     DrugDrop[j-2] = Arduino_request[j]-'0';
  //   }
  //   // send drug_drop number to server
  // }
  // else if(Arduino_request == "em")
  // {
  //   // send emergency message to server
  // }
  Serial.println();
  delay(3000);
  
}

String requestweb(String paravalue)
{
  String tmp = "";
  tmp = String("GET ") + "/getdata/arduino?" + paravalue + " HTTP/1.1\r\n" + "Host: " + String(server) + "\r\nConnection: close\r\n\r\n";
  // tmp += paravalue;
  // tmp += " HTTP/1.1\r\n";
  // tmp += "Host: ";
  // tmp += String(server);
  // tmp += "\r\nConnection: close\r\n\r\n";
  Serial.println(tmp);
  return tmp;
}

int findLocation(String target, String all)
{
  int len1 = target.length();
  int len2 = all.length();
  for(int i=0; i<= len2-len1; i++)
  {
    for(int j=0; j<len1; j++)
    {
      if(all[i+j]!=target[j])
        break;
      if(j==len1-1)
        return i;
    }
  }
  return -1;
}

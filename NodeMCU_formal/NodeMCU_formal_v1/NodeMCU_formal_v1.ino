#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <WiFiClientSecure.h>
#include <Wire.h>


// 設定網路基地台SSID跟密碼
const char* ssid      = "MakeNTU2023-A-2.4G";
const char* password  = "MakeNTU2023";

// const char* ssid      = "ddm4534";
// const char* password  = "12345678";

// 請更換成 Thing Speak WRITE API KEY
const char* apiKey = "4Q5UMRW661WS4PHZ";
const char* resource = "/getdata/arduino?";

// Thing Speak API server 
// const char* server = "api.thingspeak.com";
// const char* server = "opendata.cwb.gov.tw";
const char* server = "makentu-backend.pcwu2022.repl.co";

const int ArduinoAdress = 8;

String Arduino_request = "";
String to_Arduino = "";
String drug_drop = "";

int DrugDrop[6] = {};
String gettime = "";
String getweather = "";
String getgive = "";
String bi = "";
String fromrequest = "";
String requestmain = "";



int findLocation(String target, String all);
String requestweb(String paravalue);
String finddata(String key, String all);
void sendArduino(String message);
String getRequestMain(String requestString);


unsigned long previousMillis = 0;        // will store last temp was read
const long interval = 2000;              // interval at which to read sensor

void setup() {
  // Initializing serial port for debugging purposes
  Serial.begin(9600);
  Wire.begin(D1, D2); /* join i2c bus with SDA=D1 and SCL=D2 of NodeMCU */
  delay(10);

  Serial.println("");
  Serial.println("");
  Serial.print("Connecting To: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  // 等待連線，並從 Console顯示 IP
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi Connected.");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());



}

void loop() {
  // sleeping so wont get here
  // 量測間等待至少 2 秒
  unsigned long currentMillis = millis();
  
  WiFiClientSecure client;
  client.setInsecure();

  // 使用 80 Port 連線
  if (client.connect(server, 443)) {
    Serial.println(F("connected"));
  } 
  else  {
    Serial.println(F("connection failed"));
    return;
  }

  // requestmain = getRequestMain("ask=tg");

  client.println(requestweb("ask=twg"));

  int timeout = 5 * 10; // 5 seconds             
  while(!!!client.available() && (timeout-- > 0)){
    delay(100);
  }
  
  if(!client.available()) {
     Serial.println("No response, going back to sleep");
  }
  fromrequest = "";
  while(client.available()){
    char c = client.read();
    fromrequest+=c;
  }
  Serial.println(fromrequest);
  requestmain = getRequestMain(fromrequest);
  // int head = findLocation("{\"", fromrequest)+2;
  // int tail = findLocation("\"}", fromrequest);
  // requestmain = "";
  // for(int k=head; k<tail; k++)
  //   requestmain += fromrequest[k];
  Serial.println(requestmain);
  Serial.println(finddata("time", requestmain));
  gettime = finddata("time", requestmain);
  getweather = finddata("weather", requestmain);
  getweather = "00,00";
  getgive = finddata("give", requestmain);
  getweather = "111111";

  bi = "bi" + gettime + "," + getweather + "," + getgive;
  Serial.print("bi: ");
  Serial.println(bi);

  sendArduino(bi);
  sendArduino("ch");
  delay(50);
  Wire.requestFrom(ArduinoAdress, 20); /* request & read data of size 2 from slave */
  Arduino_request = "";
  while(Wire.available()){
    char c = Wire.read();
    if(c=='!')
      break;
    Arduino_request += c;
    delay(10);
  }
  while(Wire.available()){
    char c = Wire.read();
    delay(10);
  }
  int Arduino_request_len = Arduino_request.length();
  if(Arduino_request_len!=0)
  {
    Serial.print("Arduino_request: ");
    Serial.println(Arduino_request);
  }
  int index=0;
  String nowAciton = "";
  while(index<Arduino_request_len)
  {
    if(nowAction.length() == 2)
      nowAction = "";
    nowAction += Arduino_request[index];
    index++;
    if(nowAction.length()==2)
    {
      if(nowAction == "an")
      {
        client.println(requestweb("ask=n"));

        int timeout = 5 * 10; // 5 seconds             
        while(!!!client.available() && (timeout-- > 0)){
          delay(100);
        }
        if(!client.available()) {
          Serial.println("No response, going back to sleep");
        }
        fromrequest = "";
        while(client.available()){
          char c = client.read();
          fromrequest+=c;
        }
        Serial.println(fromrequest);
        requestmain = getRequestMain(fromrequest);
        to_Arduino = "an" + requestmain;
        sendArduino(to_Arduino);

      }
      // else if(nowAction == "dd")
      // {
      //   for(int j=0; j<6; j++)
      //   {
      //     DrugDrop[j] = Arduino_request[index+j]-'0';
      //     Serial.print("DrugDruop[");
      //     Serial.print(j);
      //     Serial.print("] = ");
      //     Serial.println(DrugDrop[j]);
      //   }
      //   // send drug_drop number to server
      //   String toServerdrug = 
      // }
      else if(nowAction == "em")
      {
        client.println(requestweb("bottom=true"));
      }
    }
  }
  // if(Arduino_request == "an")
  // {
  //   // request remaining number from server
  //   client.println(requestweb("ask=tg"));

  //   int timeout = 5 * 10; // 5 seconds             
  //   while(!!!client.available() && (timeout-- > 0)){
  //     delay(100);
  //   }
  //   if(!client.available()) {
  //     Serial.println("No response, going back to sleep");
  //   }
  //   fromrequest = "";
  //   while(client.available()){
  //     char c = client.read();
  //     fromrequest+=c;
  //   }
  //   Serial.println(fromrequest);
  //   requestmain = getRequestMain(fromrequest);
  //   // toArduino
  // }
  

  // Serial.println("Request resource: "); 
  // // Serial.println(resource);
  // // client.print(String("GET ") + resource + apiKey + "&field1=" + tempe + "&field2=" + humidity +
  // //                 " HTTP/1.1\r\n" +
  // //                 "Host: " + server + "\r\n" + 
  // //                 "Connection: close\r\n\r\n");
  // client.println(String("GET ") + resource + "ask=t" +
  //                  " HTTP/1.1\r\n" +
  //                  "Host: " + server + "\r\n" + 
  //                  "Connection: close\r\n\r\n");
                  
  

  Serial.println("\nclosing connection");
  client.stop();

  // 每三秒鐘會上傳一筆資料
  delay(3000);
}


String requestweb(String paravalue)
{
  String tmp = "";
  tmp = String("GET ") + "/getdata/arduino?";
  tmp += paravalue;
  tmp += " HTTP/1.1\r\n";
  tmp += "Host: ";
  tmp += String(server);
  tmp += "\r\nConnection: close\r\n\r\n";
  tmp = String("GET ") + resource + paravalue + " HTTP/1.1\r\n" + "Host: " + server + "\r\n" + "Connection: close\r\n\r\n";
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

String finddata(String key, String all)
{
  int len1 = key.length();
  int len2 = all.length();
  int valuehead=-1;
  String tmp = "";
  for(int i=0; i<len2; i++)
  {
    for(int j=0; j<len1; j++)
    {
      // Serial.print("all[i+j] = ");
      // Serial.print(all[i+j]);
      // Serial.print(" key[j] = ");
      // Serial.println(key[j]);
      
      if(all[i+j]!=key[j])
        break;
      if(j==len1-1)
      {
        valuehead = i+j+4;
        break;
      }
    }
    if(valuehead!=-1)
      break;
  }
  if(valuehead==-1)
    return "";
  for(int k=valuehead; k<len2; k++)
  {
    if(all[k]=='\"')
      break;
    tmp+=String(all[k]);
  }
  Serial.print("tmp: ");
  Serial.println(tmp);
  return tmp;
}

void sendArduino(String message)
{
  Wire.beginTransmission(ArduinoAdress);
  Wire.write(message.c_str());
  Wire.endTransmission();
  return;
}

String getRequestMain(String fromrequest)
{

  int head = findLocation("{\"", fromrequest)+2;
  int tail = findLocation("\"}", fromrequest);
  String requestmain = "";
  for(int k=head; k<tail; k++)
    requestmain += fromrequest[k];
  return requestmain;
}

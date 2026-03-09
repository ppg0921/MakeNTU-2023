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
// const char* server = "opendata.cwb.gov.tw";
const char* server = "makentu-backend.pcwu2022.repl.co";

const int ArduinoAdress = 8;
#define DDPIN D6

String Arduino_request = "";
String to_Arduino = "";
String drug_drop = "";

int DrugDrop[6] = {};
String gettime = "";
String getweather = "";
String getgive = "";
String getnumber = "";
String bi = "";
String fromrequest = "";
String requestmain = "";
bool AN_STATE = false;
bool AN_RESPONDED = true;
bool giveornot = false;



int findLocation(String target, String all);
String requestweb(String paravalue);
String finddata(String key, String all);
void sendArduino(String message);
String getRequestMain(String requestString);


void setup() {
  // Initializing serial port for debugging purposes

  pinMode(DDPIN, INPUT);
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

int times = 0;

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

  client.println(requestweb("ask=twg"));

  int timeout = 5 * 10; // 5 seconds             
  while(!!!client.available() && (timeout-- > 0)){
    delay(100);
  }
  
  if(!client.available()) {
     Serial.println("No response in twg, going back to sleep");
  }
  fromrequest = "";
  while(client.available()){
    char c = client.read();
    fromrequest+=c;
  }
  Serial.println(fromrequest);
  requestmain = getRequestMain(fromrequest);

  Serial.println(requestmain);
  Serial.println(finddata("time", requestmain));
  gettime = finddata("time", requestmain);
  if(gettime == "")
    gettime = "00:00";
  getweather = finddata("weather", requestmain);
  if(getweather == "")
    getweather = "00,00";
  getgive = finddata("give", requestmain);
  if(getgive == "")
    getgive = "0000000";
  
  giveornot = false;
  for(int m=0; m<6; m++)
  {
    if(getgive[m]!='0')
      giveornot = true;
  }

  Serial.println("\nclosing connection");
  client.stop();

  bi = "bi" + gettime + "," + getweather + "," + getgive;
  Serial.print("bi: ");
  Serial.println(bi);

  sendArduino(bi);
  delay(1000);
  while(giveornot)
  {
    yield();
    if(digitalRead(DDPIN) == LOW)
    {
      giveornot = false;
      break;
    }
    //Serial.println("in giveornot");
  }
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

  if(AN_RESPONDED == false)
    Arduino_request += "an";
  int Arduino_request_len = Arduino_request.length();
  if(Arduino_request_len!=0)
  {
    Serial.print("Arduino_request: ");
    Serial.println(Arduino_request);
  }



  int index=0;
  String nowAction = "";
  AN_STATE = false;
  while(index<Arduino_request_len)
  {
    if(nowAction.length() == 2)
      nowAction = "";
    nowAction += Arduino_request[index];
    index++;
    if(nowAction.length()==2)
    {
      if((nowAction == "an" && AN_STATE == false)||AN_RESPONDED == false)
      {
        if (client.connect(server, 443)) {
          Serial.println(F("connected"));
        } 
        else  {
          Serial.println(F("connection failed"));
          
        }
        AN_STATE = true;
        AN_RESPONDED = false;
        Serial.println("GO INTO AN!!");
        // Serial.println(String("GET ") + resource + "ask=n" + " HTTP/1.1\r\n" + "Host: " + server + "\r\n" + "Connection: close\r\n\r\n");
        client.println(String("GET ") + resource + "ask=n" + " HTTP/1.1\r\n" + "Host: " + server + "\r\n" + "Connection: close\r\n\r\n");
        // client.println(requestweb("ask=n"));

        int timeout = 3 * 10; // 5 seconds             
        while(!!!client.available() && (timeout-- > 0)){
          delay(100);
        }
        if(!client.available()) {
          Serial.println("No response in an, going back to sleep");
        }
        fromrequest = "";
        while(client.available()){
          char c = client.read();
          fromrequest+=c;
        }

        delay(100);
        Serial.println("closing connection...");
        client.stop();

        Serial.println(fromrequest);
        if(fromrequest!="")
          AN_RESPONDED = true;
        requestmain = getRequestMain(fromrequest);
        getnumber = finddata("number", requestmain);
          if(getnumber == "")
        getnumber = "000000000000";
        
        to_Arduino = "an" + getnumber;
        Serial.print("toArduino: ");
        Serial.println(to_Arduino);
        sendArduino(to_Arduino);
      }
      else if(nowAction == "em")
      {
        Serial.println("EMERGENCY");

        if (client.connect(server, 443)) {
          Serial.println(F("connected"));
        } 
        else  {
          Serial.println(F("connection failed"));
          return;
        }
        client.println(requestweb("button=true"));
        delay(100);
        Serial.println("closing connection...");
        client.stop();
      }
    }
  }
  
  

  Serial.println("\nclosing connection");
  client.stop();

  // 每三秒鐘會上傳一筆資料
  delay(3000);
}


String requestweb(String paravalue)
{
  String tmp = "";
  // tmp = String("GET ") + "/getdata/arduino?";
  // tmp += paravalue;
  // tmp += " HTTP/1.1\r\n";
  // tmp += "Host: ";
  // tmp += String(server);
  // tmp += "\r\nConnection: close\r\n\r\n";
  tmp = String("GET ") + resource + paravalue + " HTTP/1.1\r\n" + "Host: " + server + "\r\n" + "Connection: close\r\n\r\n";
  // Serial.println(tmp);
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

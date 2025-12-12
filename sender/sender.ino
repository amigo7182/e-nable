#include "WiFi.h"
#include "ESPAsyncWebServer.h"

#include <Wire.h>

const char* ssid = "ESP32-Access-Point";
const char* password = "123456789";

AsyncWebServer server(80);


int value1;
int value2;
int value3;
int value4;
int value5;




void setup(){
  
  pinMode(12, INPUT);
  pinMode(14, INPUT);
  pinMode(27, INPUT);
  pinMode(26, INPUT);
  pinMode(25, INPUT);
  
  value1 = analogRead(12);
  value2 = analogRead(14);
  value3 = analogRead(27);
  value4 = analogRead(26);
  value5 = analogRead(25);



  String myString1 = String(value1);
  String myString2 = String(value2);
  String myString3 = String(value3);
  String myString4 = String(value4);
  String myString5 = String(value5);
  
  Serial.begin(9600);
  Serial.println();
  Serial.print("Setting AP (Access Point)…");
  WiFi.softAP(ssid, password);

  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);

  server.on("/flex1", HTTP_GET, [myString1](AsyncWebServerRequest *request){
    request->send_P(100, "text/plain", myString1.c_str());
  });
  server.on("/flex2", HTTP_GET, [myString2](AsyncWebServerRequest *request){
    request->send_P(100, "text/plain", myString2.c_str());
  });
  server.on("/flex3", HTTP_GET, [myString3](AsyncWebServerRequest *request){
    request->send_P(100, "text/plain", myString3.c_str());
  });
  server.on("/flex4", HTTP_GET, [myString4](AsyncWebServerRequest *request){
    request->send_P(100, "text/plain", myString4.c_str());
  });
  server.on("/flex5", HTTP_GET, [myString5](AsyncWebServerRequest *request){
    request->send_P(100, "text/plain", myString5.c_str());
  });
  
  

  
  // Start server
  server.begin();
}
 
void loop(){
}
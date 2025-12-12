/*
  Rui Santos
  Complete project details at https://RandomNerdTutorials.com/esp32-client-server-wi-fi/
  
  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files.
  
  The above copyright notice and this permission notice shall be included in all
  copies or substantial portions of the Software.
*/
#include <ESP32Servo.h>
#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "ESP32-Access-Point";
const char* password = "123456789";

//Your IP address or domain name with URL path
const char* serverNameFlex1 = "http://192.168.4.1/flex1";
const char* serverNameFlex2 = "http://192.168.4.1/flex2";
const char* serverNameFlex3 = "http://192.168.4.1/flex3";
const char* serverNameFlex4 = "http://192.168.4.1/flex4";
const char* serverNameFlex5 = "http://192.168.4.1/flex5";

#include <Wire.h>

String flex1;
String flex2;
String flex3;
String flex4;
String flex5;

Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;
Servo servo5;

const int servo1Pin = 25; 
const int servo2Pin = 26; 
const int servo3Pin = 27; 
const int servo4Pin = 14; 
const int servo5Pin = 12; 

unsigned long previousMillis = 0;
const long interval = 5000; 

void setup() {
  Serial.begin(115200);

  servo1.attach(servo1Pin);
  servo2.attach(servo2Pin);
  servo3.attach(servo3Pin);
  servo4.attach(servo4Pin);
  servo5.attach(servo5Pin);
  
  

  WiFi.begin(ssid, password);
  Serial.println("Connecting");
  while(WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to WiFi network with IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  unsigned long currentMillis = millis();
  
  if(currentMillis - previousMillis >= interval) {
     // Check WiFi connection status
    if(WiFi.status()== WL_CONNECTED ){ 
      flex1 = httpGETRequest(serverNameFlex1);
      flex2 = httpGETRequest(serverNameFlex2);
      flex3 = httpGETRequest(serverNameFlex3);
      flex4 = httpGETRequest(serverNameFlex4);
      flex5 = httpGETRequest(serverNameFlex5);

      int intValue1 = flex1.toInt();
      int intValue2 = flex2.toInt(); 
      int intValue3 = flex3.toInt(); 
      int intValue4 = flex4.toInt(); 
      int intValue5 = flex5.toInt();

      servo1.write(intValue1);
      servo2.write(intValue2);
      servo3.write(intValue3);
      servo4.write(intValue4);
      servo5.write(intValue5);
      
      Serial.println(String(flex1) + "\n" + flex2 + "\n" + flex3 + "\n" + flex4 + "\n" + flex5);
      
      // save the last HTTP GET Request
      previousMillis = currentMillis;
    }
    else {
      Serial.println("WiFi Disconnected");
    }
  }
}

String httpGETRequest(const char* serverName) {
  WiFiClient client;
  HTTPClient http;
    
  // Your Domain name with URL path or IP address with path
  http.begin(client, serverName);
  
  // Send HTTP POST request
  int httpResponseCode = http.GET();
  
  String payload = "--"; 
  
  if (httpResponseCode>0) {
    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);
    payload = http.getString();
  }
  else {
    Serial.print("Error code: ");
    Serial.println(httpResponseCode);
  }
  // Free resources
  http.end();

  return payload;
}
/*
  Smart Health Monitoring System - ESP8266 Side
  Receives CSV data from Arduino and sends to ThingSpeak
*/

#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>

// WiFi Configuration
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// ThingSpeak Configuration
const char* serverPath = "http://api.thingspeak.com/update";
String apiKey = "YOUR_THINGSPEAK_WRITE_API_KEY";

void setup() {
  Serial.begin(115200);
  
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected");
}

void loop() {
  if (Serial.available() > 0) {
    String data = Serial.readStringUntil('\n');
    data.trim();
    
    if (data.length() > 0) {
      Serial.println("Received: " + data);
      
      // Split CSV data
      // Data Format: BPM, TEMP, HUMID, ACCEL_Z, FLEX1, FLEX2
      // Split logic using String functions
      int firstComma = data.indexOf(',');
      int secondComma = data.indexOf(',', firstComma + 1);
      int thirdComma = data.indexOf(',', secondComma + 1);
      int fourthComma = data.indexOf(',', thirdComma + 1);
      int fifthComma = data.indexOf(',', fourthComma + 1);

      String bpm = data.substring(0, firstComma);
      String temp = data.substring(firstComma + 1, secondComma);
      String humid = data.substring(secondComma + 1, thirdComma);
      String accel = data.substring(thirdComma + 1, fourthComma);
      String flex1 = data.substring(fourthComma + 1, fifthComma);
      String flex2 = data.substring(fifthComma + 1);

      if (WiFi.status() == WL_CONNECTED) {
        WiFiClient client;
        HTTPClient http;
        
        // Construct ThingSpeak URL
        String url = String(serverPath) + "?api_key=" + apiKey + 
                     "&field1=" + bpm + 
                     "&field2=" + temp + 
                     "&field3=" + humid + 
                     "&field4=" + accel + 
                     "&field5=" + flex1 + 
                     "&field6=" + flex2;
        
        http.begin(client, url);
        int httpResponseCode = http.GET();
        
        if (httpResponseCode > 0) {
          Serial.print("HTTP Response code: ");
          Serial.println(httpResponseCode);
        } else {
          Serial.print("Error code: ");
          Serial.println(httpResponseCode);
        }
        http.end();
      }
    }
  }
}

#include <ESP8266WiFi.h>
#include <WiFiClient.h>

// --- WIFI CREDENTIALS ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// --- THINGSPEAK OR CLOUD CREDENTIALS ---
const char* server = "api.thingspeak.com";
String apiKey = "YOUR_THINGSPEAK_WRITE_API_KEY";

WiFiClient client;

void setup() {
  // Serial baud rate must match Arduino's Serial.begin()
  Serial.begin(9600); 
  
  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    // Serial.print(".");
  }
}

void loop() {
  // Read incoming serial data from Arduino UNO
  if (Serial.available() > 0) {
    String incomingData = Serial.readStringUntil('\n');
    incomingData.trim();
    
    // Check if the data is a slot update
    if (incomingData.startsWith("SLOTS:")) {
      String slotsStr = incomingData.substring(6);
      int availableSlots = slotsStr.toInt();
      updateIoTCloud(availableSlots);
    }
    // Check if the data is an unauthorized event logging
    else if (incomingData.startsWith("USER:")) {
       String userType = incomingData.substring(5);
       if (userType == "UNAUTHORIZED") {
          // You could add an additional Thingspeak field or IoT event here
       }
    }
  }
}

void updateIoTCloud(int slots) {
  if (client.connect(server, 80)) {
    String postStr = apiKey;
    postStr += "&field1=";
    postStr += String(slots);
    postStr += "\r\n\r\n";

    client.print("POST /update HTTP/1.1\n");
    client.print("Host: api.thingspeak.com\n");
    client.print("Connection: close\n");
    client.print("X-THINGSPEAKAPIKEY: " + apiKey + "\n");
    client.print("Content-Type: application/x-www-form-urlencoded\n");
    client.print("Content-Length: ");
    client.print(postStr.length());
    client.print("\n\n");
    client.print(postStr);
  }
  client.stop();
}

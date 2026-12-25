#include <WiFi.h>
#include <WebServer.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#define MQ_PIN 34
#define GAS_THRESHOLD 1800
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
const char* THINGSPEAK_API_KEY = "YOUR_WRITE_API_KEY";
WebServer server(80);
unsigned long lastThingSpeakUpdate = 0;
const unsigned long THINGSPEAK_INTERVAL = 20000;
void handleData() {
  int gasValue = analogRead(MQ_PIN);
  String status = gasValue > GAS_THRESHOLD ? "WARNING" : "NORMAL";
  String json = "{";
  json += "\"gas\":" + String(gasValue) + ",";
  json += "\"status\":\"" + status + "\"";
  json += "}";
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", json);
  Serial.print("Gas Level: ");
  Serial.println(gasValue);
  Serial.print("Status: ");
  Serial.println(status);
}
void sendToThingSpeak(int gasValue) {
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClientSecure client;
    client.setInsecure();  // Prototype only; validate TLS certificate in production.
    HTTPClient http;
    String url = "https://api.thingspeak.com/update?api_key=";
    url += THINGSPEAK_API_KEY;
    url += "&field1=";
    url += String(gasValue);
    http.begin(client, url);
    int httpCode = http.GET();
    Serial.print("ThingSpeak HTTP Response: ");
    Serial.println(httpCode);
    if (httpCode == 200) {
      String response = http.getString();
      Serial.print("ThingSpeak Entry ID: ");
      Serial.println(response);
      if (response.toInt() > 0) {
        Serial.println("Cloud upload successful!");
      } else {
        Serial.println("Cloud upload failed. Check API key and channel.");
      }
    } else {
      Serial.println("ThingSpeak connection failed!");
    }
    http.end();
  } else {
    Serial.println("WiFi disconnected!");
  }
}
void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(MQ_PIN, INPUT);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\\nWIFI CONNECTED!");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());
  server.on("/", []() {
    server.send(200, "text/plain", "GasGuard Server Running!");
  });
  server.on("/data", HTTP_GET, handleData);
  server.begin();
  Serial.println("HTTP Server Started!");
}
void loop() {
  server.handleClient();
  if (millis() - lastThingSpeakUpdate >= THINGSPEAK_INTERVAL) {
    lastThingSpeakUpdate = millis();
    int gasValue = analogRead(MQ_PIN);
    Serial.print("Uploading MQ-2 Value: ");
    Serial.println(gasValue);
    sendToThingSpeak(gasValue);
  }
}

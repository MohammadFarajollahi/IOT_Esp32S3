#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#define RELAY1  2   // پین پیشنهادی برای WROOM
#define RELAY2  5   // پین پیشنهادی برای WROOM
String apiGetUrl = "http://iot.pi8.ir/api/v2/device/get/9558d1bc-8840-43f1-8872-66ea69224c42";
void setup() {
  Serial.begin(115200);
  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);
  digitalWrite(RELAY1, LOW);
  digitalWrite(RELAY2, LOW);
  WiFi.begin("POCO M3", "Pavan8813");
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\nWiFi Connected!");
}

void readData() {
  if (WiFi.status() != WL_CONNECTED) return;
  WiFiClient client;
  HTTPClient http;
  if (!http.begin(client, apiGetUrl)) {
    Serial.println("HTTP GET begin failed");
    return;
  }
  int httpCode = http.GET();
  if (httpCode == 200) {
    String payload = http.getString();
    Serial.println("JSON:");
    Serial.println(payload);
    StaticJsonDocument<1536> doc;
    if (deserializeJson(doc, payload)) {
      Serial.println("JSON ERR");
      return;
    }
    JsonArray modules = doc["modules"];
    for (JsonObject mod : modules) {
      const char* type = mod["type"];
      int active = mod["active"];
      const char* data = mod["data"];
      const char* slug = mod["slug"];

      Serial.println("---------------");
      Serial.print("Type: ");   Serial.println(type);
      Serial.print("Active: "); Serial.println(active);
      Serial.print("Data: ");   Serial.println(data);

      if (strcmp(type, "lamp") == 0) {
        if (strcmp(slug, "16") == 0) {
          digitalWrite(RELAY1, active ? HIGH : LOW);
          Serial.println(active ? "Lamp1 ON" : "Lamp1 OFF");
        }
      }
    }

  } else {
    Serial.print("HTTP GET ERROR: ");
    Serial.println(httpCode);
  }
  http.end();
}
void loop() {
  readData();
  delay(2000);
}

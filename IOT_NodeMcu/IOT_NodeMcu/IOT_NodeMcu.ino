#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>

// ------------ تنظیمات WiFi ------------
const char* ssid = "POCO M3";
const char* password = "Pavan8813";

// ------------ آدرس API ------------
String apiUrl = "http://iot.pi8.ir/api/v2/device/get/9558d1bc-8840-43f1-8872-66ea69224c42";

// ------------ پایه خروجی رله روی ESP-01 ------------
#define RELAY_PIN D2     // GPIO0

void setup() {
  Serial.begin(115200);
  delay(100);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);   // پیش‌فرض: خاموش

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
  Serial.println(WiFi.localIP());
}

void loop() {
  ensureWiFiConnected();
  readData();
  sendDataSimple();
  delay(1000);
}





void readData() {

  WiFiClient client;
  HTTPClient http;

  http.begin(client, apiUrl);
  int httpCode = http.GET();

  if (httpCode == 200) {
    String payload = http.getString();
    Serial.println("\nJSON:");
    Serial.println(payload);

    StaticJsonDocument<1536> doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (error) {
      Serial.println("JSON error!");
      return;
    }

    // لیست ماژول‌ها
    JsonArray modules = doc["modules"];

    for (JsonObject mod : modules) {

      const char* type   = mod["type"];
      int active         = mod["active"];
      const char* data   = mod["data"];

      Serial.println("---------------");
      Serial.print("Type: ");  Serial.println(type);
      Serial.print("Active: "); Serial.println(active);
      Serial.print("Data: ");  Serial.println(data);

      // اگر نوع لامپ بود → کنترل رله
      if (strcmp(type, "lamp") == 0) {
        if (active == 1) {
          digitalWrite(RELAY_PIN, HIGH);  // روشن
          Serial.println("Lamp ON");
        } else {
          digitalWrite(RELAY_PIN, LOW);   // خاموش
          Serial.println("Lamp OFF");
        }
      }
    }

  } else {
    Serial.println("HTTP Request Failed!");
  }

  http.end();
}



void ensureWiFiConnected() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.println("\nWiFi Lost! Reconnecting...");

  WiFi.disconnect();
  WiFi.begin(ssid, password);

  unsigned long startAttempt = millis();

  // تلاش به مدت 10 ثانیه
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 10000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nReconnected!");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nReconnect failed!");
  }
}


void sendDataSimple() {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected");
    return;
  }

  // -----------------------
  //   اتصال HTTPS امن
  // -----------------------
  WiFiClientSecure client;
  client.setInsecure();          // بدون نیاز به گواهی SSL

  HTTPClient http;
  http.setTimeout(5000);         // جلوگیری از هنگ‌کردن

  String url = "https://iot.pi8.ir/api/v2/device/set/9558d1bc-8840-43f1-8872-66ea69224c42";

  if (!http.begin(client, url)) {
    Serial.println("HTTP begin failed!");
    return;
  }

  http.addHeader("Content-Type", "application/json");

  // -----------------------
  //   ساخت JSON
  // -----------------------
  StaticJsonDocument<256> doc;
  doc["status"] = 0;     // یا هر وضعیت لازم
  doc["id"] = 11;        // ID ماژول
  doc["active"] = 0;     // یا 1
  doc["data"] = 28;   // مقدار سنسور

  String out;
  serializeJson(doc, out);

  Serial.println("Sending JSON via POST:");
  Serial.println(out);

  // -----------------------
  //   ارسال HTTP POST
  // -----------------------
  int httpCode = http.POST(out);

  if (httpCode > 0) {
    Serial.printf("HTTP Response: %d\n", httpCode);
    String resp = http.getString();
    Serial.println(resp);
  } else {
    Serial.printf("POST Error: %s\n", http.errorToString(httpCode).c_str());
  }

  http.end();
}



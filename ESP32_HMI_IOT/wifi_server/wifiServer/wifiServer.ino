/*
   ESP32-S3 FINAL VERSION
   - WiFi read from EEPROM (always)
   - Non-blocking WiFi connect
   - Manual AP mode by button (3s hold)
   - Web config portal to save SSID/PASS
   - Auto reconnect WiFi (non-blocking)
   - GET + POST with server
   - RELAY control
*/

#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <EEPROM.h>
#include <ArduinoJson.h>

// ---------------- Pins ----------------
#define RELAY1 37
#define RELAY2 38
#define BUTTON_PIN 39   // دکمه فعال‌سازی AP

// ---------------- EEPROM ----------------
#define EEPROM_SIZE 256
#define SSID_ADDR 0
#define PASS_ADDR 64
#define MAX_SSID_LEN 64
#define MAX_PASS_LEN 64

// ---------------- Server URLs ----------------
const String apiGetUrl  = "http://iot.pi8.ir/api/v2/device/get/9558d1bc-8840-43f1-8872-66ea69224c42";
const String apiPostUrl = "https://iot.pi8.ir/api/v2/device/set/9558d1bc-8840-43f1-8872-66ea69224c42";

// ---------------- Timings ----------------
const unsigned long WIFI_RETRY = 5000;
const unsigned long GET_INTERVAL = 2000;
const unsigned long POST_INTERVAL = 5000;

// ---------------- State ----------------
WebServer server(80);
bool apMode = false;
unsigned long buttonPressTime = 0;
unsigned long lastWiFiTry = 0;
unsigned long lastGet = 0;
unsigned long lastPost = 0;

String ssidStored = "";
String passStored = "";


// ----------------------------------------------------
// EEPROM Read/Write
// ----------------------------------------------------
String readFromEEPROM(int addr, int maxLen) {
  String s = "";
  for (int i = 0; i < maxLen; i++) {
    byte c = EEPROM.read(addr + i);
    if (c == 0 || c == 0xFF) break;
    s += char(c);
  }
  return s;
}

void writeToEEPROM(int addr, String data, int maxLen) {
  for (int i = 0; i < maxLen; i++) {
    if (i < data.length()) EEPROM.write(addr + i, data[i]);
    else EEPROM.write(addr + i, 0);
  }
  EEPROM.commit();
}


// ----------------------------------------------------
// AP HTML PAGE
// ----------------------------------------------------
String htmlConfig() {
  return R"rawliteral(
    <html><body>
    <h2>ESP32 WiFi Setup</h2>
    <form action="/save" method="POST">
      SSID:<br><input name="ssid"><br>
      Password:<br><input name="pass"><br><br>
      <button type="submit">Save</button>
    </form>
    </body></html>
  )rawliteral";
}


// ----------------------------------------------------
// START AP MODE (manual only)
// ----------------------------------------------------
void startAP() {
  apMode = true;

  WiFi.disconnect(true);
  WiFi.mode(WIFI_AP);
  WiFi.softAP("ESP32-Setup", "12345678");

  Serial.println("=== AP MODE ON ===");
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", []() {
    server.send(200, "text/html", htmlConfig());
  });

  server.on("/save", []() {
    String s = server.arg("ssid");
    String p = server.arg("pass");

    writeToEEPROM(SSID_ADDR, s, MAX_SSID_LEN);
    writeToEEPROM(PASS_ADDR, p, MAX_PASS_LEN);

    server.send(200, "text/html", "<h3>SAVED! Rebooting...</h3>");
    delay(1000);
    ESP.restart();
  });

  server.begin();
}


// ----------------------------------------------------
// Load WiFi credentials and TRY connection (non-blocking)
// ----------------------------------------------------
void loadCredentials() {

  ssidStored = readFromEEPROM(SSID_ADDR, MAX_SSID_LEN);
  passStored = readFromEEPROM(PASS_ADDR, MAX_PASS_LEN);

  Serial.print("Stored SSID: ");
  Serial.println(ssidStored);

  if (ssidStored.length() == 0) {
    Serial.println("NO SSID → Going AP");
    startAP();
    return;
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssidStored.c_str(), passStored.c_str());
  lastWiFiTry = millis();
}


// ----------------------------------------------------
// Non-blocking WiFi reconnect
// ----------------------------------------------------
void ensureWiFi() {
  if (apMode) return;
  if (WiFi.status() == WL_CONNECTED) return;

  if (millis() - lastWiFiTry > WIFI_RETRY) {
    Serial.println("Retry WiFi...");
    WiFi.disconnect();
    WiFi.begin(ssidStored.c_str(), passStored.c_str());
    lastWiFiTry = millis();
  }
}


// ----------------------------------------------------
// GET FROM SERVER
// ----------------------------------------------------
void getData() {
  if (WiFi.status() != WL_CONNECTED) return;

  WiFiClient client;
  HTTPClient http;

  if (!http.begin(client, apiGetUrl)) return;

  int code = http.GET();
  if (code == 200) {
    String payload = http.getString();

    StaticJsonDocument<1536> doc;
    if (!deserializeJson(doc, payload)) {

      JsonArray arr = doc["modules"];
      for (JsonObject m : arr) {
        const char* type = m["type"];
        int active = m["active"];

        if (strcmp(type, "lamp") == 0) {
          digitalWrite(RELAY1, active ? HIGH : LOW);
        }
      }
    }
  }

  http.end();
}


// ----------------------------------------------------
// POST TO SERVER
// ----------------------------------------------------
void postData() {
  if (WiFi.status() != WL_CONNECTED) return;

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  http.begin(client, apiPostUrl);
  http.addHeader("Content-Type", "application/json");

  StaticJsonDocument<256> doc;
  doc["status"] = 0;
  doc["id"]     = 11;
  doc["active"] = digitalRead(RELAY1);
  doc["data"]   = 28;

  String body;
  serializeJson(doc, body);

  http.POST(body);
  http.end();
}


// ----------------------------------------------------
// Button → Enter AP Mode
// ----------------------------------------------------
void checkButton() {

  if (digitalRead(BUTTON_PIN) == LOW) {

    if (buttonPressTime == 0)
      buttonPressTime = millis();

    else if (!apMode && millis() - buttonPressTime > 3000) {
      Serial.println("Button 3s → AP Mode");
      startAP();
    }

  } else {
    buttonPressTime = 0;
  }
}


// ----------------------------------------------------
// SETUP
// ----------------------------------------------------
void setup() {
  Serial.begin(115200);

  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(RELAY1, LOW);
  digitalWrite(RELAY2, LOW);

  EEPROM.begin(EEPROM_SIZE);

  loadCredentials();  // ALWAYS read WiFi from EEPROM
}


// ----------------------------------------------------
// LOOP
// ----------------------------------------------------
void loop() {

  // AP Mode
  if (apMode) {
    server.handleClient();
    checkButton();
    return;
  }

  // Normal Mode
  checkButton();
  ensureWiFi();

  unsigned long now = millis();

  if (now - lastGet > GET_INTERVAL) {
    lastGet = now;
    getData();
  }

  if (now - lastPost > POST_INTERVAL) {
    lastPost = now;
    postData();
  }

  delay(5);
}

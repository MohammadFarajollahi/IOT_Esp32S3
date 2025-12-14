#include <WiFi.h>
#include <WiFiUdp.h>
#include <ArduinoJson.h>

// ---------- WiFi ----------
const char* ssid = "MASTER-NET";
const char* password = "12345678";

// ---------- Master ----------
IPAddress masterIP(192, 168, 4, 1);  // IP Master
const unsigned int masterPort = 4210;

// ---------- UDP ----------
WiFiUDP udp;
const unsigned int localPort = 5606;  // پورت شنود روی Slave

// ---------- وضعیت خود دستگاه ----------
int releState1 = 0;
int releState2 = 0;
int releState3 = 0;
int releState4 = 0;
int releState5 = 0;
int releState6 = 0;
int releState7 = 0;
int releState8 = 0;
int releState9 = 0;
int releState10 = 0;

int tempC = 25;  // نمونه دما


int releChange1;

int timeSend;

// ---------- ارسال وضعیت به Master ----------
void sendStatusToMaster() {
  StaticJsonDocument<256> doc;
  doc["id"] = "SL01";  // شناسه این Slave
  doc["active"] = releState1;
  doc["temp"] = String(tempC);

  String json;
  serializeJson(doc, json);

  udp.beginPacket(masterIP, masterPort);
  udp.print(json);
  udp.endPacket();

  Serial.println("Sent to Master:");
  Serial.println(json);
}

// ---------- دریافت فرمان از Master ----------
void checkCommand() {
  int packetSize = udp.parsePacket();
  if (packetSize) {
    char msg[256];
    int len = udp.read(msg, 256);
    msg[len] = '\0';
    String ss = msg;
    Serial.println("Message Master:");
    Serial.println(msg);

    String sub1 = ss.substring(0, 8);
    if (sub1 == "lamp1_on") {
      releState1 = 1;
      digitalWrite(4, HIGH);
    }
    sub1 = ss.substring(0, 9);
    if (sub1 == "lamp1_off") {
      releState1 = 0;
      digitalWrite(4, LOW);
    }

    //   DynamicJsonDocument doc(256);
    //   DeserializationError err = deserializeJson(doc, msg);
    //   if (!err && doc.containsKey("cmd")) {
    //     String cmd = doc["cmd"];

    //     // تغییر وضعیت خروجی‌ها
    //     if (cmd == "lamp1_on") {
    //       releState1 = 1;
    //       digitalWrite(4, HIGH);
    //     } else if (cmd == "lamp1_off") {
    //       releState1 = 0;
    //       digitalWrite(4, LOW);
    //     } else if (cmd == "lamp2_on") {
    //       releState2 = 1;
    //       digitalWrite(5, HIGH);
    //     } else if (cmd == "lamp2_off") {
    //       releState2 = 0;
    //       digitalWrite(5, LOW);
    //     } else if (cmd == "lamp1_toggle") {  // هماهنگ با B4A Master
    //       releState1 = !releState1;
    //       digitalWrite(2, releState1 ? HIGH : LOW);
    //     } else if (cmd == "lamp2_toggle") {
    //       releState2 = !releState2;
    //       digitalWrite(5, releState2 ? HIGH : LOW);
    //     }

    //     Serial.print("Received command: ");
    //     Serial.println(cmd);

    //     // جواب ساده به Master
    //     String reply = "{\"cmd\":\"ok\"}";
    //     udp.beginPacket(udp.remoteIP(), udp.remotePort());
    //     udp.print(reply);
    //     udp.endPacket();
    //   } else if (err) {
    //     Serial.print("JSON Error: ");
    //     Serial.println(err.c_str());
    //   }
    // }
  }
}

int button1 = 32;
int button2 = 15;
int button3 = 13;
int button4 = 12;

int rele1 = 4;
int rele2 = 21;
int rele3 = 22;
int rele4 = 2;

TimerHandle_t xTimer1sec;

void vTimerCallback(TimerHandle_t xTimer) {
  ++timeSend;
}

// ---------- SETUP ----------
void setup() {
  Serial.begin(115200);
  pinMode(rele1, OUTPUT);
  pinMode(rele2, OUTPUT);
  pinMode(rele3, OUTPUT);
  pinMode(rele4, OUTPUT);
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  pinMode(button3, INPUT_PULLUP);
  pinMode(button4, INPUT_PULLUP);


  digitalWrite(rele1, LOW);
  digitalWrite(rele2, LOW);
  digitalWrite(rele3, LOW);
  digitalWrite(rele4, LOW);

  // ساخت تایمر نرم‌افزاری 1 ثانیه
  xTimer1sec = xTimerCreate(
    "Timer1s",            // نام تایمر
    pdMS_TO_TICKS(1000),  // پریود ۱ ثانیه
    pdTRUE,               // Auto Reload
    NULL,                 // شناسه
    vTimerCallback        // تابعی که در هر تکرار اجرا می‌شود
  );

  if (xTimer1sec != NULL) {
    xTimerStart(xTimer1sec, 0);
  } else {
    Serial.println("Timer create error!");
  }


  WiFi.begin(ssid, password);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected. IP: " + WiFi.localIP().toString());

  udp.begin(localPort);
  Serial.println("UDP Started for Master");
}

// ---------- LOOP ----------
void loop() {

  if (timeSend >= 3) {
    timeSend = 0;
    sendStatusToMaster();
  }
  ensureWiFiConnected();

  // بررسی فرمان‌های Master
  checkCommand();

  if (digitalRead(button1) == 0) {
    if (releState1 == 0) {
      Serial.println("rele1 on");
      releState1 = 1;
      digitalWrite(rele1, HIGH);
    } else {
      releState1 = 0;
       Serial.println("rele1 off");
      digitalWrite(rele1, LOW);
    }
    delay(500);

    releChange1 = 1;
  }

  if (releChange1 == 1) {
    timeSend = 0;
    releChange1 = 0;
    StaticJsonDocument<512> doc;
    doc["device"] = 1;  // 👈 آی‌دی این دستگاه

    JsonArray modules = doc.createNestedArray("modules");

    // نمونه داده
    for (int i = 1; i <= 10; i++) {
      JsonObject module = modules.createNestedObject();
      module["id"] = i;
      if (i == 1) module["active"] = releState1;
      if (i == 2) module["active"] = releState2;
      if (i == 3) module["active"] = releState3;
      if (i == 4) module["active"] = releState4;
      if (i == 5) module["active"] = releState5;
      if (i == 6) module["active"] = releState6;
      if (i == 7) module["active"] = releState7;
      if (i == 8) module["active"] = releState8;
      if (i == 9) module["active"] = releState9;
      if (i == 10) module["active"] = releState10;
      module.createNestedObject("data")["temp"] = String(tempC);
    }

    String json;
    serializeJson(doc, json);
    Serial.println(json);
    udp.beginPacket(masterIP, masterPort);
    udp.print(json);
    udp.endPacket();
  }


  if (digitalRead(button2) == 0) {
    digitalWrite(rele2, HIGH);
  }


  if (digitalRead(button3) == 0) {
    digitalWrite(rele3, HIGH);
  }


  if (digitalRead(button4) == 0) {
    digitalWrite(rele4, HIGH);
  }
}


void ensureWiFiConnected() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.println("WiFi Lost! Reconnecting...");

  WiFi.disconnect();
  WiFi.begin(ssid, password);

  unsigned long t = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t < 8000) {
    delay(250);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nReconnected!");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nReconnect failed!");
  }
}

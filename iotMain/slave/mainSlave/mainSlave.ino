#include <WiFi.h>
#include <WiFiUdp.h>
#include <ArduinoJson.h>
#include <Preferences.h>

// ---------- WiFi ----------
const char* ssid = "MASTER-NET";
const char* password = "12345678";

// ---------- Master ----------
IPAddress masterIP(192, 168, 4, 1);  // IP Master
const unsigned int masterPort = 4210;
Preferences prefs;
// ---------- UDP ----------
WiFiUDP udp;
const unsigned int localPort = 5606;  // پورت شنود روی Slave

struct SlaveModule {
  int id;
  int active;
  int slug;
  String temp;
};

int mapIds[20];
int mapCount = 0;

SlaveModule modules[50];  // فرضا max 50 ماژول

int timeSend;
int slave_id = 1;  // شناسه خود Slave
int FirstMap;

TimerHandle_t xTimer1sec;
void vTimerCallback(TimerHandle_t xTimer) {
  ++timeSend;
}

int button1 = 32;
int button2 = 15;
int button3 = 13;
int button4 = 12;

int rele1 = 4;
int rele2 = 21;
int rele3 = 22;
int rele4 = 2;

int ReleState1;
int ReleState2;
int ReleState3;
int ReleState4;
int ReleState5;
int ReleState6;
int ReleState7;
int ReleState8;
int ReleState9;
int ReleState10;

int WaitSend;
String SiteData;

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
  prefs.begin("MAP", false);

  LoadFromEEprom();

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

  udp.begin(4210);
  Serial.println("UDP Started for Master");
}

void loop() {
  if (timeSend >= 3) {
    WaitSend = 0;
    timeSend = 0;
    sendHello();
  }
  handleUdpSlave();

  if (digitalRead(button1) == 0) {
    ReleState1 = !ReleState1;
    ReleControl(1, ReleState1);
    sendStateChangeToMaster(mapIds[0], ReleState1);
    delay(1000);
    WaitSend = 1;
    timeSend = 0;
  }

  if (digitalRead(button2) == 0) {
    ReleState2 = !ReleState2;
    ReleControl(2, ReleState2);
    sendStateChangeToMaster(mapIds[1], ReleState2);
    delay(1000);
  }

  if (digitalRead(button3) == 0) {
    ReleState3 = !ReleState3;
    ReleControl(3, ReleState3);
    sendStateChangeToMaster(mapIds[2], ReleState3);
    delay(1000);
  }

  if (digitalRead(button4) == 0) {
    ReleState4 = !ReleState4;
    ReleControl(4, ReleState4);
    sendStateChangeToMaster(mapIds[3], ReleState4);
    delay(1000);
  }
}



void sendHello() {
  if (FirstMap == 0) {
    DynamicJsonDocument doc(256);
    doc["cmd"] = "hello";
    doc["slave_id"] = slave_id;
    String msg;
    serializeJson(doc, msg);
    udp.beginPacket(masterIP, masterPort);
    udp.print(msg);
    udp.endPacket();
  }
}

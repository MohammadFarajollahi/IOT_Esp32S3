#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <EEPROM.h>
#include <ArduinoJson.h>
#include <Preferences.h>

// ------------ API ------------
String apiGetUrl = "http://iot.pi8.ir/api/v2/device/get/ca356af3-b3eb-4083-a346-eff567a50f36";
String apiPostUrl = "https://iot.pi8.ir/api/v2/device/set/ca356af3-b3eb-4083-a346-eff567a50f36";

// --------- تنظیمات شبکه ---------
const char* ssid = "POCO M3";
const char* password = "amoSaeed";

// ---------- UDP ----------
WiFiUDP udp;
const unsigned int udpPort = 4210;

// ---------------- AP Mode ----------------
const char* ap_ssid = "MASTER-NET";
const char* ap_pass = "12345678";

// --------- ساختار داده Master ---------
struct ModuleInfo {
  int id;  // همان slug
  int active;
  String temp;  // می‌تواند خالی باشد
};

ModuleInfo* modules = nullptr;
int modulesCount = 0;

// --------- ساختار دستگاه ها (Master می‌داند چه slug برای هر slave است) ---------
struct Node {
  int slave_id;
  IPAddress ip;
  int port;
  int ids[20];  // لیست id هایی که این slave کنترل می‌کند
  int idCount;
};

Node nodes[10];
int nodeCount = 0;

// --------- حافظه EEPROM/Preferences ---------
Preferences prefs;

TimerHandle_t xTimer1sec;
volatile uint32_t counter = 0;
String SiteData;

int lastRead;
int lastSend;
int WaitForSend;


void vTimerCallback(TimerHandle_t xTimer) {
  ++lastSend;
  ++lastRead;
}


//////////////////////////////////////
#define RS485_TX_PIN 40  // TX
#define RS485_RX_PIN 41  // RX
#define RS485_DE_PIN 42  // DE (کنترل جهت روی RS485)
#define BAUDRATE 57600
// ---------- بافرها / متغیرها ----------
uint8_t timer_end_packet_recive;  // نگه‌داری برای سازگاری نام (استفاده نشده فعال)
uint8_t Main_Register[2000], Main_Register_last, fault_packet;
#define PACKET_TIMEOUT_MS 3
//************Adress HMI**********
#define device_id 0x00
#define Start_Adress 0x0100
#define Temp1_Adress 0x0110
#define Rele1_Adress 0x0120
#define Rele2_Adress 0x0130
#define Rotobat_Adress 0x0140
#define Temp2_Adress 0x0150
#define Rele3_Adress 0x0160
#define Rele4_Adress 0x0170
#define Rele5_Adress 0x0180
#define Rele6_Adress 0x0190
#define fan1_Adress 0x0200
#define coler1_Adress 0x0210
#define coler2_Adress 0x0220

int Rele1 = 37;
int Rele2 = 38;
int Rele3 = 36;

void setup() {
  Serial.begin(115200);
  pinMode(Rele1, OUTPUT);
  pinMode(Rele2, OUTPUT);
  digitalWrite(Rele1, 1);
  digitalWrite(Rele2, 0);
  prefs.begin("MAP", false);  // شروع Preferences
  Serial.println("Enter MAP JSON:");

  // 1️⃣ خواندن MAP از EEPROM و نمایش
  loadMapFromEEPROM();

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  //WiFi.begin("F3", "rakhsh70");
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());

  Serial.print("Gateway IP: ");
  Serial.println(WiFi.gatewayIP());

  Serial.print("DNS1: ");
  Serial.println(WiFi.dnsIP(0));

  Serial.print("DNS2: ");
  Serial.println(WiFi.dnsIP(1));

  delay(2000);

  // ---------------- 2: Start AP ----------------
  WiFi.softAP(ap_ssid, ap_pass);
  Serial.println("AP Started!");
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());  // همیشه 192.168.4.1
  udp.begin(udpPort);
  Serial.println("UDP Started on port " + String(udpPort));

  pinMode(RS485_DE_PIN, OUTPUT);
  digitalWrite(RS485_DE_PIN, LOW);  // ابتدا در حالت دریافت
    // پیکربندی Serial1 با پین‌های دلخواه (ESP32-S3)
  Serial1.begin(BAUDRATE, SERIAL_8N1, RS485_RX_PIN, RS485_TX_PIN);
  delay(10);

  internal_network_config();

  Serial.println("Modbus RTU Slave ready (ESP32-S3) ");
  Serial.printf("TX=%d RX=%d DE=%d Baud=%d\n", RS485_TX_PIN, RS485_RX_PIN, RS485_DE_PIN, BAUDRATE);

  // Task جدید بساز
  xTaskCreate(
    TaskBlink,    // تابع Task
    "BlinkTask",  // نام Task (برای دیباگ)
    8192,         // Stack Size
    NULL,         // داده ورودی (pvParameters)
    1,            // Priority
    NULL          // Handle (برای کنترل بعدی، الان نیاز نداریم)
  );

  // ساخت تایمر نرم‌افزاری 1 ثانیه
  xTimer1sec = xTimerCreate(
    "Timer1s",            // اسم
    pdMS_TO_TICKS(1000),  // پریود ۱۰۰۰ میلی‌ثانیه
    pdTRUE,               // Auto-reload
    NULL,                 // ID
    vTimerCallback        // تابع اجرا در هر تکرار
  );

  if (xTimer1sec != NULL) {
    xTimerStart(xTimer1sec, 0);
  } else {
    Serial.println("Timer create error!");
  }
}

void loop() {
  wifi_();
  Setting();
}

void TaskBlink(void* pvParameters) {
  // pvParameters می‌تونه داده به Task بده، الان ما ازش استفاده نمی‌کنیم
  while (1) {
    network();
    processUdpPacket();
    vTaskDelay(5 / portTICK_PERIOD_MS);
  }
}

// ---------- پردازش بسته UDP ----------
void processUdpPacket() {
  char msg[1024];
  int packetSize = udp.parsePacket();
  if (packetSize) {
    int len = udp.read(msg, 1024);
    msg[len] = '\0';
    Serial.println(msg);

    DynamicJsonDocument doc(1024);
    DeserializationError err = deserializeJson(doc, msg);
    if (!err) {
      //**************************map*********************
      String cmd = doc["cmd"];
      if (cmd == "DataRequest") {
        Serial.println("ok dodol");
        udp.beginPacket(udp.remoteIP(), udp.remotePort());
        udp.print(SiteData);
        udp.endPacket();
      }
      if (cmd == "hello") {
        int slave_id = doc["slave_id"];
        IPAddress ip = udp.remoteIP();
        int port = udp.remotePort();
        Serial.print("slave id:");
        Serial.println(slave_id);

        // بررسی وجود
        // bool exists = false;
        // for (int i = 0; i < nodeCount; i++) {
        //   if (nodes[i].slave_id == slave_id) {
        //     exists = true;
        //     break;
        //   }
        // }

        //   if (!exists) {

        nodes[nodeCount].slave_id = slave_id;
        nodes[nodeCount].ip = ip;
        nodes[nodeCount].port = port;
        nodeCount = slave_id;
        // لیست id های مربوطه باید از پیش تعریف شده باشد
        //loadIdsForSlave(nodeCount);  // تابعی که MAP ثابت را بارگذاری می‌کند
        sendMapToSlave(nodes[nodeCount]);

        nodeCount++;
        //}

        // پاسخ hello
        // udp.beginPacket(ip, port);
        // udp.print("{\"cmd\":\"ok\"}");
        // udp.endPacket();
      }

      if (cmd == "state_change") {
        int id = doc["id"];
        int value = doc["value"];
        String data = doc["data"];

        // آپدیت ماژول داخلی
        for (int i = 0; i < modulesCount; i++) {
          if (modules[i].id == id) {
            modules[i].id == id;
            modules[i].active = value;
            modules[i].temp = data;
            break;
          }
        }
        WaitForSend = 1;
        sendToServer();
      }

    } else {
      Serial.print("JSON Error: ");
      Serial.println(err.c_str());
    }
  }
}

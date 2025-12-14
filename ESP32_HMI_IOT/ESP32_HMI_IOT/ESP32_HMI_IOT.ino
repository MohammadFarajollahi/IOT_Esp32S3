#include <Arduino.h>
//////////////////wifi/////////////
#include <WiFi.h>
#include <WiFiUdp.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <EEPROM.h>
#include <ArduinoJson.h>

// ---------- UDP ----------
WiFiUDP udp;
const unsigned int udpPort = 4210;
// ---------- Static IP ----------
IPAddress local_IP(192, 168, 129, 10);
IPAddress gateway(192, 168, 197, 38);
IPAddress subnet(255, 255, 255, 0);
IPAddress dns1(192, 168, 197, 38);  // گوگل DNS
IPAddress dns2(0, 0, 0, 0);         // گوگل DNS دوم

IPAddress IpModem(1, 1, 1, 1);
int ModemPort;

// ---------------- AP Mode ----------------
const char* ap_ssid = "MASTER-NET";
const char* ap_pass = "12345678";

// ---------------- Pins ----------------
#define RELAY1 37
#define RELAY2 38
#define RELAY3 36
#define BUTTON_PIN 39  // دکمه فعال‌سازی AP

// ---------------- EEPROM ----------------
#define EEPROM_SIZE 256
#define SSID_ADDR 0
#define PASS_ADDR 64
#define MAX_SSID_LEN 64
#define MAX_PASS_LEN 64

// ---------------- Server URLs ----------------
// ------------ API ------------
String apiGetUrl = "http://iot.pi8.ir/api/v2/device/get/ca356af3-b3eb-4083-a346-eff567a50f36";
String apiPostUrl = "https://iot.pi8.ir/api/v2/device/set/ca356af3-b3eb-4083-a346-eff567a50f36";

// ------------ پایه رله ------------
#define RELAY_PIN 2  // GPIO2 (قابل تغییر)

// تایمرهای غیربلاکینگ
unsigned long lastRead = 0;
unsigned long lastSend = 0;
unsigned long lastTemp = 0;

// ---------------- Timings ----------------
const unsigned long WIFI_RETRY = 5000;
const unsigned long GET_INTERVAL = 1000;
const unsigned long POST_INTERVAL = 1000;

// ---------------- State ----------------
WebServer server(80);
bool apMode = false;
unsigned long buttonPressTime = 0;
unsigned long lastWiFiTry = 0;
unsigned long lastGet = 0;
unsigned long lastPost = 0;

String ssidStored = "";
String passStored = "";

char msg[1024];
//////////////////////////////////////
#define RS485_TX_PIN 40  // TX
#define RS485_RX_PIN 41  // RX
#define RS485_DE_PIN 42  // DE (کنترل جهت روی RS485)
#define BAUDRATE 57600
// ---------- بافرها / متغیرها ----------
uint8_t timer_end_packet_recive;  // نگه‌داری برای سازگاری نام (استفاده نشده فعال)
uint8_t Main_Register[2000], Main_Register_last, fault_packet;
int Rele1 = 37;
int Rele2 = 38;
int Rele3 = 36;
#define PACKET_TIMEOUT_MS 3
float tempC;
int sensorCount = 1;
#include <OneWire.h>
#include <DallasTemperature.h>
// پایه اتصال دیتا DS18B20
#define ONE_WIRE_BUS 4  // می‌تونی هر GPIO آزاد بگذاری

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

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

int count;
int count2;
float Temp1;

int readSiteData;  // shart khandan data az site
int SendState = 1;

int releState1;
int releChange1;

int releState2;
int releChange2;

int releChange3;
int releState3;

int releChange4;
int releState4;

int releChange5;
int releState5;

int releChange6;
int releState6;

int releChange7;
int releState7;

int releChange8;
int releState8;

int releChange9;
int releState9;

int releChange10;
int releState10;



TimerHandle_t xTimer1sec;
volatile uint32_t counter = 0;
String SiteData;

void vTimerCallback(TimerHandle_t xTimer) {
  ++lastSend;
  ++lastRead;
}


/////////////////////////////jason/////////////////////
struct DeviceInfo {
  int id;
  String name;
  int status;
  String last_connection_at;
};

struct ModuleInfo {
  int id;
  String name;
  String slug;
  String type;
  int active;
  String temp;
};

DeviceInfo device;
ModuleInfo* modules = nullptr;
int modulesCount = 0;

// ---------- setup و loop ----------
void setup() {
  Serial.begin(115200);
  delay(50);
  pinMode(Rele1, OUTPUT);
  pinMode(Rele2, OUTPUT);
  pinMode(RS485_DE_PIN, OUTPUT);
  digitalWrite(RS485_DE_PIN, LOW);  // ابتدا در حالت دریافت
  digitalWrite(Rele1, 0);           // ابتدا در حالت دریافت
  digitalWrite(Rele2, 0);           // ابتدا در حالت دریافت
  digitalWrite(Rele3, 0);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  sensors.begin();

  // تعداد سنسورهای متصل
  Serial.print("تعداد سنسورها: ");
  Serial.println(sensors.getDeviceCount());

  ///////////wfi//////////
  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(RELAY1, LOW);
  digitalWrite(RELAY2, LOW);
  digitalWrite(RELAY3, LOW);

  EEPROM.begin(EEPROM_SIZE);

  loadCredentials();  // ALWAYS read WiFi from EEPROM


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
    4096,         // Stack Size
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
  TempSensor();
}

void TaskBlink(void* pvParameters) {
  // pvParameters می‌تونه داده به Task بده، الان ما ازش استفاده نمی‌کنیم
  while (1) {
    network();
    processUdpPacket();
    hmi();
    vTaskDelay(5 / portTICK_PERIOD_MS);
  }
}


// ---------- پردازش بسته UDP ----------
void processUdpPacket() {
  int packetSize = udp.parsePacket();
  if (packetSize) {

    int len = udp.read(msg, 1024);
    msg[len] = '\0';
    //Serial.println(msg);
   // Serial.print("Input Ip:");
    //Serial.println(udp.remoteIP());

    //*********************************************************
    //**************                        *******************
    //                      b4a request
    //**************                        *******************
    //*********************************************************
    B4ACheck();
    SlaveCheck();

    DynamicJsonDocument doc(1024);
    DeserializationError err = deserializeJson(doc, msg);
    if (!err) {
      if (doc.containsKey("id")) {
        String reply = "{\"cmd\":\"ok\"}";
        udp.beginPacket(udp.remoteIP(), udp.remotePort());
        if (releState1 == 1) udp.print("lamp1_on");
        if (releState1 == 0) udp.print("lamp1_off");
        udp.endPacket();
      }

      if (doc.containsKey("cmd")) {
        String cmd = doc["cmd"];

        if (cmd == "Out1 On") {
          digitalWrite(RELAY1, 1);
          releState1 = 1;
          releChange1 = 1;
          SendState = 0;
          lastRead = 0;
          lastSend = 0;
          int_register_send(releState1, Rele1_Adress);
        }

        if (cmd == "Out1 Off") {
          releState1 = 0;
          digitalWrite(RELAY1, 0);
          releChange1 = 1;
          SendState = 0;
          lastRead = 0;
          lastSend = 0;
          int_register_send(releState1, Rele1_Adress);
        }
        //       // جواب به B4A
        String reply = "{\"cmd\":\"ok\"}";
        udp.beginPacket(udp.remoteIP(), udp.remotePort());
        udp.print(reply);
        udp.endPacket();
      }
    } else {
      // Serial.print("JSON Error: ");
      // Serial.println(err.c_str());
    }
  }
}

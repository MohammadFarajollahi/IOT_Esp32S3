#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <EEPROM.h>
#include <ArduinoJson.h>
#include <Preferences.h>

//***lan***
#include <SPI.h>
#include <ETH.h>
#include "TransportProtocol.h"

#define MAX_CLIENTS 5

#define W5500_CS 36
#define W5500_RST 37

#define SPI_SCK 12
#define SPI_MISO 13
#define SPI_MOSI 11

IPAddress ip(192, 168, 10, 2);
IPAddress gateway(192, 168, 10, 1);
IPAddress subnet(255, 255, 255, 0);

NetworkServer server(5000);
NetworkClient clients[MAX_CLIENTS];
unsigned long clientLastActivity[MAX_CLIENTS] = { 0 };  // Timestamp of last activity per client

uint16_t lastSeq = 0;

static bool eth_connected = false;

const unsigned long CLIENT_TIMEOUT = 60000UL;  // 5 seconds inactivity timeout
unsigned long lastLinkCheck = 0;
const unsigned long LINK_CHECK_INTERVAL = 1500;  // Check link every 1 second

// ------------ API ------------
String apiGetUrl = "http://iot.pi8.ir/api/v2/device/get/ca356af3-b3eb-4083-a346-eff567a50f36";
String apiPostUrl = "https://iot.pi8.ir/api/v2/device/set/ca356af3-b3eb-4083-a346-eff567a50f36";

// --------- تنظیمات شبکه ---------
const char* ssid = "Irancell-FD-i40-B1-9B9E";
const char* password = "CE7AB6B7";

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
#define RS485_TX_PIN 1   // TX
#define RS485_RX_PIN 2   // RX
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
#define LanMode_Adress 0x0230
#define Save_Adress 0x0240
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
int readSiteData;
int Rele1 = 21;
int Rele2 = 47;
int Rele3 = 35;
int Rele4 = 45;

int mapIds[20];
int mapIds2[20];
int CountReleNumber;
int WaitSend;

struct SlaveModule {
  int id;
  int active;
  int slug2;
  String temp;
};

SlaveModule modules1[50];  // فرضا max 50 ماژول

int mapCount;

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

int ChangeServerData;

//*****STM32*****
HardwareSerial hwSerial(2);
int timeCount;
String ReadString;
uint16_t seq;
bool LanMode = false;


//**********************LAN*********************

// Ethernet event handler
void onEthEvent(arduino_event_id_t event, arduino_event_info_t info) {
  switch (event) {
    case ARDUINO_EVENT_ETH_START:
      Serial.println("ETH Started");
      ETH.setHostname("esp32-master");
      break;
    case ARDUINO_EVENT_ETH_CONNECTED:
      Serial.println("ETH Connected");
      break;
    case ARDUINO_EVENT_ETH_GOT_IP:
      Serial.println("ETH Got IP");
      Serial.println(ETH.localIP());
      eth_connected = true;
      server.begin();
      break;
    case ARDUINO_EVENT_ETH_DISCONNECTED:
      Serial.println("ETH Disconnected");
      eth_connected = false;
      closeAllClients();
      break;
    case ARDUINO_EVENT_ETH_STOP:
      Serial.println("ETH Stopped");
      eth_connected = false;
      break;
    default:
      break;
  }
}

// Close all clients and reset activity timestamps
void closeAllClients() {
  for (int i = 0; i < MAX_CLIENTS; i++) {
    if (clients[i]) {
      clients[i].stop();
      clientLastActivity[i] = 0;
      Serial.print("Closed client slot: ");
      Serial.println(i);
    }
  }
}


void setup() {
  Serial.begin(115200);

  prefs.begin("MAP", false);  // شروع Preferences
  Serial.println("Enter MAP JSON:");
  // 1️⃣ خواندن MAP از EEPROM و نمایش
  loadMapFromEEPROM();
  ReadLanModeEEprom();

  if (LanMode == true) {
    Serial.println("Start Lan Mode...");

    pinMode(W5500_RST, OUTPUT);
    digitalWrite(W5500_RST, LOW);
    delay(200);
    digitalWrite(W5500_RST, HIGH);
    delay(500);

    Network.onEvent(onEthEvent);

    SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, W5500_CS);

    ETH.begin(ETH_PHY_W5500, 1, W5500_CS, -1, W5500_RST, SPI);  // PHY_ADDR=1 (adjust if needed)

    ETH.config(ip, gateway, subnet, gateway);

    Serial.println("MASTER READY - Waiting for ETH link...");
  }

  hwSerial.begin(9600, SERIAL_8N1, 8, 18);  //(rx,tx)
  pinMode(Rele1, OUTPUT);
  pinMode(Rele2, OUTPUT);
  pinMode(Rele3, OUTPUT);
  pinMode(Rele4, OUTPUT);

  //if (LanMode == false) {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  //WiFi.begin("F3", "rakhsh70");
  Serial.print("Connecting");
  // while (WiFi.status() != WL_CONNECTED) {
  //   delay(500);
  //   Serial.print(".");
  // }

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
  //}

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

  hwSerial.println("Check Stm32");
}

void loop() {
  wifi_();
  if (LanMode == false) processUdpPacket();
  if (LanMode == true) {
    // Manual link check to detect disconnects if event misses it
    if (millis() - lastLinkCheck > LINK_CHECK_INTERVAL) {
      lastLinkCheck = millis();
      if (!ETH.linkUp()) {
        if (eth_connected) {
          Serial.println("Manual detect: ETH link down");
          eth_connected = false;
          closeAllClients();
        }
      } else {
        if (!eth_connected) {
          Serial.println("Manual detect: ETH link up");
          eth_connected = true;
          server.begin();
        }
      }
    }

    if (!eth_connected) {
      delay(500);
      return;
    }
    checkNewClients();
    handleClients();
  }
  Setting();
  HMICheck();
}

void TaskBlink(void* pvParameters) {
  // pvParameters می‌تونه داده به Task بده، الان ما ازش استفاده نمی‌کنیم
  while (1) {
    network();
    hmi();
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

        nodes[nodeCount].slave_id = slave_id;
        nodes[nodeCount].ip = ip;
        nodes[nodeCount].port = port;
        nodeCount = slave_id;
        sendMapToSlave(nodes[nodeCount]);

        nodeCount++;
      }


      //**************************************Change Srate Send To Server****************************
      //**************************************Change Srate Send To Server****************************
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
        sendToServer2(id, value, data);
      }

    } else {
      Serial.print("JSON Error: ");
      Serial.println(err.c_str());
    }
  }
}



//--------------------------------lan------------------------------------------


// Accept new clients
void checkNewClients() {
  NetworkClient newClient = server.available();
  if (newClient) {
    int freeSlot = -1;
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (!clients[i] || !clients[i].connected()) {
        freeSlot = i;
        break;
      }
    }

    if (freeSlot != -1) {
      if (clients[freeSlot]) clients[freeSlot].stop();
      clients[freeSlot] = newClient;
      clientLastActivity[freeSlot] = millis();
      Serial.print("Slave Connected - Slot: ");
      Serial.println(freeSlot);
    } else {
      // No free slots: reject new client
      newClient.stop();
      Serial.println("No free slots for new client - Rejected");
    }
  }
}



//--------------------------------

// Handle clients with timeout
void handleClients() {
  for (int i = 0; i < MAX_CLIENTS; i++) {
    if (clients[i] && clients[i].connected()) {
      if (clients[i].available()) {
        String packet = "";
        unsigned long timeout = millis() + 1000;
        while (millis() < timeout && !packet.endsWith("#")) {
          if (clients[i].available()) {
            packet += (char)clients[i].read();
          }
        }

        if (packet.endsWith("#")) {
          uint16_t seq;
          String type;
          String payload;

          if (parsePacket(packet, seq, type, payload)) {
            Serial.println("Payload:");
            Serial.println(payload);
            // String ack = buildPacket(seq, "ACK", "OK");
            // clients[i].print(ack);
            //*********json Read*******
            char msg[1024];
            //msg = payload.c_str();
            payload.toCharArray(msg, 1024);
            DynamicJsonDocument doc(1024);
            DeserializationError err = deserializeJson(doc, msg);
            if (!err) {
              //**************************map*********************
              String cmd = doc["cmd"];

              if (cmd == "PING") {
                clientLastActivity[i] = millis();
                Serial.println("PING received → activity updated");
              }

              if (cmd == "DataRequest") {
                Serial.println("DataRequest...");
                String packet = buildPacket(seq++, "DATA", SiteData);
                clients[i].println(packet);
              }

              if (cmd == "hello") {
                int slave_id = doc["slave_id"];
                Serial.print("slave id:");
                Serial.println(slave_id);

                nodes[nodeCount].slave_id = slave_id;
                nodes[nodeCount].ip = ip;
                //nodes[nodeCount].port = port;
                nodeCount = slave_id;

                //sendMapToSlave(nodes[nodeCount]);
                DynamicJsonDocument doc(512);
                doc["cmd"] = "map";
                doc["slave_id"] = nodes[nodeCount].slave_id;
                JsonArray arr = doc.createNestedArray("ids");

                for (int i = 0; i < nodes[nodeCount].idCount; i++) {
                  arr.add(nodes[nodeCount].ids[i]);
                }
                String output;
                serializeJson(doc, output);
                Serial.println(output);

                String packet = buildPacket(seq++, "DATA", output);
                clients[i].println(packet);

                nodeCount++;
              }


              //**************************************Change Srate Send To Server****************************
              //**************************************Change Srate Send To Server****************************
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
                sendToServer2(id, value, data);
              }

            } else {
              Serial.print("JSON Error: ");
              Serial.println(err.c_str());
            }

            // Update last activity
            clientLastActivity[i] = millis();
          } else {
            Serial.println("Invalid packet received");
          }
        } else {
          Serial.println("Incomplete/timeout packet");
          while (clients[i].available()) clients[i].read();
        }
      } else {
        // Check for inactivity timeout
        // if (millis() - clientLastActivity[i] > CLIENT_TIMEOUT) {
        //   Serial.print("Client timeout - Slot: ");
        //   Serial.println(i);
        //   clients[i].stop();
        //   clientLastActivity[i] = 0;
        // }
        if (millis() - clientLastActivity[i] > CLIENT_TIMEOUT) {
          Serial.printf("Client timeout (idle >60s) - Slot: %d\n", i);
          clients[i].stop();
          clientLastActivity[i] = 0;
        }
      }
    } else if (clients[i]) {
      clients[i].stop();
      clientLastActivity[i] = 0;
      Serial.print("Slave Disconnected - Slot: ");
      Serial.println(i);
    }
  }
}

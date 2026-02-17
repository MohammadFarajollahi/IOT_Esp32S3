

#include <WiFi.h>
#include <WiFiUdp.h>
#include <ArduinoJson.h>
#include <Preferences.h>

//*******************lan*****************
#include <SPI.h>
#include <Ethernet.h>

#define W5500_CS 36
#define W5500_RST 37

#define SPI_SCK 12
#define SPI_MISO 13
#define SPI_MOSI 11


byte mac[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0x01 };
IPAddress ip(192, 168, 1, 200);  // آی پی سرور
EthernetServer server(5000);

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

SemaphoreHandle_t spiMutex;
//********************tft*************
#include <lvgl.h>
#include <SPI.h>
#include <TFT_eSPI.h>
TFT_eSPI tft = TFT_eSPI();
static const uint16_t screenWidth = 480;
static const uint16_t screenHeight = 320;
static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[screenWidth * screenHeight / 10];
void my_disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p) {
  uint32_t w = (area->x2 - area->x1 + 1);
  uint32_t h = (area->y2 - area->y1 + 1);
  tft.startWrite();
  tft.setAddrWindow(area->x1, area->y1, w, h);
  tft.pushColors((uint16_t *)&color_p->full, w * h, true);
  //tft.writePixels((lgfx::rgb565_t *)&color_p->full, w * h);
  tft.endWrite();
  lv_disp_flush_ready(disp_drv);
}
void my_touchpad_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data) {
  uint16_t touchX, touchY;
  bool touched = tft.getTouch(&touchX, &touchY);
  if (!touched) {
    data->state = LV_INDEV_STATE_REL;
  } else {
    data->state = LV_INDEV_STATE_PR;
    data->point.x = touchX;
    data->point.y = touchY;
  }
}

#define BTN_COUNT 8

bool outputState[BTN_COUNT] = { 0 };
uint8_t buttonMode = 0;  // 0 = Switch | 1 = Button

// ساعت
uint8_t hour = 12, minute = 0, second = 0;

// روشنایی
uint8_t brightness = 200;

// آبجکت‌ها
lv_obj_t *btnObj[BTN_COUNT];
lv_obj_t *labelClock;
lv_obj_t *screenMain, *screen2, *screenSettings;
#define BTN_W 140
#define BTN_H 70

lv_obj_t *settingsSidebar;
lv_obj_t *settingsContent;

lv_obj_t *labelTemp;

char btnNames[BTN_COUNT][16];
uint8_t currentEditBtn = 0;
int GotoSetting;
int UiButtonSet;
bool slaveMode = false;
bool prefsReady = false;
bool LanMode = false;
int OutSelect;
int DataCount;
int mapIdsData[20];
//********************************************************************************

//***temp
#include <OneWire.h>
#include <DallasTemperature.h>
#define ONE_WIRE_BUS 4
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
float roomTemp = 0.0;
uint32_t lastTempRead = 0;

// ---------- WiFi ----------
const char *ssid = "MASTER-NET";
const char *password = "12345678";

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
int TempTime;
int ResetTime;
TimerHandle_t xTimer1sec;


// int button1 = 35;
// int button2 = 36;
// int button3 = 37;
// int button4 = 38;

int rele1 = 15;
int rele2 = 16;
int rele3 = 17;
int rele4 = 18;
int rele5 = 8;
int rele6 = 7;

int LcdBackLight = 14;
#define PWM_PIN 14
#define PWM_FREQ 10000
#define PWM_RESOLUTION 8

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

int ConnectionCountReset;

int WaitSend;
String SiteData;
int timehu;
int RoomHu;

int ReleData[10];
int DataSave[50];  // دیتاهایی که قرار ارسال بشه

void updateTemperature() {
  if (TempTime >= 5) {
    TempTime = 0;
    sensors.requestTemperatures();
    roomTemp = sensors.getTempCByIndex(0);
    DataSave[0] = (int)roomTemp;  // اولین دیتا مربوط به دما
    //DataSave[0] = round(roomTemp);
    ReleData[0] = 1;
    updateTempUI();
    Serial.print("Temp:");
    Serial.println(roomTemp);
  }
}

void updaterotobat() {
  if (timehu >= 5) {
    timehu = 0;
    RoomHu = 60;
    ReleData[1] = 1;
    DataSave[1] = RoomHu;  //دیتا دوم
  }
}

int FirstData;
int DataRequestCount;
int DataRequestTimer;
int DataSendToSite;


void vTimerCallback(TimerHandle_t xTimer) {
  ++timeSend;
  ++ResetTime;
  ++TempTime;
  ++timehu;
  ++DataSendToSite;
  if (DataRequestCount == 1) ++DataRequestTimer;
  if (ResetTime > 300) {
    //ESP.restart();
  }
}

void setup() {
  Serial.begin(115200);
  LoadFromEEprom();
  loadSlaveMode();
  loadLanMode();
  loadButtonNames();

  spiMutex = xSemaphoreCreateMutex();


  //***LVGL***
  String LVGL_Arduino = "Hello Arduino! ";
  LVGL_Arduino += String('V') + lv_version_major() + "." + lv_version_minor() + "." + lv_version_patch();

  Serial.println(LVGL_Arduino);
  Serial.println("I am LVGL_Arduino");


  tft.begin();        /* TFT init */
  tft.setRotation(1); /* Landscape orientation, flipped */
  // uint16_t calData[] = { 239, 203, 175, 3880, 3777, 210, 3870, 3885 };
  // //tft.setTouchCalibrate(calData);
  // lv_init();
  // lv_disp_draw_buf_init(&draw_buf, buf, NULL, screenWidth * screenHeight / 10);
  // static lv_disp_drv_t disp_drv;
  // lv_disp_drv_init(&disp_drv);
  // disp_drv.hor_res = screenWidth;
  // disp_drv.ver_res = screenHeight;
  // disp_drv.flush_cb = my_disp_flush;
  // disp_drv.draw_buf = &draw_buf;
  // lv_disp_drv_register(&disp_drv);
  // static lv_indev_drv_t indev_drv;
  // lv_indev_drv_init(&indev_drv);
  // indev_drv.type = LV_INDEV_TYPE_POINTER;
  // indev_drv.read_cb = my_touchpad_read;
  // lv_indev_drv_register(&indev_drv);

  // create_settings();
  // create_screen2();
  // create_main_screen();
  // lv_scr_load(screenMain);
  // lv_obj_set_style_bg_color(lv_scr_act(), lv_color_white(), 0);
  // lv_obj_set_style_bg_opa(lv_scr_act(), LV_OPA_COVER, 0);
  //****************************************

  sensors.begin();
  pinMode(rele1, OUTPUT);
  pinMode(rele2, OUTPUT);
  pinMode(rele3, OUTPUT);
  pinMode(rele4, OUTPUT);
  pinMode(rele5, OUTPUT);
  pinMode(rele6, OUTPUT);
  // pinMode(LcdBackLight, OUTPUT);

  //  digitalWrite(LcdBackLight, 1);
  ledcAttach(PWM_PIN, PWM_FREQ, PWM_RESOLUTION);
  ledcWrite(PWM_PIN, 256);  // شدت نور


  // pinMode(button1, INPUT_PULLUP);
  // pinMode(button2, INPUT_PULLUP);
  // pinMode(button3, INPUT_PULLUP);
  // pinMode(button4, INPUT_PULLUP);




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

  if (LanMode == true) {
    pinMode(W5500_RST, OUTPUT);
    digitalWrite(W5500_RST, LOW);
    delay(100);
    digitalWrite(W5500_RST, HIGH);
    delay(100);

    SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, W5500_CS);
    Ethernet.init(W5500_CS);

    Ethernet.begin(mac, ip);
    server.begin();

    Serial.print("Server IP: ");
    Serial.println(Ethernet.localIP());
  }

  if (LanMode == false) {
    WiFi.begin(ssid, password);
    Serial.print("Connecting");
    // while (WiFi.status() != WL_CONNECTED) {
    //   delay(500);
    //   Serial.print(".");
    // }
    Serial.println("\nWiFi Connected. IP: " + WiFi.localIP().toString());
    udp.begin(4210);
    Serial.println("UDP Started for Master");
  }


  DataRequestCount = 1;
  DataRequestTimer = 150;
  DataSendToSite = 50;
  //SPI.beginTransaction(SPISettings(10000000, MSBFIRST, SPI_MODE0));
}




//*****************************************************************
//                         Main Loop
//****************************************************************
void loop() {
  digitalWrite(W5500_CS, HIGH);
  if (xSemaphoreTake(spiMutex, portMAX_DELAY)) {

    //lv_timer_handler(); /* let the GUI do its work */
    tft.fillScreen(TFT_BLACK);
    tft.drawString("Hello", 10, 10);
    xSemaphoreGive(spiMutex);
  }

  delay(10);
  // updateClock();
  // updateTemperature();
  // updaterotobat();

  if (timeSend >= 3) {
    WaitSend = 0;
    timeSend = 0;
    if (LanMode == false) {
      sendHello();
      DataRequest();
      ensureWiFiConnected();
    }
  }
  if (LanMode == true) {
    digitalWrite(3, HIGH);
    digitalWrite(9, HIGH);
    if (xSemaphoreTake(spiMutex, portMAX_DELAY)) {
      EthernetClient client = server.available();

      if (client) {
        Serial.println("Client Connected");

        while (client.connected()) {
          if (client.available()) {
            String data = client.readStringUntil('\n');
            Serial.print("Received: ");
            Serial.println(data);

            // ارسال پاسخ
            client.println("OK");
          }
        }

        client.stop();
        Serial.println("Client Disconnected");
      }


      xSemaphoreGive(spiMutex);
    }
  }

  //if (GotoSetting == 0 && LanMode == false) handleUdpSlave();

  //*****************************Data Send**********************
  // if (DataSendToSite >= 60) {
  //   DataSendToSite = 0;
  //   int DataCount = 0;
  //   for (int j = 0; j < mapCount; j++) {
  //     if (mapIds[j] == mapIdsData[j]) {

  //       Serial.print("Data Send to site:");
  //       Serial.println(mapIdsData[j]);
  //       Serial.print("Data:");
  //       Serial.println(DataSave[DataCount]);
  //       sendStateChangeToMaster2(mapIdsData[j], ReleData[DataCount], DataSave[DataCount]);
  //       ++DataCount;
  //     }
  //   }
  // }

  //*******Ui Button*******
  if (UiButtonSet == 1) {
    DataRequestTimer = 0;
    ReleState1 = outputState[0];
    ReleState2 = outputState[1];
    ReleState3 = outputState[2];
    ReleState4 = outputState[3];
    ReleState5 = outputState[4];
    ReleState6 = outputState[5];
    ReleState7 = outputState[6];
    ReleState8 = outputState[7];
    ReleControl(1, ReleState1);
    ReleControl(2, ReleState2);
    ReleControl(3, ReleState3);
    ReleControl(4, ReleState4);

    Serial.print("OutSelect");
    Serial.println(OutSelect);

    if (OutSelect == 0) sendStateChangeToMaster2(mapIds[0], ReleState1, 0);
    if (OutSelect == 1) sendStateChangeToMaster2(mapIds[1], ReleState2, 0);
    if (OutSelect == 2) sendStateChangeToMaster2(mapIds[2], ReleState3, 0);
    if (OutSelect == 3) sendStateChangeToMaster2(mapIds[3], ReleState4, 0);
    //if(OutSelect = 4)sendStateChangeToMaster2(mapIds[4], ReleState4);

    WaitSend = 1;
    timeSend = 0;
    UiButtonSet = 0;
  }

  //*******button*******
  // if (digitalRead(button1) == 0) {
  //   DataRequestTimer = 0;
  //   ReleState1 = !ReleState1;
  //   ReleControl(1, ReleState1);
  //   sendStateChangeToMaster2(mapIds[0], ReleState1, 0);
  //   delay(250);
  //   WaitSend = 1;
  //   timeSend = 0;
  // }

  // if (digitalRead(button2) == 0) {
  //   DataRequestTimer = 0;
  //   ReleState2 = !ReleState2;
  //   ReleControl(2, ReleState2);
  //   sendStateChangeToMaster2(mapIds[1], ReleState2, 0);
  //   delay(250);
  // }

  // if (digitalRead(button3) == 0) {
  //   DataRequestTimer = 0;
  //   ReleState3 = !ReleState3;
  //   ReleControl(3, ReleState3);
  //   sendStateChangeToMaster2(mapIds[2], ReleState3, 0);
  //   delay(250);
  // }

  // if (digitalRead(button4) == 0) {
  //   DataRequestTimer = 0;
  //   ReleState4 = !ReleState4;
  //   ReleControl(4, ReleState4);
  //   sendStateChangeToMaster2(mapIds[3], ReleState4, 0);
  //   delay(250);
  // }
  delay(1);
}


void DataRequest() {  // درخواست دیتا از سایت
  if (DataRequestCount == 1 && DataRequestTimer >= 150) {
    DataRequestTimer = 0;
    DynamicJsonDocument doc(1024);
    doc["cmd"] = "DataRequest";
    doc["slave_id"] = slave_id;
    String msg;
    serializeJson(doc, msg);
    udp.beginPacket(masterIP, masterPort);
    udp.print(msg);
    udp.endPacket();
  }
}

//*********************************************************************
void sendHello() {  // برای دریافت دیتای map
  if (FirstMap == 0) {
    Serial.println("Get Maps...");
    DynamicJsonDocument doc(1024);
    doc["cmd"] = "hello";
    doc["slave_id"] = slave_id;
    String msg;
    serializeJson(doc, msg);
    udp.beginPacket(masterIP, masterPort);
    udp.print(msg);
    udp.endPacket();
  }
}

//******check connecton*******
void ensureWiFiConnected() {
  //if(ConnectionCountReset >= 120)ESP.restart();
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.println("WiFi Lost! Reconnecting...");
  ++ConnectionCountReset;

  WiFi.disconnect();
  WiFi.begin(ssid, password);

  //unsigned long t = millis();
  // while (WiFi.status() != WL_CONNECTED && millis() - t < 8000) {
  //   delay(250);
  //   Serial.print(".");
  // }

  if (WiFi.status() == WL_CONNECTED) {
    ConnectionCountReset = 0;
    Serial.println("\nReconnected!");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nReconnect failed!");
  }
}

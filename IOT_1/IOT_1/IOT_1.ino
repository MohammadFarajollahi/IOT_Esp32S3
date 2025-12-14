// #include <SPI.h>
// #include <TFT_eSPI.h>
// TFT_eSPI tft = TFT_eSPI();  // Invoke custom library
#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <Preferences.h>
#include <ArduinoJson.h>
#define BUTTON_PIN 32     // شماره پین دکمه
Preferences preferences;  // برای ذخیره‌سازی دائمی داده‌ها
String id = "http://iot.pi8.ir/api/v2/device/get/9558d1bc-8840-43f1-8872-66ea69224c42";
int buttonPin = 32;
int rele = 4;
int led_net = 26;
int avcc = 12;
int led_wifi = 33;

int connect;
int readDataCount;
int wifiReset;
int wifiReset_count;
int CheckCount;
int connectError;
int reset_;
int hang;
int watchdog_timer;
int ErrorReciveData;
int errorrecive;
int firstRegister;


int active;

// سرور وب برای حالت AP
WebServer server(80);

// اطلاعات وای‌فای
String ssid = "";
String password = "";

//TIMER
hw_timer_t *timer = NULL;       // اشاره‌گر به تایمر
volatile uint32_t seconds = 0;  // شمارنده ثانیه
// تابع وقفه تایمر
void IRAM_ATTR onTimer() {
  if (connect == 0) digitalWrite(led_wifi, !digitalRead(led_wifi));
  if (ErrorReciveData == 1) {
    digitalWrite(led_net, !digitalRead(led_net));
    ++errorrecive;
    if (errorrecive >= 120 && firstRegister == 0) ESP.restart();
  }
  if (connect == 1) ++readDataCount;
  ++CheckCount;
  if (connect == 0) {
    ++connectError;
    if (connectError >= 60 && firstRegister == 0) ESP.restart();
  }
  if (wifiReset == 1) ++wifiReset_count;


  //watchdog
  //*****WATCHDOG*****
  if (reset_ == 0) {
    // ESP.wdtFeed();
    // ESP.wdtFeed();
    // ESP.wdtDisable();
  }

  if (firstRegister == 0) ++watchdog_timer;
  if (watchdog_timer >= 120) ESP.restart();
}




// void connectToWiFi() {
//   WiFi.begin(ssid.c_str(), password.c_str());
//   Serial.print("Connecting to WiFi");

//   int attempts = 0;
//   while (WiFi.status() != WL_CONNECTED && attempts < 20) {
//     delay(1000);
//     Serial.print(".");
//     attempts++;
//   }

//   if (WiFi.status() == WL_CONNECTED) {
//     Serial.println("\nConnected!");
//     Serial.print("IP Address: ");
//     Serial.println(WiFi.localIP());

//     // دریافت داده از سایت
//     HTTPClient http;
//     http.begin("http://salirdev.ir/iot/api.php?id=C1001");  // آدرس سایت را وارد کنید
//     int httpResponseCode = http.GET();

//     if (httpResponseCode > 0) {
//       String payload = http.getString();
//       Serial.println("Data from website:");
//       Serial.println(payload);
//     } else {
//       Serial.print("Error in HTTP request: ");
//       Serial.println(httpResponseCode);
//     }
//     http.end();
//   } else {
//     Serial.println("\nFailed to connect to WiFi.");
//   }
// }



void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(115200);
  // tft.init();
  // tft.fillScreen(TFT_WHITE);
  // tft.setTextColor(TFT_BLACK, TFT_WHITE);
  // tft.setCursor(48, 20, 6);
  // tft.setTextFont(2);
  // tft.println("Wifi:ESP32-AP");
  // tft.setCursor(40, 40, 6);
  // tft.setTextFont(2);
  // tft.println("Pass:12345678");
  // tft.setCursor(30, 60, 6);
  // tft.setTextFont(2);
  // tft.println("Ip:192.168.4.1");
  // tft.setTextFont(4);
  // tft.print(" km");
  // tft.setCursor(20, 95, 6);
  // tft.print("0:12:30");
  // tft.setTextFont(4);
  // tft.print(" h");
  // tft.setCursor(45, 150, 6);
  // tft.print("10.5");
  // tft.setTextFont(4);
  // tft.print(" km/h");


  //TIMER
  timer = timerBegin(0, 80, true);              // تایمر 0، تقسیم‌کننده 80 (1 میکروثانیه)
  timerAttachInterrupt(timer, &onTimer, true);  // اتصال وقفه
  timerAlarmWrite(timer, 1000000, true);        // وقفه هر 1,000,000 میکروثانیه (1 ثانیه)
  timerAlarmEnable(timer);


  pinMode(rele, OUTPUT);
  pinMode(led_net, OUTPUT);
  pinMode(led_wifi, OUTPUT);

  preferences.begin("WiFiCreds", false);

  if (digitalRead(BUTTON_PIN) == LOW) {
    firstRegister = 1;
    // اگر دکمه فشار داده شود، وارد حالت AP شو
    Serial.println("Button Pressed: Starting Access Point...");
    startAccessPoint();
  } else {
    // تلاش برای اتصال به وای‌فای ذخیره‌شده
    ssid = preferences.getString("ssid", "");
    password = preferences.getString("password", "");

    if (ssid == "") {
      Serial.println("No saved WiFi credentials. Starting AP...");
      startAccessPoint();
    } else {
      Serial.println("Connecting to saved WiFi...");
      WiFi.begin(ssid.c_str(), password.c_str());
    }
  }

  Serial.println("");
  Serial.println("Start program...");

  Serial.print("wifi:");
  Serial.println(ssid);
  Serial.print("pass:");
  Serial.print(password);

  // if (firstRegister == 0) {
  //   delay(1000);
  //   if (WiFi.status() != WL_CONNECTED) {
  //     tft.setCursor(30, 80, 3);
  //     tft.setTextFont(2);
  //     tft.println("WiFi Disconnected");
  //     Serial.println("WiFi Disconnected");
  //     WiFi.disconnect();
  //     delay(2000);
  //     WiFi.begin(ssid, password);
  //     connect = 0;
  //   }
  // }

  WiFi.begin(ssid, password);
}

void loop() {

  readData();
  wifiConnect();
  reset_micro();
}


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

void loadCredentials() {

  ssidStored = readFromEEPROM(SSID_ADDR, MAX_SSID_LEN);
  passStored = readFromEEPROM(PASS_ADDR, MAX_PASS_LEN);

  Serial.print("Stored SSID: ");
  Serial.println(ssidStored);
  Serial.print("Stored Pass: ");
  Serial.println(passStored);

  if (ssidStored.length() == 0) {
    Serial.println("NO SSID → Going AP");
    startAP();
    return;
  }

  // WiFi.config(local_IP, gateway, subnet, dns1, dns2);
  WiFi.mode(WIFI_STA);



  WiFi.begin(ssidStored.c_str(), passStored.c_str());
  //WiFi.begin("F3", "rakhsh70");
  Serial.print("Connecting");
  int timeout = 0;
  while (WiFi.status() != WL_CONNECTED && timeout < 30) {
    delay(500);
    Serial.print(".");
    timeout++;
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

  //WiFi.config(local_IP, WiFi.gatewayIP(), subnet, WiFi.dnsIP(0), WiFi.dnsIP(1));

  delay(2000);

  // ---------------- 2: Start AP ----------------
  WiFi.softAP(ap_ssid, ap_pass);
  Serial.println("AP Started!");
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());  // همیشه 192.168.4.1
  udp.begin(udpPort);
  Serial.println("UDP Started on port " + String(udpPort));
}

void ensureWiFiConnected() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.println("WiFi Lost! Reconnecting...");

  WiFi.disconnect();
  WiFi.begin(ssidStored.c_str(), passStored.c_str());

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
    SiteData = payload;
    parseServerJson(SiteData);

    // StaticJsonDocument<1536> doc;

    // if (deserializeJson(doc, payload)) {
    //   Serial.println("JSON ERR");
    //   return;
    // }

    // JsonArray modules = doc["modules"];

    // for (JsonObject mod : modules) {
    //   const char* type = mod["type"];
    //   int active = mod["active"];
    //   const char* data = mod["data"];
    //   const char* slug = mod["slug"];

    //   if (releChange1 == 0 && releChange2 == 0 && releChange3 == 0 && SendState == 1) {

    //     if (strcmp(type, "lamp") == 0) {
    //       if (strcmp(slug, "1") == 0) {
    //         digitalWrite(RELAY1, active ? HIGH : LOW);
    //         Serial.println(active ? "Lamp1 ON" : "Lamp1 OFF");
    //         if (active == 0) releState1 = 0;
    //         if (active == 1) releState1 = 1;
    //         if (releState1 != releState1) releChange1 = 1;
    //         int_register_send(releState1, Rele1_Adress);
    //       }

    //       if (strcmp(slug, "2") == 0) {
    //         digitalWrite(RELAY2, active ? HIGH : LOW);
    //         Serial.println(active ? "Lamp2 ON" : "Lamp2 OFF");
    //         if (active == 0) releState2 = 0;
    //         if (active == 1) releState2 = 1;
    //         if (releState2 != releState2) releChange2 = 1;
    //         int_register_send(releState2, Rele2_Adress);
    //       }

    //       if (strcmp(slug, "3") == 0) {
    //         digitalWrite(RELAY3, active ? HIGH : LOW);
    //         Serial.println(active ? "Lamp3 ON" : "Lamp3 OFF");
    //         if (active == 0) releState3 = 0;
    //         if (active == 1) releState3 = 1;
    //         if (releState3 != releState3) releChange3 = 1;
    //         int_register_send(releState3, Rele3_Adress);
    //       }
    //     }
    //   }

    //   readSiteData = 1;
    // }

  } else {
    Serial.print("HTTP GET ERROR: ");
    Serial.println(httpCode);
  }

  http.end();
}

struct Module {
  const char* id;
  int active;
  String temp;
};
void sendDataModules() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected!");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure();  // نیاز به SSL cert ندارد

  HTTPClient http;
  http.setTimeout(2000);

  if (!http.begin(client, apiPostUrl)) {
    Serial.println("HTTP POST begin failed");
    return;
  }

  http.addHeader("Content-Type", "application/json");

  // ساختار JSON دینامیک
  StaticJsonDocument<512> doc;
  JsonArray modules = doc.createNestedArray("modules");

  Module  [] = {
    { "1", releState1, "0" },
    { "2", releState2, "0" },
    { "3", releState3, "0" },
    { "4", releState4, "0" },
    { "5", releState5, "0" },
    { "6", releState6, "0" },
    { "7", releState7, "0" },
    { "8", releState8, "0" },
    { "9", releState9, String(tempC) },
    { "10", releState10, "60" },
  };

  for (int i = 0; i < sizeof(modulesList) / sizeof(modulesList[0]); i++) {
    JsonObject module = modules.createNestedObject();
    module["id"] = modulesList[i].id;          // رشته
    module["active"] = modulesList[i].active;  // عدد
    JsonObject data = module.createNestedObject("data");
    data["temp"] = modulesList[i].temp;  // رشته
  }

  String json;
  serializeJson(doc, json);

  // برای چاپ مشابه سایتت
  Serial.println("modules:");
  Serial.println(json);

  int httpCode = http.POST(json);

  if (httpCode > 0) {
    Serial.printf("Response: %d\n", httpCode);
    Serial.println(http.getString());
    releChange1 = 0;
    releChange2 = 0;
    releChange3 = 0;
    SendState = 1;
  } else {
    Serial.print("POST ERROR: ");
    Serial.println(http.errorToString(httpCode));
  }

  http.end();
}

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


void wifi_() {
  if (apMode) {
    server.handleClient();
    checkButton();
    return;
  }
  checkButton();
  ensureWiFiConnected();

  if (lastSend >= 4) {
    lastSend = 0;
    if (releChange1 == 1 || releChange2 == 1 || releChange3 == 1) sendDataModules();
  }

  if (lastRead >= 4) {
    lastRead = 0;
    if (releChange1 == 0 && releChange2 == 0 && releChange3 == 0) readData();
  }
}
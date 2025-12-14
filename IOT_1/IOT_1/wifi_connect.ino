
void wifiConnect() {

  if (CheckCount >= 2) {  // check for wifi....
    CheckCount = 0;
    if (connect == 0 && wifiReset == 0) {
      if (WiFi.status() == WL_CONNECTED) {
        connect = 1;
        connectError = 0;
        Serial.println("Connected to WiFi");
        // tft.setCursor(30, 80, 3);
        // tft.setTextFont(2);
        // tft.println("WiFi Connected     ");
        digitalWrite(led_wifi, HIGH);
      }
    }

    if (connect == 1 && WiFi.status() != WL_CONNECTED) {
      Serial.println("WiFi Disconnected");
      WiFi.disconnect();
      delay(5000);
      WiFi.begin(ssid, password);
      connect = 0;
    }
  }
  //******setup accesspoit****
  if (digitalRead(buttonPin) == LOW && WiFi.getMode() != WIFI_AP) {
    wifiReset = 1;

    if (wifiReset_count >= 5) {
      connectError = 0;
      Serial.println("WIFI Config");
      for (int i = 0; i <= 5; i++) digitalWrite(led_wifi, !digitalRead(led_wifi));
      connect = 0;
      wifiReset_count = 0;
      wifiReset = 0;
      digitalWrite(rele, LOW);
      startAccessPoint();
      wifiReset_count = 0;
      wifiReset = 0;
    }
  }
  if (digitalRead(buttonPin) == HIGH && wifiReset == 1) {
    Serial.println("Config cancle!");
    wifiReset = 0;
    wifiReset_count = 0;
    connectError = 0;
  }

  if (WiFi.getMode() == WIFI_AP) {
    connectError = 0;
    server.handleClient();
  }
}


void startAccessPoint() {
  WiFi.softAP("ESP32-AP", "12345678");
  Serial.println("Access Point Started");
  Serial.print("AP IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", []() {
    server.send(200, "text/html", R"rawliteral(
      <form action="/connect" method="POST">
        <label>SSID: </label><input type="text" name="ssid"><br>
        <label>Password: </label><input type="password" name="password"><br>
        <input type="submit" value="Save & Connect">
      </form>
    )rawliteral");
    // server.send(200, "text/html", "<!DOCTYPE html><html lang='fa' dir='rtl'><head> <meta name='viewport' content='width=device-width, initial-scale=1.0'> <meta charset='UTF-8'> <title>Enter WiFi Credentials</title></head><body style='font-family: Arial, sans-serif; margin: 0; padding: 0; display: flex; justify-content: center; align-items: center; height: 100vh; background-color: #f5f5f5;'> <div style='width: 90%; max-width: 400px; background: #fff; padding: 20px; border-radius: 10px; box-shadow: 0 4px 6px rgba(0, 0, 0, 0.1);'> <h1 style='text-align: center; font-size: 1.5em; margin-bottom: 20px;'>کنترل هوشمند پاوان</h1> <form action='/save' method='POST' style='display: flex; flex-direction: column; gap: 15px;'> <input name='ssid' placeholder='نام وای فای' style='padding: 10px; font-size: 1em; border: 1px solid #ccc; border-radius: 5px; width: 100%; box-sizing: border-box;'> <input name='password' placeholder='رمزعبور' type='password' style='padding: 10px; font-size: 1em; border: 1px solid #ccc; border-radius: 5px; width: 100%; box-sizing: border-box;'> <input type='submit' value='ذخیره' style='padding: 10px; font-size: 1em; color: #fff; background-color: #007bff; border: none; border-radius: 5px; width: 100%; cursor: pointer; box-sizing: border-box;'> </form> </div></body></html>");
  });

  server.on("/connect", []() {
    ssid = server.arg("ssid");
    password = server.arg("password");

    preferences.putString("ssid", ssid);
    preferences.putString("password", password);

    server.send(200, "text/plain", "Saved! Rebooting...");
    delay(2000);
    ESP.restart();
  });

  server.begin();
}

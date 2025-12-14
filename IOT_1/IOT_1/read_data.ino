void readData() {
  if (WiFi.status() == WL_CONNECTED && connect == 1 && readDataCount >= 2) {

    readDataCount = 0;
    digitalWrite(led_wifi, HIGH);

    WiFiClient client;
    HTTPClient http;

    http.begin(client, id);
    int httpCode = http.GET();

    if (httpCode == 200) {

      String payload = http.getString();
      Serial.println("JSON Response:");
      Serial.println(payload);

      StaticJsonDocument<1024> doc;
      DeserializationError error = deserializeJson(doc, payload);

      if (error) {
        Serial.print("JSON Parsing Error: ");
        Serial.println(error.c_str());
        return;
      }

      // -------------------------
      //   خواندن device (مادر)
      // -------------------------
      int deviceStatus = doc["device"]["status"];

      // if (deviceStatus == 1) {
      //   digitalWrite(rele, HIGH);
      //   Serial.println("Device Output: ON");
      // } else {
      //   digitalWrite(rele, LOW);
      //   Serial.println("Device Output: OFF");
      // }

      // -------------------------
      //   خواندن modules (لیست)
      // -------------------------
      JsonArray modules = doc["modules"];

      Serial.println("Modules Data:");

      for (JsonObject mod : modules) {

        int id = mod["id"];
        const char* name = mod["name"];
        const char* type = mod["type"];
        active = mod["active"];
        const char* data = mod["data"];

        Serial.println("-----------------");
        Serial.print("Module ID: ");
        Serial.println(id);
        Serial.print("Name: ");
        Serial.println(name);
        Serial.print("Type: ");
        Serial.println(type);
        Serial.print("Active: ");
        Serial.println(active);
        Serial.print("Data: ");
        Serial.println(data);

        // اگر لامپ است → خروجی روشن/خاموش
        if (strcmp(type, "lamp") == 0) {
          if (active == 1) {
            Serial.println("Lamp -> ON");
            digitalWrite(rele, HIGH);
          } else {
            Serial.println("Lamp -> OFF");
            digitalWrite(rele, LOW);
          }
        }

        // اگر سنسور است (temp مثلاً)
        if (strcmp(type, "temp") == 0) {
          Serial.print("Temperature Value: ");
          Serial.println(data);
        }
      }

      Serial.println("-----------------");

      ErrorReciveData = 0;
      //digitalWrite(led_net, LOW);

    } else {
      Serial.println("Failed to fetch data");
      ErrorReciveData = 1;
    }

    http.end();
    delay(1000); 
    float temp = 27.5;  // دمای واقعی سنسور
    sendDataSimple(temp);
  }
}

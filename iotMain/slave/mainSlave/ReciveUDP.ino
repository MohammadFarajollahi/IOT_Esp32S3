int CountReleNumber;
void handleUdpSlave() {
  char msg[4096];
  int packetSize = udp.parsePacket();
  if (packetSize) {
    int len = udp.read(msg, 4096);
    msg[len] = '\0';

    SiteData = msg;
    GetTimeServer();

    DynamicJsonDocument doc(4096);
    deserializeJson(doc, msg);

    String cmd = doc["cmd"];

    if (cmd == "map") {
      Serial.println(msg);
      FirstMap = 1;
      JsonArray arr = doc["ids"];
      mapCount = arr.size();
      for (int i = 0; i < mapCount; i++) {
        mapIds[i] = arr[i];
      }
      // ذخیره در EEPROM

      prefs.putString("map", String(msg));
      prefs.end();
    }

    if (cmd == "NewMap") {
      FirstMap = 0;
      timeSend = 0;
      Serial.println("new Map Recive...");
    }

    if (doc.containsKey("modules")) {
      JsonArray arr = doc["modules"];
      CountReleNumber = 0;
      for (JsonObject m : arr) {
        int id = m["slug"];
        int value = m["active"];
        String temp = m["data"];

        // ذخیره کل دیتا
        bool exists = false;
        for (int i = 0; i < 50; i++) {
          if (modules[i].slug == id) {
            modules[i].active = value;
            modules[i].temp = temp;
            exists = true;
            break;
          }
        }

        if (!exists) {
          for (int i = 0; i < 50; i++) {
            if (modules[i].slug == 0) {
              modules[i].slug = id;
              modules[i].active = value;
              modules[i].temp = temp;
              break;
            }
          }
        }

        // اعمال فقط خروجی‌های متعلق به MAP
        for (int j = 0; j < mapCount; j++) {
          if (mapIds[j] == id) {
            ++CountReleNumber;
            Serial.print("id:");
            Serial.print(id);
            Serial.print("Rele:");
            Serial.println(value);
            if (WaitSend == 0) ReleControl(CountReleNumber, value);
            break;
          }
        }
      }
    }
  }
}
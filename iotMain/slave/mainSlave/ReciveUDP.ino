int CountReleNumber;
void handleUdpSlave() {
  char msg[4096];
  int packetSize = udp.parsePacket();
  if (packetSize) {
    int len = udp.read(msg, 4096);
    msg[len] = '\0';

    SiteData = msg;

    DynamicJsonDocument doc(4096);
    deserializeJson(doc, msg);

    String cmd = doc["cmd"];

    if (cmd == "map") {
      Serial.println(msg);
      FirstMap = 1;
      JsonArray arr = doc["ids"];
      mapCount = arr.size();
      Serial.print(" -> ids: ");
      for (int i = 0; i < mapCount; i++) {
        mapIds[i] = arr[i];
        Serial.print(mapIds[i]);
        Serial.print(" ");
      }
      Serial.println();
      // ذخیره در EEPROM
      prefs.begin("MAP", false);
      prefs.putString("map", String(msg));
      prefs.end();
    }

    if (cmd == "NewMap") {
      FirstMap = 0;
      timeSend = 0;
      Serial.println("new Map Recive...");
    }

    if (doc.containsKey("modules")) {
      Serial.println(msg);
      GetTimeServer();
      JsonArray arr = doc["modules"];
      CountReleNumber = 0;
      for (JsonObject m : arr) {
        int id = m["slug"];
        int value = m["active"];
        String temp = m["data"];
        String Type = m["type"];
        //*******برای نوع دیتا******
        if (Type == "temp") DataCount = 1;
        if (Type != "temp") DataCount = 0;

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
            if (DataCount == 1) {
              mapIdsData[j] = mapIds[j];
              Serial.print("data id:");
              Serial.println(id);
            }

            ResetTime = 0;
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
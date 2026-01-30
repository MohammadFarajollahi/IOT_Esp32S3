void parseServerJson(String jsonString) {
  DynamicJsonDocument doc(4096);
  DeserializationError error = deserializeJson(doc, jsonString);

  if (error) {
    Serial.println("JSON Error!");
    return;
  }

  JsonArray arr = doc["modules"];
  modulesCount = arr.size();

  // پاک کردن آرایه قبلی
  if (modules != nullptr) {
    delete[] modules;
  }
  modules = new ModuleInfo[modulesCount];

  for (int i = 0; i < modulesCount; i++) {
    modules[i].id = arr[i]["slug"];
    modules[i].active = arr[i]["active"];
    modules[i].temp = (const char*)arr[i]["data"]["temp"];
  }

  //********************************************************
  if (doc.containsKey("modules")) {
    readSiteData = 1;
    JsonArray arr = doc["modules"];
    CountReleNumber = 0;
    for (JsonObject m : arr) {
      int id = m["slug"];
      int value = m["active"];
      String temp = m["data"];

      // ذخیره کل دیتا
      bool exists = false;
      for (int i = 0; i < 50; i++) {
        if (modules1[i].slug2 == id) {
          modules1[i].active = value;
          modules1[i].temp = temp;
          exists = true;
          break;
        }
      }

      if (!exists) {
        for (int i = 0; i < 50; i++) {
          if (modules1[i].slug2 == 0) {
            modules1[i].slug2 = id;
            modules1[i].active = value;
            modules1[i].temp = temp;
            break;
          }
        }
      }

      // اعمال فقط خروجی‌های متعلق به MAP
      for (int j = 0; j < mapCount; j++) {
        if (mapIds2[j] == id) {
          ++CountReleNumber;
          if (WaitSend == 0) ReleControl(CountReleNumber, value);
          break;
        }
      }
    }
  }

  // بعد از parse، همه slaveها را به روز می‌کنیم
  //sendDataToAllSlaves(jsonString);
  SiteData = jsonString;
}



void ReleControl(int ReleNumber, int state) {

  if (ReleNumber == 1) {
    digitalWrite(Rele1, state);
    ReleState1 = state;
    int_register_send(ReleState1, Rele1_Adress);
  }

  if (ReleNumber == 2) {
    digitalWrite(Rele2, state);
    ReleState2 = state;
    int_register_send(ReleState2, Rele2_Adress);
  }

  if (ReleNumber == 3) {
    digitalWrite(Rele3, state);
    ReleState3 = state;
    int_register_send(ReleState3, Rele3_Adress);
  }

  if (ReleNumber == 4) {
    digitalWrite(Rele4, state);
    ReleState4 = state;
    int_register_send(ReleState4, Rele4_Adress);
  }
  //////////////////////
}

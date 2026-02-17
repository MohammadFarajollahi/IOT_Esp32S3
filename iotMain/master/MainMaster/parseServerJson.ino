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
    // digitalWrite(Rele1, state);
    ReleState1 = state;
    int_register_send(ReleState1, Rele1_Adress);
    if (ReleState1 == 1) hwSerial.println("Rele1 On");
    if (ReleState1 == 0) hwSerial.println("Rele1 Off");
  }

  if (ReleNumber == 2) {
    //digitalWrite(Rele2, state);
    ReleState2 = state;
    int_register_send(ReleState2, Rele2_Adress);
    if (ReleState2 == 1) hwSerial.println("Rele2 On");
    if (ReleState2 == 0) hwSerial.println("Rele2 Off");
  }

  if (ReleNumber == 3) {
    //digitalWrite(Rele3, state);
    ReleState3 = state;
    int_register_send(ReleState3, Rele3_Adress);
    if (ReleState3 == 1) hwSerial.println("Rele3 On");
    if (ReleState3 == 0) hwSerial.println("Rele3 Off");
  }

  if (ReleNumber == 4) {
    //digitalWrite(Rele4, state);
    ReleState4 = state;
    int_register_send(ReleState4, Rele4_Adress);
    if (ReleState4 == 1) hwSerial.println("Rele4 On");
    if (ReleState4 == 0) hwSerial.println("Rele4 Off");
  }

  if (ReleNumber == 5) {
    // digitalWrite(Rele4, state);
    ReleState5 = state;
    int_register_send(ReleState5, Rele5_Adress);
    if (ReleState5 == 1) hwSerial.println("Rele5 On");
    if (ReleState5 == 0) hwSerial.println("Rele5 Off");
  }

   if (ReleNumber == 6) {
    // digitalWrite(Rele4, state);
    ReleState6 = state;
    int_register_send(ReleState6, Rele6_Adress);
    if (ReleState6 == 1) hwSerial.println("Rele6 On");
    if (ReleState6 == 0) hwSerial.println("Rele6 Off");
  }
  //////////////////////
}

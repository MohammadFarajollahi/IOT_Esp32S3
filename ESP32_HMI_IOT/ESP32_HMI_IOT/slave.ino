
void SlaveCheck() {

  StaticJsonDocument<512> doc;
  DeserializationError err = deserializeJson(doc, msg);

  if (err) {
    Serial.print("Slave Error:");
    Serial.println(err.c_str());
    //return;
  }

  // 👈 دریافت ID دستگاه
  int deviceID = doc["device"];
  //Serial.print("Data received from Device #%d\n");
  //Serial.println(deviceID);

  // 👇 پردازش خروجی‌های دستگاه
  JsonArray modules = doc["modules"];
  for (JsonObject module : modules) {

    int moduleID = module["id"];
    int active = module["active"];
    String temp = module["data"]["temp"];

    if (deviceID == 1) {
      if (moduleID == 1) {
        if (active == 1) {
          digitalWrite(RELAY1, 1);
          releState1 = 1;
          releChange1 = 1;
          SendState = 0;
          lastRead = 0;
          lastSend = 0;
          int_register_send(releState1, Rele1_Adress);
        }
        if (active == 0) {
          releState1 = 0;
          digitalWrite(RELAY1, 0);
          releChange1 = 1;
          SendState = 0;
          lastRead = 0;
          lastSend = 0;
          int_register_send(releState1, Rele1_Adress);
        }
      }
    }
    /////////
  }
}
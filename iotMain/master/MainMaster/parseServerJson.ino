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

  // بعد از parse، همه slaveها را به روز می‌کنیم
  //sendDataToAllSlaves(jsonString);
  SiteData = jsonString;
}
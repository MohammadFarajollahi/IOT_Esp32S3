

void parseServerJson(String jsonString) {
  DynamicJsonDocument doc(4096);
  DeserializationError error = deserializeJson(doc, jsonString);

  if (error) {
    Serial.println("JSON Error!");
    return;
  }

  //-------- Parse device --------
  device.id = doc["device"]["id"];
  device.name = (const char*)doc["device"]["name"];
  device.status = doc["device"]["status"];
  device.last_connection_at = (const char*)doc["device"]["last_connection_at"];

  Serial.print("madule name:");
  Serial.println(device.name);

  //-------- Parse modules --------
  JsonArray arr = doc["modules"];
  modulesCount = arr.size();

  // پاک کردن آرایه قبلی
  if (modules != nullptr) {
    delete[] modules;
  }

  modules = new ModuleInfo[modulesCount];

  for (int i = 0; i < modulesCount; i++) {
    modules[i].id = arr[i]["id"];
    modules[i].name = (const char*)arr[i]["name"];
    modules[i].slug = (const char*)arr[i]["slug"];
    modules[i].type = (const char*)arr[i]["type"];
    modules[i].active = arr[i]["active"];

    Serial.print("id:");
    Serial.print(modules[i].slug);
    Serial.print("|");
    Serial.print("Name:");
    Serial.print(modules[i].name);
    Serial.print("|");
    Serial.print("State:");
    Serial.print(modules[i].active);
    Serial.println(".");

    // temp داخل data
    modules[i].temp = (const char*)arr[i]["data"]["temp"];
  }
}

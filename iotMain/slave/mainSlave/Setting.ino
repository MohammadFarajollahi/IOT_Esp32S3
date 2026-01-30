
void LoadFromEEprom() {
  char msg[1024];
  prefs.begin("MAP", false);
  String mapStr = prefs.getString("map", "");
  prefs.end();
  if (mapStr.length() == 0) {
    Serial.println("No MAP found in EEPROM.");
    return;
  }

  DynamicJsonDocument doc(4096);
  deserializeJson(doc, mapStr);
  Serial.println(mapStr);

  int ss1 = doc["slave_id"];
  Serial.print("Slave Id:");
  Serial.println(ss1);

  String cmd = doc["cmd"];

  if (cmd == "map") {
    FirstMap = 1;
    JsonArray arr = doc["ids"];
    mapCount = arr.size();
    Serial.print(" -> ids: ");
    for (int i = 0; i < mapCount; i++) {
      mapIds[i] = arr[i];
      Serial.print(mapIds[i]);
      Serial.print(" ");
    }
  }
  Serial.println();
}
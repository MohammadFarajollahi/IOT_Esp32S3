/*
  {   "map":[     {"slave_id":0,"ids":[1,2]},     {"slave_id":1,"ids":[3,4,7,9]},     {"slave_id":2,"ids":[5,6]}   ] }
*/
void Setting() {

  // بررسی اینکه چیزی در Serial هست
  if (Serial.available()) {
    String jsonString = Serial.readStringUntil('\n');
    jsonString.trim();
    if (jsonString.length() == 0) return;

    DynamicJsonDocument doc(1024);
    DeserializationError err = deserializeJson(doc, jsonString);
    if (err) {
      Serial.print("JSON Error: ");
      Serial.println(err.c_str());
      return;
    }

    // پاک کردن nodes قبلی
    nodeCount = 0;

    JsonArray mapArr = doc["map"];
    for (JsonObject nodeObj : mapArr) {
      Node n;
      n.slave_id = nodeObj["slave_id"];
      JsonArray ids = nodeObj["ids"];
      n.idCount = ids.size();
      for (int i = 0; i < ids.size(); i++) {
        n.ids[i] = ids[i];
      }
      nodes[nodeCount++] = n;
    }

    // ذخیره MAP در EEPROM (Preferences)
    String saveStr;
    serializeJson(doc, saveStr);
    prefs.putString("map", saveStr);

    Serial.println("MAP saved successfully!");
    for (int i = 0; i < nodeCount; i++) {
      Serial.print("Device ");
      Serial.print(nodes[i].slave_id);
      Serial.print(" -> ids: ");
      for (int j = 0; j < nodes[i].idCount; j++) {
        Serial.print(nodes[i].ids[j]);
        Serial.print(" ");
      }
      Serial.println();
    }
    //////////send to all/////  
   // DynamicJsonDocument doc(256);
    doc["cmd"] = "NewMap";
    doc["slave_id"] = 0;
    String msg;
    serializeJson(doc, msg);
    udp.beginPacket("192.168.4.255", 4210);  // Broadcast صحیح
    udp.print(msg);
    udp.endPacket();
    /////////////////////////
  }
}


void loadMapFromEEPROM() {
  String mapStr = prefs.getString("map", "");
  if (mapStr.length() == 0) {
    Serial.println("No MAP found in EEPROM.");
    return;
  }

  DynamicJsonDocument doc(1024);
  DeserializationError err = deserializeJson(doc, mapStr);
  if (err) {
    Serial.print("EEPROM JSON Error: ");
    Serial.println(err.c_str());
    return;
  }

  nodeCount = 0;
  JsonArray mapArr = doc["map"];
  for (JsonObject nodeObj : mapArr) {
    Node n;
    n.slave_id = nodeObj["slave_id"];
    JsonArray ids = nodeObj["ids"];
    n.idCount = ids.size();
    for (int i = 0; i < ids.size(); i++) {
      n.ids[i] = ids[i];
    }
    nodes[nodeCount++] = n;
  }

  Serial.println("MAP loaded from EEPROM:");
  for (int i = 0; i < nodeCount; i++) {
    Serial.print("Device ");
    Serial.print(nodes[i].slave_id);
    Serial.print(" -> ids: ");
    for (int j = 0; j < nodes[i].idCount; j++) {
      Serial.print(nodes[i].ids[j]);
      Serial.print(" ");
    }
    Serial.println();
  }
}


void sendMapToSlave(Node &node) {

  DynamicJsonDocument doc(512);
  doc["cmd"] = "map";
  doc["slave_id"] = node.slave_id;
  JsonArray arr = doc.createNestedArray("ids");

  for (int i = 0; i < node.idCount; i++) {
    arr.add(node.ids[i]);
  }

  String output;
  serializeJson(doc, output);

  udp.beginPacket(udp.remoteIP(), udp.remotePort());
  udp.print(output);
  udp.endPacket();

  Serial.println(output);

  // ذخیره در EEPROM/Preferences
  // prefs.begin("MAP", false);
  // prefs.putString(String(node.slave_id), output);
  // prefs.end();
}

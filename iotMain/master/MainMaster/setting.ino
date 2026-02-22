/*
{ "map":[ {"slave_id":0,"ids":[1,2,3,4,5,6]}, {"slave_id":1,"ids":[7,8,9]}, {"slave_id":2,"ids":[9,10]} ] }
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
    JsonArray arr = doc["ids"];
    mapCount = arr.size();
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
    prefs.end();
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
    if (LanMode == false) {
      doc["cmd"] = "NewMap";
      doc["slave_id"] = 0;
      String msg;
      serializeJson(doc, msg);
      udp.beginPacket("192.168.4.255", 4210);  // Broadcast صحیح
      udp.print(msg);
      udp.endPacket();
    }

    if (LanMode == true) {
      doc["cmd"] = "NewMap";
      doc["slave_id"] = 0;
      String msg;
      serializeJson(doc, msg);
      Serial.print("Map_Lan_Data:");
      Serial.println(msg);
      String packet = buildPacket(seq++, "DATA", msg);
      sendToAllClients(packet);
    }
    /////////////////////////
    LoadMasterEEprom(nodes[0]);
  }
}


void loadMapFromEEPROM() {
  String mapStr = prefs.getString("map", "");
  prefs.end();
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

  LoadMasterEEprom(nodes[0]);
}
//**************************************************************************

void LoadMasterEEprom(Node &node) {
  DynamicJsonDocument doc(512);
  doc["cmd"] = "map";
  doc["slave_id"] = node.slave_id;
  JsonArray arr = doc.createNestedArray("ids");

  for (int i = 0; i < node.idCount; i++) {
    arr.add(node.ids[i]);
  }
  String output;
  serializeJson(doc, output);
  ReadFiles(output);
}

void ReadFiles(String msg) {
  DynamicJsonDocument doc(4096);
  deserializeJson(doc, msg);

  String cmd = doc["cmd"];

  if (cmd == "map") {
    Serial.println(msg);
    JsonArray arr = doc["ids"];
    mapCount = arr.size();
    Serial.print(" -> ids: ");
    for (int i = 0; i < mapCount; i++) {
      mapIds2[i] = arr[i];
      Serial.print(mapIds2[i]);
      Serial.print(" ");
    }
  }
  Serial.println();
}


//*****************************************************************************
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
  Serial.println(output);

  udp.beginPacket(udp.remoteIP(), udp.remotePort());
  udp.print(output);
  udp.endPacket();
}


void ReadLanModeEEprom() {
  prefs.begin("ُSetting", false);
  LanMode = prefs.getBool("Lan", false);
  prefs.end();
  if (LanMode) {
    Serial.println("Lan mode on");
    int_register_send(1, LanMode_Adress);
  } else {
    Serial.println("Lan mode off");
    int_register_send(0, LanMode_Adress);
  }
}



void sendStateChangeToMaster(int id, int value) {
  DynamicJsonDocument doc(512);
  doc["cmd"] = "state_change";
  doc["id"] = id;
  doc["value"] = value;
  doc["data"] = "dodol";
  String out;
  serializeJson(doc, out);
  Serial.println(out);
  udp.beginPacket(masterIP, masterPort);
  udp.print(out);
  udp.endPacket();
}

//*********************************************************************************
void sendStateChangeToMaster2(int id, int value, int DataSend) {
  if (LanMode == false) {
    DynamicJsonDocument doc(512);
    doc["cmd"] = "state_change";
    doc["id"] = id;
    doc["value"] = value;
    int dataChage = (int)DataSend;
    doc["data"] = dataChage;
    String out;
    serializeJson(doc, out);
    Serial.println(out);
    udp.beginPacket(masterIPWifi, masterPort);
    udp.print(out);
    udp.endPacket();
  }

  if (LanMode == true) {
    DynamicJsonDocument doc(512);
    doc["cmd"] = "state_change";
    doc["id"] = id;
    doc["value"] = value;
    int dataChage = (int)DataSend;
    doc["data"] = dataChage;
    String out;
    serializeJson(doc, out);
    Serial.println(out);

    String packet = buildPacket(seq++, "DATA", out);
    client.println(packet);
    Serial.println("Packet Sent");
  }
}
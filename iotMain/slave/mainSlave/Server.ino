

void sendStateChangeToMaster(int id, int value) {
  DynamicJsonDocument doc(256);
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
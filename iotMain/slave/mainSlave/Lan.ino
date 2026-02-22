
void receivePackets() {
  while (client.available()) {
    Serial.println("Lan Pakcet Recive...");
    String packet = client.readStringUntil('#');
    packet += "#";

    uint16_t rseq;
    String type;
    String payload;

    if (parsePacket(packet, rseq, type, payload)) {
      // Serial.print("RX TYPE: ");
      // Serial.println(type);
      Serial.print("Data: ");
      Serial.println(payload);
      payloadLan = payload;
      handleLanSlave();
    }
  }
}



void LanDataRequest() {  // درخواست دیتا از سایت
  if (DataRequestCount == 1 && DataRequestTimer >= 30) {
    Serial.println("Server Lan Data Request...");
    DataRequestTimer = 0;
    DynamicJsonDocument doc(1024);
    doc["cmd"] = "DataRequest";
    doc["slave_id"] = slave_id;
    String msg;
    serializeJson(doc, msg);

    String packet = buildPacket(seq++, "DATA", msg);
    client.println(packet);
    Serial.println("Packet Sent");
  }
}


void sendJson() {
  // ==== JSON نمونه تو ====

  String json = R"rawliteral(
{"device":{"id":2,"name":"IRAN1"}}
)rawliteral";

  String packet = buildPacket(seq++, "DATA", json);

  client.println(packet);

  Serial.println("Packet Sent");
}

//test
// void sendJson() {
//   // ==== JSON نمونه تو ====
//   //selectEthernet();
//   String json = R"rawliteral(
// {"device":{"id":2,"name":"IRAN1"}}
// )rawliteral";

//   String packet = buildPacket(seq++, "DATA", json);

//   client.println(packet);

//   Serial.println("Packet Sent");
//   //deselectEthernet();
// }

// // //--------------------------------

// void receivePackets() {
//   while (client.available()) {
//     String packet = client.readStringUntil('#');
//     packet += "#";

//     uint16_t rseq;
//     String type;
//     String payload;

//     if (parsePacket(packet, rseq, type, payload)) {
//       Serial.print("RX TYPE: ");
//       Serial.println(type);
//     }
//   }
// }
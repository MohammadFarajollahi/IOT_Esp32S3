
void receivePackets() {
  if (client.available()) {
    String packet = "";
    unsigned long timeout = millis() + 1000;
    while (millis() < timeout && !packet.endsWith("#")) {
      if (client.available()) {
        packet += (char)client.read();
      }
    }

    if (packet.endsWith("#")) {
      uint16_t rseq;
      String type;
      String payload;
      if (parsePacket(packet, rseq, type, payload)) {
        LanDataTimeCheck = 0;
        Serial.print("Data: ");
        Serial.println(payload);
        payloadLan = payload;
        handleLanSlave();


      } else {
        Serial.println("Invalid packet");
      }
    } else {
      Serial.println("Incomplete packet");
      while (client.available()) client.read();
    }
  }
}


void LanDataRequest() {  // درخواست دیتا از سایت
  if (DataRequestCount == 1 && DataRequestTimer >= 20) {
    Serial.println("Server Lan Data Request...");
    DataRequestTimer = 0;
    DynamicJsonDocument doc(1024);
    doc["cmd"] = "DataRequest";
    doc["slave_id"] = slave_id;
    String msg;
    serializeJson(doc, msg);
    client.flush();

    String packet = buildPacket(seq++, "DATA", msg);
    //client.println(packet);
   // Serial.println("Packet Sent");

    size_t sent = client.print(packet);
    if (sent == packet.length()) {
      Serial.println("Packet Sent OK");
    } else {
      Serial.printf("Send failed - sent %d/%d bytes → Disconnect\n", sent, packet.length());
      client.stop();
    }
  }
}



void reconnect() {
  lastReconnectAttempt = millis();
  Serial.println("Connecting to Master...");

  client.stop();
  delay(100);

  if (client.connect(masterIP, 5000)) {
    Serial.println("Connected to Master.");
    reconnectDelay = 3000;
  } else {
    Serial.println("Connection failed.");
    reconnectDelay = min(reconnectDelay * 2, MAX_RECONNECT_DELAY);
  }
}

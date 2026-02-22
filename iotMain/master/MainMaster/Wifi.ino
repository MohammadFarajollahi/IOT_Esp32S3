
void sendToAllClients(String payload) {
  for (int i = 0; i < MAX_CLIENTS; i++) {
    if (clients[i] && clients[i].connected()) {
      clients[i].println(payload);
      Serial.print("Sent to client slot ");
      Serial.println(i);
    }
  }
}


void readData() {
  if (WiFi.status() != WL_CONNECTED) return;

  WiFiClient client;
  HTTPClient http;

  if (!http.begin(client, apiGetUrl)) {
    Serial.println("HTTP GET begin failed");
    return;
  }


  int httpCode = http.GET();
  if (httpCode == 200) {
    if (WaitForSend == 0) {
      String payload = http.getString();


      SiteData = payload;

      GetTimeServer();
      GetLastUpdate();
      //Send to client
      if (ChangeServerData == 1) {
        parseServerJson(payload);
        Serial.println("JSON:");
        Serial.println(payload);
        if (LanMode == false) {
          udp.beginPacket("192.168.4.255", 4210);  // Broadcast صحیح
          udp.print(payload);
          udp.endPacket();
        }
        if (LanMode == true) {
          String packet = buildPacket(seq++, "DATA", payload);
          sendToAllClients(packet);
        }
      }

    } else {
      Serial.print("HTTP GET ERROR: ");
      Serial.println(httpCode);
    }

    http.end();
  }
}


void wifi_() {

  if (lastRead >= 3) {
    lastRead = 0;
    if (WaitForSend == 0) readData();

    if (WaitForSend == 1) {
      // sendToServer2();
    }
  }
}
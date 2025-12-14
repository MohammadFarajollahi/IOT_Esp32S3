void sendDataSimple(float temperature) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  String url = "https://iot.pi8.ir/api/v2/device/set/9558d1bc-8840-43f1-8872-66ea69224c42";
  http.begin(client, url);
  http.addHeader("Content-Type", "application/json");

  // JSON تک ماژول
  StaticJsonDocument<256> doc;
  doc["status"] = 0;
  doc["id"] = 11; 
  doc["active"] = 0;
  doc["data"] = 27;

  String out;
  serializeJson(doc, out);

  Serial.println("Sending Module JSON:");
  Serial.println(out);

  int httpCode = http.POST(out);

  if (httpCode > 0) {
    Serial.printf("Server Response Code: %d\n", httpCode);
    Serial.println(http.getString());
  } else {
    Serial.printf("POST Failed: %s\n", http.errorToString(httpCode).c_str());
  }

  http.end();
}

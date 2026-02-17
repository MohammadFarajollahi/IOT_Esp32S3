
// void sendToServer() {
//   DynamicJsonDocument doc(4096);
//   JsonArray arr = doc.createNestedArray("modules");
//   for (int i = 0; i < modulesCount; i++) {
//     JsonObject m = arr.createNestedObject();
//     m["id"] = String(modules[i].id);
//     m["active"] = modules[i].active;
//     m["temp"] = String(modules[i].temp);
//   }
//   String out;
//   serializeJson(doc, out);
//   // ارسال به سرور
//   Serial.println("Send to server:");
//   Serial.println(out);

//   if (WiFi.status() != WL_CONNECTED) {
//     Serial.println("WiFi not connected!");
//     return;
//   }

//   WiFiClientSecure client;
//   client.setInsecure();  // نیاز به SSL cert ندارد

//   HTTPClient http;
//   http.setTimeout(2000);

//   if (!http.begin(client, apiPostUrl)) {
//     Serial.println("HTTP POST begin failed");
//     return;
//   }

//   http.addHeader("Content-Type", "application/json");
//   int httpCode = http.POST(out);
//   // int httpCode = http.PUT(out);

//   if (httpCode > 0) {
//     Serial.printf("Response: %d\n", httpCode);
//     Serial.println(http.getString());
//     WaitForSend = 0;
//   } else {
//     Serial.print("POST ERROR: ");
//     Serial.println(http.errorToString(httpCode));
//   }

//   http.end();
//   // اینجا کد HTTP/HTTPS برای ارسال JSON به سرور اضافه می‌شود
// }


void sendToServer2(int id, int value, String Data) {
  DynamicJsonDocument doc(4096);
  JsonArray arr = doc.createNestedArray("modules");

  //for (int i = 0; i < modulesCount; i++) {
  JsonObject m = arr.createNestedObject();
  m["id"] = String(id);
  m["active"] = value;
  JsonObject data = m.createNestedObject("data");
  data["temp"] = Data;  // رشته
  String out;
  serializeJson(doc, out);
  // ارسال به سرور
  Serial.println("Send to server:");
  Serial.println(out);

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected!");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure();  // نیاز به SSL cert ندارد

  HTTPClient http;
  http.setTimeout(2000);

  if (!http.begin(client, apiPostUrl)) {
    Serial.println("HTTP POST begin failed");
    return;
  }

  http.addHeader("Content-Type", "application/json");
  int httpCode = http.POST(out); //  int httpCode = http.POST(json);
  // int httpCode = http.PUT(out);

  if (httpCode > 0) {
    Serial.printf("Response: %d\n", httpCode);
    Serial.println(http.getString());
    WaitForSend = 0;
  } else {
    Serial.print("POST ERROR: ");
    Serial.println(http.errorToString(httpCode));
  }
  http.end();
}

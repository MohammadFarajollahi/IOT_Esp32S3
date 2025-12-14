

void TempSensor() {
 if (millis() - lastTemp > sensorCount) {
    lastTemp = millis();
    sensorCount = 10000;
    sensors.requestTemperatures();  // درخواست آپدیت دما
    tempC = sensors.getTempCByIndex(0);  // اگر فقط یک سنسور دارید
    if (tempC == DEVICE_DISCONNECTED_C) {
      Serial.println("سنسور متصل نیست!");
    } else {
      Serial.print("دمای فعلی: ");
      Serial.print(tempC);
      Serial.println(" °C");
    }
 }

}
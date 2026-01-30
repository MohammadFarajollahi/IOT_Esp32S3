String OldData;
void GetLastUpdate() {
  StaticJsonDocument<512> doc;

  deserializeJson(doc, SiteData);

  int year, month, day;
  int hour, minute, second;

  const char *timeStr = doc["device"]["last_updated_at"];
  String NewData = timeStr;
  if (NewData != OldData) ChangeServerData = 1;
  if (NewData == OldData) ChangeServerData = 0;

  OldData = timeStr;



  int result = sscanf(timeStr, "%d-%d-%d %d:%d:%d",
                      &year, &month, &day,
                      &hour, &minute, &second);

  if (result == 6) {
    // Serial.println(year);
    // Serial.println(month);
    // Serial.println(day);
    // Serial.println(hour);
    // Serial.println(minute);
    // Serial.println(second);
  } else {
    Serial.println("Time parse error");
  }
}

void GetTimeServer() {

  StaticJsonDocument<1024> doc;
  deserializeJson(doc, SiteData);

  const char *t = doc["device"]["last_connection_at"];

  int y, mo, d, h, mi, s;
  sscanf(t, "%d-%d-%dT%d:%d:%d", &y, &mo, &d, &h, &mi, &s);

  convertUTCtoIran(h, mi, s);

  int jy, jm, jd;
  gregorianToJalali(y, mo, d, jy, jm, jd);

  // Serial.printf("Iran Time: %02d:%02d:%02d\n", h, mi, s);
  // Serial.printf("Jalali Date: %04d/%02d/%02d\n", jy, jm, jd);
  // Serial.print("Time:");
  // Serial.print(h);
  // Serial.print(":");
  // Serial.print(mi);
  // Serial.print(":");
  // Serial.print(s);
  // Serial.print(" | ");
  // Serial.print(jy);
  // Serial.print("/");
  // Serial.print(jm);
  // Serial.print("/");
  // Serial.println(jd);
}


void gregorianToJalali(int gy, int gm, int gd, int &jy, int &jm, int &jd) {
  int g_dm[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
  int j_dm[] = { 31, 31, 31, 31, 31, 31, 30, 30, 30, 30, 30, 29 };

  long gy2 = (gm > 2) ? (gy + 1) : gy;
  long days = 355666 + (365 * gy) + ((gy2 + 3) / 4) - ((gy2 + 99) / 100) + ((gy2 + 399) / 400) + gd;

  for (int i = 0; i < gm - 1; i++) days += g_dm[i];

  jy = -1595 + 33 * (days / 12053);
  days %= 12053;
  jy += 4 * (days / 1461);
  days %= 1461;

  if (days > 365) {
    jy += (days - 1) / 365;
    days = (days - 1) % 365;
  }

  int i;
  for (i = 0; i < 11 && days >= j_dm[i]; ++i) days -= j_dm[i];

  jm = i + 1;
  jd = days + 1;
}

void convertUTCtoIran(int &h, int &m, int &s) {
  m += 30;
  if (m >= 60) {
    m -= 60;
    h++;
  }

  h += 3;
  if (h >= 24) h -= 24;
}
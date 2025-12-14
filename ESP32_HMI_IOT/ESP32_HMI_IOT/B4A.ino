

void B4ACheck() {
  //*********************************************************
  //**************                        *******************
  //                 b4a firstrequest
  //**************                        *******************
  //*********************************************************
  String ss = msg;
  String sub1 = ss.substring(0, 13);  //Android check
  if (sub1 == "Android check") {
    IPAddress IpModem = udp.remoteIP();
    ModemPort = udp.remotePort();
    Serial.println("Android ok");
    String reply = "OK";
    udp.beginPacket(udp.remoteIP(), udp.remotePort());
    udp.println(reply);
    udp.endPacket();
  }

  sub1 = ss.substring(0, 16);  //Android Get Data
  if (sub1 == "Android Get Data") {
    if (releChange1 == 0) {
      String reply = SiteData;
      udp.beginPacket(udp.remoteIP(), udp.remotePort());
      udp.println(reply);
      udp.endPacket();
    }
  }
}
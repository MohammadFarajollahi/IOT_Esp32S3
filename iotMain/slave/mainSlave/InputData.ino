void checkCommand() {
  int packetSize = udp.parsePacket();
  if (packetSize) {
    char msg[256];
    int len = udp.read(msg, 256);
    msg[len] = '\0';
    String ss = msg;
  }
}
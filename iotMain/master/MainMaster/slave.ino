
void sendDataToAllSlaves(String jsonData) {
  for (int i = 0; i < nodeCount; i++) {
    udp.beginPacket(nodes[i].ip, nodes[i].port);
    udp.print(jsonData);
    udp.endPacket();
  }
}
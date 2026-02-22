#include <SPI.h>
#include <Ethernet_Generic.h>
#include "TransportProtocol.h"

//SPIClass SPI_LAN(HSPI);
#define W5500_CS 36
#define W5500_RST 37

#define SPI_SCK 2
#define SPI_MISO 42
#define SPI_MOSI 1

byte mac[] = { 0x02, 0xAA, 0xBB, 0xCC, 0xDD, 0x21 };

IPAddress ip(192, 168, 10, 4);
IPAddress masterIP(192, 168, 10, 2);

IPAddress gateway(192, 168, 10, 1);
IPAddress subnet(255, 255, 255, 0);

EthernetClient client;

uint16_t seq = 0;
unsigned long lastSend = 0;

//--------------------------------

void setup() {
  Serial.begin(115200);

  pinMode(W5500_RST, OUTPUT);
  digitalWrite(W5500_RST, LOW);
  delay(200);
  digitalWrite(W5500_RST, HIGH);
  delay(500);

  

  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, 36);
  
  Ethernet.init(36);
   Ethernet.begin(mac, ip, gateway, gateway, subnet);
}

//--------------------------------

void loop() {
  if (!client.connected()) {
    client.connect(masterIP, 5000);
    delay(1000);
    return;
  }

  receivePackets();

  if (millis() - lastSend > 1000) {
    lastSend = millis();
    sendJson();
  }
}

//--------------------------------

void sendJson() {
  // ==== JSON نمونه تو ====

  String json = R"rawliteral(
{"device":{"id":2,"name":"IRAN1"}}
)rawliteral";

  String packet = buildPacket(seq++, "DATA", json);

  client.println(packet);

  Serial.println("Packet Sent");
}

//--------------------------------

void receivePackets() {
  while (client.available()) {
    String packet = client.readStringUntil('#');
    packet += "#";

    uint16_t rseq;
    String type;
    String payload;

    if (parsePacket(packet, rseq, type, payload)) {
      Serial.print("RX TYPE: ");
      Serial.println(type);
    }
  }
}

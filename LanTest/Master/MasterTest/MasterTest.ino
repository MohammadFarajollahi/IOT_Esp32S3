#include <SPI.h>
#include <Ethernet_Generic.h>
#include "TransportProtocol.h"

#define MAX_CLIENTS 5

#define W5500_CS 36
#define W5500_RST 37

#define SPI_SCK 12
#define SPI_MISO 13
#define SPI_MOSI 11

byte mac[] = { 0x02, 0xAA, 0xBB, 0xCC, 0xDD, 0x10 };

IPAddress ip(192, 168, 10, 2);
IPAddress gateway(192, 168, 10, 1);
IPAddress subnet(255, 255, 255, 0);

EthernetServer server(5000);
EthernetClient clients[MAX_CLIENTS];

uint16_t lastSeq = 0;

//--------------------------------

void setup() {
  Serial.begin(115200);

  pinMode(W5500_RST, OUTPUT);
  digitalWrite(W5500_RST, LOW);
  delay(200);
  digitalWrite(W5500_RST, HIGH);
  delay(500);

  SPIClass SPI_LAN(HSPI);

  SPI_LAN.begin(12, 13, 11, 36);
  Ethernet.init(36);
  Ethernet.begin(mac, ip, gateway, gateway, subnet);

  server.begin();

  Serial.println("MASTER READY");
}

//--------------------------------

void loop() {
  checkNewClients();
  handleClients();
}

//--------------------------------

void checkNewClients() {
  EthernetClient newClient = server.available();

  if (newClient) {
    for (int i = 0; i < MAX_CLIENTS; i++) {
      // اگر slot خالی یا disconnected بود
      if (!clients[i] || !clients[i].connected()) {
        clients[i].stop();
        clients[i] = newClient;

        Serial.print("Slave Connected Slot ");
        Serial.println(i);

        break;
      }
    }
  }
}


//--------------------------------

void handleClients() {

  for (int i = 0; i < MAX_CLIENTS; i++) {

    // اگر client وجود دارد
    if (clients[i]) {

      // اگر اتصال قطع شده
      if (!clients[i].connected()) {

        Serial.print("Slave Disconnected Slot ");
        Serial.println(i);

        clients[i].stop();
        continue;
      }

      // اگر دیتا رسیده
      if (clients[i].available()) {

        String packet = clients[i].readStringUntil('#');
        packet += "#";

        uint16_t seq;
        String type;
        String payload;

        if (parsePacket(packet, seq, type, payload)) {

          Serial.println("Payload:");
          Serial.println(payload);

          // ارسال ACK
          String ack = buildPacket(seq, "ACK", "OK");
          clients[i].println(ack);
        }
      }
    }
  }
}

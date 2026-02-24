#include <SPI.h>
#include <ETH.h>
#include "TransportProtocol.h"

#define MAX_CLIENTS 5

#define W5500_CS 36
#define W5500_RST 37

#define SPI_SCK 12
#define SPI_MISO 13
#define SPI_MOSI 11

IPAddress ip(192, 168, 10, 2);
IPAddress gateway(192, 168, 10, 1);
IPAddress subnet(255, 255, 255, 0);

NetworkServer server(5000);
NetworkClient clients[MAX_CLIENTS];
unsigned long clientLastActivity[MAX_CLIENTS] = {0};  // Timestamp of last activity per client

uint16_t lastSeq = 0;

static bool eth_connected = false;

const unsigned long CLIENT_TIMEOUT = 5000;  // 5 seconds inactivity timeout
unsigned long lastLinkCheck = 0;
const unsigned long LINK_CHECK_INTERVAL = 1000;  // Check link every 1 second

// Ethernet event handler
void onEthEvent(arduino_event_id_t event, arduino_event_info_t info) {
  switch (event) {
    case ARDUINO_EVENT_ETH_START:
      Serial.println("ETH Started");
      ETH.setHostname("esp32-master");
      break;
    case ARDUINO_EVENT_ETH_CONNECTED:
      Serial.println("ETH Connected");
      break;
    case ARDUINO_EVENT_ETH_GOT_IP:
      Serial.println("ETH Got IP");
      Serial.println(ETH.localIP());
      eth_connected = true;
      server.begin();
      break;
    case ARDUINO_EVENT_ETH_DISCONNECTED:
      Serial.println("ETH Disconnected");
      eth_connected = false;
      closeAllClients();
      break;
    case ARDUINO_EVENT_ETH_STOP:
      Serial.println("ETH Stopped");
      eth_connected = false;
      break;
    default:
      break;
  }
}

// Close all clients and reset activity timestamps
void closeAllClients() {
  for (int i = 0; i < MAX_CLIENTS; i++) {
    if (clients[i]) {
      clients[i].stop();
      clientLastActivity[i] = 0;
      Serial.print("Closed client slot: ");
      Serial.println(i);
    }
  }
}

void setup() {
  Serial.begin(115200);
  while (!Serial);

  pinMode(W5500_RST, OUTPUT);
  digitalWrite(W5500_RST, LOW);
  delay(200);
  digitalWrite(W5500_RST, HIGH);
  delay(500);

  Network.onEvent(onEthEvent);

  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, W5500_CS);

  ETH.begin(ETH_PHY_W5500, 1, W5500_CS, -1, W5500_RST, SPI);  // PHY_ADDR=1 (adjust if needed)

  ETH.config(ip, gateway, subnet, gateway);

  Serial.println("MASTER READY - Waiting for ETH link...");
}

void loop() {
  // Manual link check to detect disconnects if event misses it
  if (millis() - lastLinkCheck > LINK_CHECK_INTERVAL) {
    lastLinkCheck = millis();
    if (!ETH.linkUp()) {
      if (eth_connected) {
        Serial.println("Manual detect: ETH link down");
        eth_connected = false;
        closeAllClients();
      }
    } else {
      if (!eth_connected) {
        Serial.println("Manual detect: ETH link up");
        eth_connected = true;
        server.begin();
      }
    }
  }

  if (!eth_connected) {
    delay(500);
    return;
  }

  checkNewClients();
  handleClients();
}

// Accept new clients
void checkNewClients() {
  NetworkClient newClient = server.available();
  if (newClient) {
    int freeSlot = -1;
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (!clients[i] || !clients[i].connected()) {
        freeSlot = i;
        break;
      }
    }

    if (freeSlot != -1) {
      if (clients[freeSlot]) clients[freeSlot].stop();
      clients[freeSlot] = newClient;
      clientLastActivity[freeSlot] = millis();
      Serial.print("Slave Connected - Slot: ");
      Serial.println(freeSlot);
    } else {
      // No free slots: reject new client
      newClient.stop();
      Serial.println("No free slots for new client - Rejected");
    }
  }
}

// Handle clients with timeout
void handleClients() {
  for (int i = 0; i < MAX_CLIENTS; i++) {
    if (clients[i] && clients[i].connected()) {
      if (clients[i].available()) {
        String packet = "";
        unsigned long timeout = millis() + 1000;
        while (millis() < timeout && !packet.endsWith("#")) {
          if (clients[i].available()) {
            packet += (char)clients[i].read();
          }
        }

        if (packet.endsWith("#")) {
          uint16_t seq;
          String type;
          String payload;

          if (parsePacket(packet, seq, type, payload)) {
            Serial.println("Payload:");
            Serial.println(payload);

            String ack = buildPacket(seq, "ACK", "OK");
            clients[i].print(ack);

            // Update last activity
            clientLastActivity[i] = millis();
          } else {
            Serial.println("Invalid packet received");
          }
        } else {
          Serial.println("Incomplete/timeout packet");
          while (clients[i].available()) clients[i].read();
        }
      } else {
        // Check for inactivity timeout
        if (millis() - clientLastActivity[i] > CLIENT_TIMEOUT) {
          Serial.print("Client timeout - Slot: ");
          Serial.println(i);
          clients[i].stop();
          clientLastActivity[i] = 0;
        }
      }
    } else if (clients[i]) {
      clients[i].stop();
      clientLastActivity[i] = 0;
      Serial.print("Slave Disconnected - Slot: ");
      Serial.println(i);
    }
  }
}
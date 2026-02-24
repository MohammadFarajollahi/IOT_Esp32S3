#include <SPI.h>
#include <ETH.h>
#include "TransportProtocol.h"

#define W5500_CS 36
#define W5500_RST 37

#define SPI_SCK 2
#define SPI_MISO 42
#define SPI_MOSI 1

IPAddress ip(192, 168, 10, 4);
IPAddress masterIP(192, 168, 10, 2);
IPAddress gateway(192, 168, 10, 1);
IPAddress subnet(255, 255, 255, 0);

NetworkClient client;

uint16_t seq = 0;
unsigned long lastSend = 0;
unsigned long lastReconnectAttempt = 0;
unsigned long reconnectDelay = 1500;
const unsigned long MAX_RECONNECT_DELAY = 30000;

static bool eth_connected = false;

unsigned long lastLinkCheck = 0;
const unsigned long LINK_CHECK_INTERVAL = 1000;

// Event handler
void onEthEvent(arduino_event_id_t event, arduino_event_info_t info) {
  switch (event) {
    case ARDUINO_EVENT_ETH_START:
      Serial.println("ETH Started");
      ETH.setHostname("esp32-slave");
      break;
    case ARDUINO_EVENT_ETH_CONNECTED:
      Serial.println("ETH Connected");
      break;
    case ARDUINO_EVENT_ETH_GOT_IP:
      Serial.println("ETH Got IP");
      Serial.println(ETH.localIP());
      eth_connected = true;
      break;
    case ARDUINO_EVENT_ETH_DISCONNECTED:
      Serial.println("ETH Disconnected");
      eth_connected = false;
      if (client.connected()) client.stop();
      break;
    case ARDUINO_EVENT_ETH_STOP:
      Serial.println("ETH Stopped");
      eth_connected = false;
      break;
    default:
      break;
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

  ETH.begin(ETH_PHY_W5500, 1, W5500_CS, -1, W5500_RST, SPI);

  ETH.config(ip, gateway, subnet, gateway);

  Serial.println("SLAVE READY - Waiting for ETH...");
}

void loop() {
  // Manual link check
  if (millis() - lastLinkCheck > LINK_CHECK_INTERVAL) {
    lastLinkCheck = millis();
    if (!ETH.linkUp()) {
      if (eth_connected) {
        Serial.println("Manual detect: ETH link down");
        eth_connected = false;
        if (client.connected()) client.stop();
      }
    } else {
      if (!eth_connected) {
        Serial.println("Manual detect: ETH link up");
        eth_connected = true;
      }
    }
  }

  if (!eth_connected) {
    delay(500);
    return;
  }

  if (!client.connected()) {
    if (millis() - lastReconnectAttempt >= reconnectDelay) {
      reconnect();
    }
    return;
  }

  receivePackets();

  if (millis() - lastSend >= 1000) {
    lastSend = millis();
    sendJson();
  }
}

void reconnect() {
  lastReconnectAttempt = millis();
  Serial.println("Connecting to Master...");

  client.stop();
  delay(100);

  if (client.connect(masterIP, 5000)) {
    Serial.println("Connected to Master.");
    reconnectDelay = 1500;
  } else {
    Serial.println("Connection failed.");
    reconnectDelay = min(reconnectDelay * 2, MAX_RECONNECT_DELAY);
  }
}

void sendJson() {
  String json = R"rawliteral({"device":{"id":2,"name":"IRAN1"}})rawliteral";

  String packet = buildPacket(seq++, "DATA", json);

  client.flush();
  size_t sent = client.print(packet);
  if (sent == packet.length()) {
    Serial.println("Packet Sent OK");
  } else {
    Serial.printf("Send failed - sent %d/%d bytes → Disconnect\n", sent, packet.length());
    client.stop();
  }
}

void receivePackets() {
  if (client.available()) {
    String packet = "";
    unsigned long timeout = millis() + 1000;
    while (millis() < timeout && !packet.endsWith("#")) {
      if (client.available()) {
        packet += (char)client.read();
      }
    }

    if (packet.endsWith("#")) {
      uint16_t rseq;
      String type;
      String payload;
      if (parsePacket(packet, rseq, type, payload)) {
        Serial.print("RX TYPE: ");
        Serial.println(type);
      } else {
        Serial.println("Invalid packet");
      }
    } else {
      Serial.println("Incomplete packet");
      while (client.available()) client.read();
    }
  }
}
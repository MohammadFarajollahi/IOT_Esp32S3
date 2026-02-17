#pragma once

#include <Arduino.h>

#define FRAME_START '@'
#define FRAME_END   '#'

// ================= CRC16 =================

uint16_t crc16(const uint8_t* data, uint16_t len)
{
  uint16_t crc = 0xFFFF;

  for (uint16_t i = 0; i < len; i++)
  {
    crc ^= data[i];

    for (uint8_t j = 0; j < 8; j++)
    {
      if (crc & 1)
        crc = (crc >> 1) ^ 0xA001;
      else
        crc >>= 1;
    }
  }
  return crc;
}

// ================= BUILD PACKET =================

String buildPacket(uint16_t seq,
                   String type,
                   String payload)
{
  uint16_t len = payload.length();

  String header = String(seq) + "|" + type + "|" + String(len) + "|";

  String body = header + payload;

  uint16_t crc = crc16((uint8_t*)body.c_str(), body.length());

  String packet = "@";
  packet += body;
  packet += "|";
  packet += String(crc, HEX);
  packet += "#";

  return packet;
}

// ================= PARSE PACKET =================

bool parsePacket(String packet,
                 uint16_t &seq,
                 String &type,
                 String &payload)
{
  if (!packet.startsWith("@") || !packet.endsWith("#"))
    return false;

  packet.remove(0,1);
  packet.remove(packet.length()-1);

  int lastSep = packet.lastIndexOf('|');

  String body = packet.substring(0,lastSep);
  String crcStr = packet.substring(lastSep+1);

  uint16_t crcRecv = strtol(crcStr.c_str(), NULL, 16);
  uint16_t crcCalc = crc16((uint8_t*)body.c_str(), body.length());

  if (crcRecv != crcCalc)
    return false;

  // استخراج فیلدها
  int p1 = body.indexOf('|');
  int p2 = body.indexOf('|',p1+1);
  int p3 = body.indexOf('|',p2+1);

  seq = body.substring(0,p1).toInt();
  type = body.substring(p1+1,p2);
  payload = body.substring(p3+1);

  return true;
}

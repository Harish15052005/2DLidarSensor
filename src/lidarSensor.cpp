#include "LidarSensor.h"

#define PACKET_HEADER_1 0xAA
#define PACKET_HEADER_2 0x55

void LidarSensor::begin(Stream& serialPort) {
  lidarSerial = &serialPort;
  const uint8_t START_SCAN_CMD[2] = { 0xA5, 0x60 };
  lidarSerial->write(START_SCAN_CMD, 2);
}

void LidarSensor::update() {
  static uint8_t i = 0;
  while (lidarSerial->available()) {
    uint8_t bte = lidarSerial->read();

    // Detect start of packet
    if (i == 0 && bte != PACKET_HEADER_1) continue;
    if (i == 1 && bte != PACKET_HEADER_2) { i = 0; continue; }

    packet[i++] = bte;

    // Wait until we have enough bytes to determine packet length
    if (i == 4) continue;

    // Once sample count is known, calculate full packet size
    if (i > 4) {
      uint8_t sampleCount = packet[3];
      uint16_t expectedLength = 10 + (sampleCount * 3);
      if (i >= expectedLength) {
        parsePacket(packet, sampleCount);
        i = 0;
        break;
      }
    }
  }
}

void LidarSensor::parsePacket(uint8_t* pkt, uint8_t sampleCount) {
  uint16_t angle_start_raw = ((pkt[5] << 7) | (pkt[4] >> 1));
  uint16_t angle_end_raw = ((pkt[7] << 7) | (pkt[6] >> 1));

  float angle_start = angle_start_raw / 64.0f;
  float angle_end = angle_end_raw / 64.0f;

  float angle_diff = angle_end - angle_start;
  if (angle_diff < 0) angle_diff += 360.0f;

  for (int i = 0; i < sampleCount; i++) {
    float dist = ((pkt[12 + (3 * i)] << 6) | (pkt[11 + (3 * i)] >> 2)) / 10.0;
    float angle = angle_start + (angle_diff * i) / (sampleCount - 1.0f);
    if (angle >= 360.0f) angle -= 360.0f;

    uint16_t index = uint16_t(angle) % 360;
    distances[index] = dist;
  }
}

float LidarSensor::getDistance(uint16_t angle) {
  angle = angle % 360;
  return distances[angle];
}

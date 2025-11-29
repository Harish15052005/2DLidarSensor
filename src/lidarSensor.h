#ifndef LIDARSENSOR_H
#define LIDARSENSOR_H

#include <Arduino.h>

class LidarSensor {
  public:
    void begin(Stream& serialPort);
    void update();
    float getDistance(uint16_t angle); // 0–359 degrees

  private:
    Stream* lidarSerial;
    uint8_t packet[256];
    float distances[360] = {0};
    uint16_t packetIndex = 0;
    bool packetStarted = false;

    void parsePacket(uint8_t* pkt, uint8_t sampleCount);
};

#endif

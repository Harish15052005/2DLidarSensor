/*
AUTHOR: Vinay Gadariya, Harish Kumawat
TEAM ROBOCON LDCE
*/
#include "LidarSensor.h"

HardwareSerial SerialE(PB7, PB6);
LidarSensor lidar;

void setup() {
  Serial.begin(115200);
  SerialE.begin(230400);

  delay(1000);
  Serial.println("Starting LIDAR...");
  lidar.begin(SerialE);
}

void loop() {
  lidar.update();
  // if(Serial.available())
  // { 
  //   Serial.println(lidar.getDistance(Serial.parseInt()));
  // }
  Serial.print("0: ");Serial.print(lidar.getDistance(0));
  Serial.print("\t90: ");Serial.print(lidar.getDistance(90));
  Serial.print("\t180: ");Serial.print(lidar.getDistance(180));
  Serial.print("\t270: ");Serial.print(lidar.getDistance(270));
  Serial.println();
}

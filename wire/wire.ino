#include <Wire.h>

void setup() {

  Serial.begin(9600);

  Wire.begin();

  Serial.println("I2C Communication Started");

}

void loop() {

  Wire.beginTransmission(0x68);

  Wire.write(0x75);

  Wire.endTransmission();

  Wire.requestFrom(0x68, 1);

  if (Wire.available()) {

    int data = Wire.read();

    Serial.print("MPU6050 WHO_AM_I: ");

    Serial.println(data, HEX);

  }

  delay(1000);

}
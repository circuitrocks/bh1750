/*
 * BH1750 Ambient Light Readout
 * -----------------------------
 * Reads ambient light level (lux) from a BH1750FVI digital light sensor
 * over I2C — no external library required, just the built-in Wire library.
 *
 * Target board: Arduino Uno (or any 5V Arduino)
 * Wiring (BH1750 / GY-302 breakout):
 *   BH1750 VCC  -> Arduino 5V (or 3.3V — module has onboard regulator)
 *   BH1750 GND  -> Arduino GND
 *   BH1750 SCL  -> Arduino A5
 *   BH1750 SDA  -> Arduino A4
 *   BH1750 ADDR -> not connected (defaults to address 0x23)
 *
 * Open Serial Monitor at 9600 baud after upload.
 *
 * (c) 2026 Circuitrocks. Released under the MIT License.
 * https://github.com/circuitrocks
 */

#include <Wire.h>

// I2C address: 0x23 with ADDR pin low (default), 0x5C with ADDR pin high.
const uint8_t BH1750_ADDR = 0x23;

// Mode commands (from the BH1750 datasheet)
const uint8_t POWER_ON               = 0x01;
const uint8_t CONTINUOUS_H_RES_MODE  = 0x10;  // 1 lx resolution, ~120 ms per measurement

void writeCommand(uint8_t cmd) {
  Wire.beginTransmission(BH1750_ADDR);
  Wire.write(cmd);
  Wire.endTransmission();
}

void setup() {
  Serial.begin(9600);
  Wire.begin();

  writeCommand(POWER_ON);
  writeCommand(CONTINUOUS_H_RES_MODE);
  delay(180);   // first measurement takes up to ~180 ms in H-resolution mode

  Serial.println(F("BH1750 ready."));
  Serial.println(F("Light (lx)"));
}

void loop() {
  Wire.requestFrom(BH1750_ADDR, (uint8_t)2);
  if (Wire.available() == 2) {
    uint16_t raw = ((uint16_t)Wire.read() << 8) | Wire.read();

    // Datasheet: lux = raw / 1.2 (continuous H-resolution mode, MTreg default).
    float lux = raw / 1.2f;
    Serial.println(lux, 1);
  } else {
    Serial.println(F("Read failed."));
  }

  delay(500);
}

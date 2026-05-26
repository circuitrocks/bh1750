# BH1750 — ambient light sensor

Sample sketch for the **[BH1750FVI Digital Light Sensor](https://circuit.rocks/products/digital-light-sensor-bh1750fvi)**, sold by [Circuitrocks](https://circuit.rocks/).

This example reads ambient light in lux from a BH1750 over I2C using only the built-in `Wire` library — **no external library required**.

## What you need

- 1x BH1750 / GY-302 module
- 1x Arduino Uno (or compatible)
- 4x jumper wires

## Wiring

| BH1750 pin | Arduino Uno pin |
|------------|-----------------|
| VCC        | 5V (or 3.3V)    |
| GND        | GND             |
| SCL        | A5              |
| SDA        | A4              |
| ADDR       | not connected   |

The GY-302 breakout has a 3.3 V regulator on board, so 5 V on VCC is fine. Leaving ADDR floating gives I2C address `0x23`. Tying it to VCC moves the address to `0x5C` — useful if you want two BH1750s on the same bus.

For 3.3 V boards (ESP32, Pi Pico, etc.), use that board's I2C pins. No code change needed.

## How to use

1. Open `bh1750.ino` in the Arduino IDE.
2. Select **Tools → Board → Arduino Uno** and the correct COM port.
3. Click **Upload**.
4. Open **Tools → Serial Monitor**, baud rate **9600**.
5. Cover and uncover the sensor — the lux reading should drop and rise.

## What the values mean

- **lx (lux)** — measured ambient light intensity. Reference values:
  - Direct sunlight: 30,000–100,000 lx
  - Bright office: 300–500 lx
  - Living room at night: 10–50 lx
  - Moonlight: <1 lx

The sketch uses **continuous H-resolution mode** (1 lx resolution, ~120 ms per measurement, 1–65535 lx range).

## Datasheet

[BH1750FVI datasheet (Rohm, PDF)](https://www.mouser.com/datasheet/2/348/bh1750fvi-e-186247.pdf)

## Troubleshooting

- **"Read failed"** — check VCC and GND first, then SDA/SCL. Swapping SDA/SCL is the most common mistake.
- **Always 0 or always 65535** — sensor isn't being initialized properly. Make sure the sketch's `setup()` ran (try resetting the board).
- **Values seem too dim** — the sensor is sensitive to direct lighting angle. Real lux meters cosine-correct the angle; this module does not.

## License

MIT — see [LICENSE](LICENSE).

## Got stuck?

Drop by [circuit.rocks](https://circuit.rocks/) — happy to help our customers get their modules working.

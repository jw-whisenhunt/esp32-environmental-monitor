# ESP32-S3 Environmental Monitor

Temperature and humidity monitor I'm building in C on an ESP32-S3 using ESP-IDF.
It reads an SHT41 sensor over I2C, shows readings on an OLED, and triggers alerts.

Status: code complete, hardware testing next

## What's done
- [x] SHT41 driver written from the datasheet (I2C read, CRC check, conversions)
- [x] Tested the CRC and conversion math on my laptop before having the board
- [x] I2C bus set up so the sensor and OLED can share it
- [x] SSD1306 OLED driver with a framebuffer and my own font and text drawing
- [x] Humidity and temperature alerts with an LED and buzzer, tracked with bit flags
- [x] Split into FreeRTOS sensor and display tasks that pass readings through a queue
- [x] Tested the OLED text drawing and alert logic on my laptop (printed framebuffer in terminal)

## What's next
- [ ] Test everything on the board

## Hardware
- ESP32-S3-DevKitC-1
- SHT41 sensor
- 0.96" SSD1306 OLED
- LED with 220 Ω resistor
- Active buzzer with NPN transistor and 1 kΩ resistor

## Wiring
SDA to GPIO 8, SCL to GPIO 9, VIN to 3V3, GND to GND.

LED on GPIO 4, buzzer on GPIO 5 (through the transistor).

![Wiring diagram](docs/wiring.png)

## Building
Built with ESP-IDF v5.5.7. Open in VS Code with the ESP-IDF extension, or run
`idf.py build flash monitor`.
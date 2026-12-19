# Bench board: Waveshare ESP32-P4-Module-DEV-KIT

Amazon ASIN B0F2MP483W. Bought by Vaughn 2026-12-19 as the PTZ Deck Touch
test-bench board (production board is the ESP32-P4-WIFI6-POE-ETH, SKU 32832,
arriving Dec 24). Pinout graphic saved alongside this file:
ESP32-P4-Module-DEV-KIT-pinout.png (from Vaughn's screenshot of the listing,
2026-12-19). Transcription below is from that graphic - verify against
Waveshare's wiki before wiring anything critical.

## Board facts (from the listing graphic)
- ESP32-P4-Module: ESP32-P4NRW32 + ESP32-C6, 16 MB NOR flash, 32 MB PSRAM
- Board outline 85.00 x 56.00 mm; mounting holes 58.00 x 49.00 mm
- USB: dual-stack Type-A blocks = 4x USB-A 2.0 HS ports via expansion;
  HOST or DEVICE selected by jumper - SET JUMPER TO HOST for deck/camera tests
- RJ45 100M Ethernet; PoE is a header for an add-on module (not built in)
- Type-C UART connector (power, flashing, debug); second Type-C (power, flashing)
- TF (microSD) slot on the back; RTC battery header; onboard mic; speaker header
- MIPI-DSI display and MIPI-CSI camera connectors

## 40-pin header (as printed in the graphic, top to bottom)

| Left | Right |
|---|---|
| 3V3 | 5V |
| SDA (GPIO7) | 5V |
| SCL (GPIO8) | GND |
| GPIO23 | TXD (GPIO37) |
| GND | RXD (GPIO38) |
| GPIO21 | GPIO22 |
| GPIO20 | GND |
| GPIO6 | GPIO5 |
| 3V3 | GPIO4 |
| GPIO3 | GND |
| GPIO2 | GPIO1 |
| GPIO0 | GPIO36 |
| GND | GPIO32 |
| GPIO24 | GND |
| GPIO33 | GPIO25 |
| GPIO26 | GPIO54 |
| GPIO48 | GND |
| GPIO53 | GPIO46 |
| GPIO47 | GPIO27 |
| GND | GPIO45 |

## Cautions
- This header pinout is NOT the same as the production board (SKU 32832).
  Bench wiring does not transfer pin-for-pin; firmware logic carries over,
  GPIO assignments must be remapped for the production board.
- This board does not fit the V3.5 case (different size, holes, port layout).
  Bench only.

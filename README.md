/*
  ESP32-S3-DevKitC-1 WROOM Pinout (ASCII diagram)
  ----------------------------------------------
✅❌⭕️
  +-----------------------------------------------------------------------------------------+
  |                                     (Antenna)                                            |
  |                                      /-----\                                             |
  |                                      |     |                                             |
  |                                      \-----/                                             |
  | ❌ (1) 3V3 o--+                                                            +--o GND (44) |
  | ❌ (2) 3V3 o--+                                                  +--o GPIO43 (TXD0) (43) |
  | ⭕️ (3) RST o--+                                                  +--o GPIO44 (RXD0) (42) |
  | ⭕️ (4) GPIO4  (A3, T4) o--+                                    +--o GPIO1  (A0, T1) (41) |
  | ⭕️ (5) GPIO5  (A4, T5) o--+                                    +--o GPIO2  (A1, T2) (40) |
  | ⭕️ (6) GPIO6  (A5, T6) o--+                                      +--o GPIO42 (MTMS) (39) |
  | ⭕️ (7) GPIO7  (A6, T7) o--+                                      +--o GPIO41 (MTDI) (38) |
  | ⭕️ (8) GPIO15 (A8, T8) o--+                                      +--o GPIO40 (MTDO) (37) |
  | ⭕️ (9) GPIO16 (A9, T9) o--+                                      +--o GPIO39 (MTCK) (36) |
  | ✅(10) GPIO17 (A10, T10) o--+                                   +--o GPIO38 (FSPIWP) (35) |
  | ✅(11) GPIO18 (A11, T11) o--+         +------------------+       +--o GPIO37 (FSPID) (34) |
  | ✅(12) GPIO8  (A12, T12, SDA) o--+    |                  |       +--o GPIO36 (FSPIQ) (33)✅ |
  | ✅(13) GPIO3  (A2, T3) o--+           |  ESP32-S3-WROOM  |     +--o GPIO35 (FSPICS0) (32)✅ |
  | ⭕️(14) GPIO46 (BOOT) o--+             |                  |        +--o GPIO0  (BOOT) (31) |
  | ⭕️(15) GPIO9  (A13, T13, SCL) o--+    |      [BOOT]      |        +--o GPIO45 (VSPI) (30) |
  | ✅(16) GPIO10 (A14, T14) o--+         |      [RESET]     |      +--o GPIO48 (SPICLK) (29) |
  | ✅(17) GPIO11 (A15, T15) o--+         +------------------+    +--o GPIO47 (SPICLK_P) (28) |
  | ✅(18) GPIO12 (A16, T16) o--+                                            +--o GPIO21 (27) |
  | ✅(19) GPIO13 (A17, T17) o--+                            +--o GPIO20 (USB_D+, U1CTS) (26) |
  | ✅(20) GPIO14 (A18, T18) o--+                            +--o GPIO19 (USB_D-, U1RTS) (25) |
  | ❌(21) 5V0 (VIN) o--+                                                       +--o GND (24)❌|
  | ❌(22) GND o--+                                                             +--o GND (23)❌|
  |                                      [ USB-C ]                                              |
  +-----------------------------------------------------------------------------------------+

  Qisqartmalar:
  A_  = ADC kanali (Analog-to-Digital Converter)
  T_  = Touch sensori kanali
  SDA = I2C Data liniyasi
  SCL = I2C Clock liniyasi
  RX/TX = UART porti
  FSPI/VSPI = SPI interfeyslari
  MT.. = JTAG pinlari
*/



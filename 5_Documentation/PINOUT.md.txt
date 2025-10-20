# ESPiezometer – Firmware Electrical PINOUT Reference (ESP32-C3)

This document lists the pin assignments used in the ESPiezometer firmware.  
It is intended as a **quick reference** for developers or users performing custom hardware adaptations, breadboard testing, or PCB modifications.

> **Note:** The ESPiezometer PCB integrates these connections via JST headers. However, this reference is provided in support of open hardware modification and clarity in interface documentation (OSHWA compliance).

---

## Pin Mapping Table

| ESP32-C3 Pin | Function | Connected To | Notes |
|-------------|----------|-------------|------|
| **GPIO 8**  | I2C SDA | OLED SDA | Requires 4.7 kΩ pull-up |
| **GPIO 9**  | I2C SCL | OLED SCL | Requires 4.7 kΩ pull-up |
| **GPIO 4**  | UART1 TX | RS485 Transceiver DI | Auto-direction type; no DE/RE control required |
| **GPIO 3**  | UART1 RX | RS485 Transceiver RO | Must share common ground with ESP32 |
| **GPIO 5**  | Mode Switch | LOW = BLE Advertising ON / HIGH = Sleep Mode |
| **5V (VIN)** | Power Input | External power or USB 5V input |
| **3.3V Output** | Peripheral Power | OLED VCC |
| **GND** | Common Ground | All modules must reference same ground line |

---

## Notes on Hardware Power Layout

- The ESP32-C3 is powered via **5V VIN or USB input**.  
- The onboard regulator provides a **3.3V output**, powering OLED module.
- **All peripherals must share a common ground** to avoid communication instability.
- No GPIOs are used for RS485 direction control, as the selected transceiver module includes **automatic TX/RX switching**.

---

This file is provided to enhance **hardware transparency and modification capability**, in accordance with **OSHWA open hardware documentation requirements**.

End of `PINOUT.md`.

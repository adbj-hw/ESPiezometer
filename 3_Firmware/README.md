# ESPiezometer Firmware Package

This directory contains the firmware used by the ESPiezometer device.  
The firmware runs on **ESP32-C3**, using the **Arduino framework**, and enables RS485 Modbus reading, OLED display output, BLE transmission, and optional low-power operation for field use.

---

### Version and Licensing

| Field | Value |
|------|------|
| **Firmware Version** | v1.0.0 |
| **Platform** | ESP32-C3 (Arduino Core) |
| **License** | GNU General Public License v3.0 (GPLv3) |
| **Author** | Armando Blanco (2025) |

This firmware is released under **GPLv3** to ensure source-level transparency and modification rights for open hardware certification.

---

### Included Files

| File | Description |
|------|------------|
| `ESPiezometer_firmware.ino` | Main firmware source code |
| `README.md` | This documentation file |
| `LICENSE.txt` | Full GPLv3 license text |

---

### Build Requirements (Tested Environment)

| Component | Version Used |
|----------|-------------|
| **Arduino IDE** | 2.3.4 |
| **ESP32 Board Core (Espressif)** | 3.3.2 |
| **Adafruit_GFX** | 1.12.3 |
| **Adafruit_SSD1306** | 2.5.15 |
| **BLE Stack** | Included in ESP32 Arduino Core (no external installation required) |

---

### Upload Instructions

1. Install **ESP32 support** in Arduino IDE (`https://dl.espressif.com/dl/package_esp32_index.json`)
2. Open `ESPiezometer_firmware.ino`
3. Select board: **ESP32C3 Dev Module**
4. Install required Adafruit libraries via Library Manager
5. Connect via USB-C and upload the firmware

---

### Hardware Pin Reference (for firmware configuration)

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

### BLE Protocol Summary (Mobile App Integration)

| Property | Value |
|---------|------|
| **Service UUID** | `4fafc201-1fb5-459e-8fcc-c5c9c331914b` |
| **Characteristic UUID** | `beb5483e-36e1-4688-b7f5-ea07361b26a8` |
| **Transmission Method** | **GATT Notification** (automatic push, no polling) |
| **Payload Format** | `RAW_LEVEL_m,CORRECTED_LEVEL_m,TEMP_C` |
| **Example Packet** | `1.23,1.21,22.45` |

---

### Feature Summary

| Feature | Description |
|--------|------------|
| **Sensor Interface** | RS485 Modbus RTU with CRC validation and timeout protection |
| **Display Output** | SSD1306 OLED via I2C |
| **Wireless Telemetry** | BLE GATT Notify, CSV ASCII format |
| **Compensation Model** | Water density correction based on **Kell (1975)** formulation |
| **Low-Power Behavior** | Optional `esp_light_sleep_start()` when BLE is disabled |
| **Field Control** | Hardware switch enables dynamic enable/disable of BLE advertising |
| **Non-Blocking Design** | Byte-wise Modbus read with CPU yield for BLE scheduler stability |

---

### Notes

The Android App (APK and editable `.aia` source) is located separately under `/4_Mobile_App/`.  
This firmware version matches that app's expected UUID and notification format without modification.

---

End of documentation entry for `/3_Firmware/ESPiezometer Firmware Package`.

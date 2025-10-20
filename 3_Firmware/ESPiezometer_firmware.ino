/*
 * ESPiezometer Firmware (BLE classic, Modbus RTU, OLED)
 * -----------------------------------------------------
 * Version: v1.0.0
 * Platform: ESP32-C3 (Arduino Core >= 3.0.0)
 * Author: Armando Blanco (2025)
 * License: GNU General Public License v3.0 (GPLv3)
 *
 * Description:
 *   Open-source firmware for the ESPiezometer device. It reads a submersible
 *   piezometric sensor over RS485/Modbus RTU, applies temperature-based water
 *   density correction, displays data on an OLED (SSD1306), and transmits via
 *   BLE notifications to an Android app.
 *
 *   The BLE "option B" behavior is implemented: a physical switch controls
 *   start/stop of BLE advertising (BLE stack remains initialized). Light sleep
 *   is used only when the switch is in "sleep" mode AND no BLE client is connected.
 *
 * Key Features:
 *   - RS485 Modbus RTU with per-byte timeout and CRC check
 *   - OLED display (Adafruit SSD1306)
 *   - BLE classic stack (ESP32 BLE Arduino), notify CSV payload
 *   - Low-power policy with light sleep (non-intrusive)
 *   - Robust initialization and non-blocking behavior
 *
 * Data/Physics Notes:
 *   - Water density correction follows Kell (1975).
 *     Reference: G. S. Kell, "Density, thermal expansivity, and compressibility of liquid water
 *     from 0° to 150°C," Journal of Chemical & Engineering Data, 20(1), 97–105 (1975).
 *
 * BLE Protocol:
 *   Service UUID:       4fafc201-1fb5-459e-8fcc-c5c9c331914b
 *   Characteristic UUID: beb5483e-36e1-4688-b7f5-ea07361b26a8 (Notify)
 *   Payload (ASCII CSV): RAW_LEVEL_m,CORRECTED_LEVEL_m,TEMP_C
 *   Example: "1.23,1.21,22.45"
 *
 * Build Requirements (tested):
 *   - Arduino IDE >= 2.3.4
 *   - Arduino-ESP32 Core >= 3.3.2
 *   - Adafruit_GFX >= 1.12.3
 *   - Adafruit_SSD1306 >= 2.5.15
 *   - ESP32 BLE Arduino : Included in core (no external installation)
 *
 * Hardware Pinout (ESP32-C3):
 *   - GPIO 8 : I2C SDA  -> OLED SDA (with pull-up ~4.7kΩ)
 *   - GPIO 9 : I2C SCL  -> OLED SCL (with pull-up ~4.7kΩ)
 *   - GPIO 4  : UART1 TX -> RS485 Transceiver DI (auto-direction module, no DE/RE control required)
 *   - GPIO 3  : UART1 RX -> RS485 Transceiver RO
 *   - GPIO 5 : Mode switch (INPUT_PULLUP). LOW=active (BLE ON), HIGH=sleep mode
 *   - 3V3/GND to peripherals as required (OLED)
 *
 * OSHWA/HX Notes:
 *   - Include BOM, wiring diagram, and app package in the repository.
 *   - Provide library/version info and flashing instructions in README.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU GPLv3 as published by the Free Software Foundation.
 * See LICENSE.txt for details.
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// BLE
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#include "esp_sleep.h"
#include <cmath>

// CONFIGURATION
constexpr uint16_t SCREEN_WIDTH  = 128;
constexpr uint16_t SCREEN_HEIGHT = 64;
constexpr int8_t   OLED_RESET    = -1;
constexpr uint8_t  I2C_SDA       = 8;
constexpr uint8_t  I2C_SCL       = 9;

constexpr uint8_t  MODBUS_TXD_PIN = 4;
constexpr uint8_t  MODBUS_RXD_PIN = 3;

constexpr uint8_t  SLEEP_CONTROL_PIN = 5;   // Physical switch: LOW=active (BLE advertising allowed), HIGH=sleep mode

constexpr uint32_t MODBUS_BAUDRATE           = 9600;
constexpr uint32_t MODBUS_BYTE_TIMEOUT_MS    = 100;
constexpr uint32_t DISPLAY_UPDATE_INTERVAL_MS= 2000;

// BLE UUIDs
static const char* SERVICE_UUID        = "4fafc201-1fb5-459e-8fcc-c5c9c331914b";
static const char* CHARACTERISTIC_UUID = "beb5483e-36e1-4688-b7f5-ea07361b26a8";

// Globals
bool bleAdvertisingActive = false;  // Current advertising state
bool deviceConnected      = false;  // BLE client connection state
bool oledOk               = false;  // OLED availability flag

float levelCorrected = 0.0f;

// Error codes for Modbus
enum class ModbusError : int {
  SUCCESS = 0,
  TIMEOUT,
  CRC,
  COMMUNICATION,
  INVALID_RESPONSE
};

struct SensorData {
  float value1;            // Level (m)
  float value2;            // Temperature (°C)
  unsigned long timestamp; // Timestamp (ms since boot)
  ModbusError lastError;
};

// Modbus command (ID=0x01, Read 4 Holding Registers starting at 0x0000)
const uint8_t MODBUS_READ_CMD[] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x04, 0x44, 0x09};
uint8_t modbusResponseBuffer[13]; // Expected: 11 bytes data + 2 CRC

HardwareSerial& modbusSerial = Serial1;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// BLE objects
BLEServer*        pServer        = nullptr;
BLEService*       pService       = nullptr;
BLECharacteristic* pCharacteristic = nullptr;
BLEAdvertising*   pAdvertising   = nullptr;

SensorData sensorData {0.0f, 0.0f, 0, ModbusError::SUCCESS};
unsigned long readingCount = 0;

// Forward Declarations
void initializeSystem();
ModbusError readModbusSensor();
bool sendModbusRequest(const uint8_t* request, size_t length);
bool receiveModbusResponse(uint8_t* response, size_t expectedLength);
bool validateModbusCRC(const uint8_t* buffer, size_t dataLength);
uint16_t calculateModbusCRC(const uint8_t* buffer, size_t length);
float convertModbusBytesToFloat(uint8_t b1, uint8_t b2, uint8_t b3, uint8_t b4);
void updateDisplay(const SensorData* data);
float calculateWaterDensity(float tempC);
const char* modbusErrToStr(ModbusError e);

// BLE Callbacks
class ServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) override {
    deviceConnected = true;
    Serial.println("BLE: Client connected");
  }
  void onDisconnect(BLEServer* pServer) override {
    deviceConnected = false;
    Serial.println("BLE: Client disconnected");
    // Resume advertising only if switch allows it and we were advertising before
    if (bleAdvertisingActive && pAdvertising) {
      pAdvertising->start();
      Serial.println("BLE: Advertising restarted");
    }
  }
};

// Initialization
void initializeSystem() {
  Serial.begin(115200);
  // Power-up stabilization: allow regulators, OLED, RS485 to settle.
  delay(300);

  Serial.println("=== ESPiezometer init ===");

  // RS485 serial
  modbusSerial.begin(MODBUS_BAUDRATE, SERIAL_8N1, MODBUS_TXD_PIN, MODBUS_RXD_PIN);
  Serial.println("RS485: initialized");

  // OLED / I2C
  Wire.begin(I2C_SDA, I2C_SCL);
  oledOk = display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  if (!oledOk) {
    Serial.println("WARN: OLED not initialized. Continuing headless (BLE/Modbus still active).");
  } else {
    Serial.println("OLED: initialized");
  }

  // BLE classic (initialized but advertising OFF by default; switch controls advertising)
  BLEDevice::init("ESPiezometer");
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new ServerCallbacks());

  pService = pServer->createService(SERVICE_UUID);
  pCharacteristic = pService->createCharacteristic(
                      CHARACTERISTIC_UUID,
                      BLECharacteristic::PROPERTY_NOTIFY
                    );

  // User descriptor + CCCD
  auto* pDesc = new BLEDescriptor(BLEUUID((uint16_t)0x2901));
  pDesc->setValue("Format: raw_level_m,corrected_level_m,temp_c");
  pCharacteristic->addDescriptor(pDesc);
  pCharacteristic->addDescriptor(new BLE2902()); // enables notifications on client

  pService->start();

  pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);

  Serial.println("BLE: initialized (advertising OFF)");

  // Mode switch
  pinMode(SLEEP_CONTROL_PIN, INPUT_PULLUP);

  // Initial banner
  if (oledOk) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);  display.print("ESPiezometer v1.0.0");
    display.setCursor(0, 12); display.print("Init OK");
    display.display();
  }
}

// === Modbus Read ===
ModbusError readModbusSensor() {
  if (!sendModbusRequest(MODBUS_READ_CMD, sizeof(MODBUS_READ_CMD))) {
    return ModbusError::COMMUNICATION;
  }
  if (!receiveModbusResponse(modbusResponseBuffer, sizeof(modbusResponseBuffer))) {
    return ModbusError::TIMEOUT;
  }
  if (!validateModbusCRC(modbusResponseBuffer, 11)) {
    return ModbusError::CRC;
  }
  // Basic response check: address=0x01, function=0x03
  if (modbusResponseBuffer[0] != 0x01 || modbusResponseBuffer[1] != 0x03) {
    return ModbusError::INVALID_RESPONSE;
  }

  sensorData.value1 = convertModbusBytesToFloat(
    modbusResponseBuffer[3], modbusResponseBuffer[4],
    modbusResponseBuffer[5], modbusResponseBuffer[6]
  );
  sensorData.value2 = convertModbusBytesToFloat(
    modbusResponseBuffer[7], modbusResponseBuffer[8],
    modbusResponseBuffer[9], modbusResponseBuffer[10]
  );
  sensorData.timestamp = millis();
  sensorData.lastError = ModbusError::SUCCESS;
  return ModbusError::SUCCESS;
}

bool sendModbusRequest(const uint8_t* request, size_t length) {
  size_t bytesSent = modbusSerial.write(request, length);
  modbusSerial.flush();
  return (bytesSent == length);
}

// Byte-wise receive with timeout; yields CPU via delay(1) to keep BLE stable
bool receiveModbusResponse(uint8_t* response, size_t expectedLength) {
  size_t bytesRead = 0;
  unsigned long lastByteTime = millis();

  while (bytesRead < expectedLength) {
    if (modbusSerial.available()) {
      response[bytesRead++] = modbusSerial.read();
      lastByteTime = millis();
    }
    if ((millis() - lastByteTime) > MODBUS_BYTE_TIMEOUT_MS) {
      return false;
    }
    delay(1); // relieve scheduler
  }
  return true;
}

uint16_t calculateModbusCRC(const uint8_t* buffer, size_t length) {
  uint16_t crc = 0xFFFF;
  for (size_t i = 0; i < length; i++) {
    crc ^= buffer[i];
    for (int j = 0; j < 8; j++) {
      if (crc & 0x0001) {
        crc >>= 1;
        crc ^= 0xA001;
      } else {
        crc >>= 1;
      }
    }
  }
  return crc;
}

bool validateModbusCRC(const uint8_t* buffer, size_t dataLength) {
  uint16_t calculatedCRC = calculateModbusCRC(buffer, dataLength);
  uint16_t receivedCRC   = (buffer[dataLength + 1] << 8) | buffer[dataLength];
  return (calculatedCRC == receivedCRC);
}

// Modbus registers are two consecutive 16-bit words (ABCD big-endian) -> float (IEEE754)
float convertModbusBytesToFloat(uint8_t b1, uint8_t b2, uint8_t b3, uint8_t b4) {
  uint8_t dataArray[] = { b4, b3, b2, b1 }; // Reorder to native endian for float
  float value;
  memcpy(&value, dataArray, sizeof(value));
  return value;
}

// Water density (Kell, 1975); valid approx. 0–35 °C for environmental monitoring
float calculateWaterDensity(float tempC) {
  const float numerator =
      999.83952f
    + 16.945176f        * tempC
    - 0.0079870401f     * powf(tempC, 2)
    - 0.000046170461f   * powf(tempC, 3)
    + 0.00000010556302f * powf(tempC, 4)
    - 0.00000000028054253f * powf(tempC, 5);
  const float denominator = 1.0f + 0.01689785f * tempC;
  return numerator / denominator;
}

const char* modbusErrToStr(ModbusError e) {
  switch (e) {
    case ModbusError::SUCCESS:          return "OK";
    case ModbusError::TIMEOUT:          return "TIMEOUT";
    case ModbusError::CRC:              return "CRC";
    case ModbusError::COMMUNICATION:    return "COMM";
    case ModbusError::INVALID_RESPONSE: return "RESP";
    default:                            return "UNK";
  }
}

// === OLED Rendering (safe if OLED present) ===
void updateDisplay(const SensorData* data) {
  if (!oledOk) return; // headless mode allowed

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.print("ESPiezometer v1.0.0");

  display.setCursor(0, 16);
  display.print("Raw L: ");
  display.print(data->value1, 2);
  display.print(" m");

  display.setCursor(0, 26);
  display.print("Temp : ");
  display.print(data->value2, 2);
  display.print(" C");

  display.setCursor(0, 36);
  display.print("Corr : ");
  display.print(levelCorrected, 2);
  display.print(" m");

  display.setCursor(0, 50);
  if (data->lastError == ModbusError::SUCCESS) {
    display.print("OK #");
    display.print(readingCount);
  } else {
    display.print("ERR ");
    display.print(modbusErrToStr(data->lastError));
  }

  display.display();
}

//  setup — entry point, called once on boot. Initializes all systems.
void setup() { initializeSystem(); }

// main loop
void loop() {
  static unsigned long lastUpdate = 0;
  const unsigned long now = millis();

  // Physical switch: HIGH = sleep mode (advertising off), LOW = active (advertising on)
  const bool sleepMode = digitalRead(SLEEP_CONTROL_PIN);

  // BLE advertising controlled by switch (Option B)
  if (!sleepMode && !bleAdvertisingActive) {
    if (pAdvertising) {
      pAdvertising->start();
      bleAdvertisingActive = true;
      Serial.println("BLE: Advertising started");
    }
  } else if (sleepMode && bleAdvertisingActive) {
    if (pAdvertising) {
      pAdvertising->stop();
      bleAdvertisingActive = false;
      Serial.println("BLE: Advertising stopped");
    }
  }

  // Acquisition & notify loop
  if (now - lastUpdate >= DISPLAY_UPDATE_INTERVAL_MS) {
    lastUpdate = now;

    ModbusError result = readModbusSensor();
    if (result == ModbusError::SUCCESS) {
      const float density = calculateWaterDensity(sensorData.value2);
      // Corrected level by density ratio (approximation: scale raw by 1000/density)
      levelCorrected = sensorData.value1 * (1000.0f / density);
      sensorData.lastError = ModbusError::SUCCESS;

      updateDisplay(&sensorData);

      // Send BLE notify only when a client is connected and device is in active mode
      if (deviceConnected && !sleepMode) {
        char buffer[64];
        snprintf(buffer, sizeof(buffer), "%.2f,%.2f,%.2f",
                 sensorData.value1, levelCorrected, sensorData.value2);
        pCharacteristic->setValue(buffer);
        pCharacteristic->notify();
      }

      readingCount++;
    } else {
      sensorData.lastError = result;
      updateDisplay(&sensorData);
    }
  }

  // Low-power policy: allow light sleep only when switch requests sleep AND no client is connected
  if (sleepMode && !deviceConnected) {
    esp_sleep_enable_timer_wakeup(static_cast<uint64_t>(DISPLAY_UPDATE_INTERVAL_MS) * 1000ULL);
    esp_light_sleep_start();
  } else {
    delay(100); // breathing time for BLE scheduler / CPU
  }
}

#pragma once

// ESP32-S3 Zero defaults from the project hardware reference.
// Pins remain runtime-configurable through ModelConfig and the CLI.

#define ESPFC_OUTPUT_COUNT 4
#define ESPFC_OUTPUT_0 1
#define ESPFC_OUTPUT_1 2
#define ESPFC_OUTPUT_2 3
#define ESPFC_OUTPUT_3 4

#define ESPFC_SERIAL_0
#define ESPFC_SERIAL_0_DEV Serial0
#define ESPFC_SERIAL_0_DEV_T HardwareSerial
#define ESPFC_SERIAL_0_TX 43
#define ESPFC_SERIAL_0_RX 44
#define ESPFC_SERIAL_0_FN (SERIAL_FUNCTION_RX_SERIAL)
#define ESPFC_SERIAL_0_BAUD (SERIAL_SPEED_115200)
#define ESPFC_SERIAL_0_BBAUD (SERIAL_SPEED_NONE)

#define ESPFC_SERIAL_USB
#define ESPFC_SERIAL_USB_DEV Serial
#define ESPFC_SERIAL_USB_DEV_T HWCDC
#define ESPFC_SERIAL_USB_FN (SERIAL_FUNCTION_MSP)

#define ESPFC_SERIAL_REMAP_PINS
#define ESPFC_SERIAL_DEBUG_PORT SERIAL_USB

#define ESPFC_SPI_0
#define ESPFC_SPI_0_DEV SPI1
#define ESPFC_SPI_0_SCK 5
#define ESPFC_SPI_0_MOSI 6
#define ESPFC_SPI_0_MISO 9
#define ESPFC_SPI_CS_GYRO 8
#define ESPFC_SPI_CS_BARO 7
#define ESPFC_SPI_CS_OSD 12

#define ESPFC_BUTTON_PIN -1
#define ESPFC_BUZZER_PIN -1
#define ESPFC_LED_PIN 10

#define ESPFC_FEATURE_MASK (FEATURE_RX_SERIAL | FEATURE_DYNAMIC_FILTER)
#define ESPFC_GYRO_SPI_RATE_MAX 4000

#define ESPFC_FREE_RTOS
#ifndef CONFIG_FREERTOS_UNICORE
#define ESPFC_MULTI_CORE
#endif
#define ESPFC_ATOMIC_QUEUE
#define ESPFC_DSP

#include "Device/SerialDevice.h"
#include "Target/TargetEsp32Common.h"

namespace Espfc {

template<>
inline int targetSerialInit(HWCDC& dev, const SerialDeviceConfig& conf)
{
  dev.begin(conf.baud);
  return 1;
}

} // namespace Espfc

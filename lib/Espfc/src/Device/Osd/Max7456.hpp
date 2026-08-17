#pragma once

#include "Device/BusSPI.hpp"

#if defined(ESPFC_SPI_0)

namespace Espfc::Device::Osd {

class Max7456
{
public:
  static constexpr uint8_t Columns = 30;
  static constexpr uint8_t RowsNtsc = 13;
  static constexpr uint8_t RowsPal = 16;

  bool begin(BusSPI& bus, uint8_t chipSelect);
  bool isPresent() const;
  uint8_t rows() const;

  bool clear();
  bool writeChar(uint8_t column, uint8_t row, uint8_t character);
  bool writeText(uint8_t column, uint8_t row, const char* text);

private:
  static constexpr uint32_t SpiSpeed = 1000000;
  static constexpr uint8_t SpiMode = SPI_MODE3;

  static constexpr uint8_t RegisterVm0 = 0x00;
  static constexpr uint8_t RegisterDmm = 0x04;
  static constexpr uint8_t RegisterDmah = 0x05;
  static constexpr uint8_t RegisterDmal = 0x06;
  static constexpr uint8_t RegisterDmdi = 0x07;
  static constexpr uint8_t RegisterOsdm = 0x0c;
  static constexpr uint8_t RegisterStat = 0xa0;

  static constexpr uint8_t ExpectedOsdm = 0x1b;
  static constexpr uint8_t Vm0Reset = 0x02;
  static constexpr uint8_t Vm0Enable = 0x08;
  static constexpr uint8_t Vm0Pal = 0x40;
  static constexpr uint8_t DmmClearDisplay = 0x04;
  static constexpr uint8_t StatPal = 0x01;

  bool readRegister(uint8_t reg, uint8_t& value) const;
  bool writeRegister(uint8_t reg, uint8_t value) const;

  BusSPI* _bus = nullptr;
  uint8_t _chipSelect = 0;
  uint8_t _rows = RowsNtsc;
  bool _present = false;
};

} // namespace Espfc::Device::Osd

#endif

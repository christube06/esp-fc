#pragma once

#include "Device/Osd/Max7456.hpp"

#if defined(ESPFC_SPI_0)

namespace Espfc::Device::Osd {

class ScreenBuffer
{
public:
  static constexpr uint16_t CellCount = Max7456::Columns * Max7456::RowsPal;

  bool begin(Max7456& display);
  bool writeChar(uint8_t column, uint8_t row, uint8_t character);
  bool writeText(uint8_t column, uint8_t row, const char* text);
  uint8_t flush(uint8_t maxCells);

private:
  uint16_t cellIndex(uint8_t column, uint8_t row) const;

  Max7456* _display = nullptr;
  uint8_t _cells[CellCount] = {};
  bool _dirty[CellCount] = {};
  uint16_t _cursor = 0;
};

} // namespace Espfc::Device::Osd

#endif

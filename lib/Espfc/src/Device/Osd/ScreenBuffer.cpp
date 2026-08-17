#include "Device/Osd/ScreenBuffer.hpp"

#include <cstring>

#if defined(ESPFC_SPI_0)

namespace Espfc::Device::Osd {

bool ScreenBuffer::begin(Max7456& display)
{
  _display = &display;
  _cursor = 0;
  std::memset(_cells, ' ', sizeof(_cells));
  std::memset(_dirty, 0, sizeof(_dirty));
  return _display->isPresent();
}

bool ScreenBuffer::writeChar(uint8_t column, uint8_t row, uint8_t character)
{
  if (!_display || !_display->isPresent() || column >= Max7456::Columns || row >= _display->rows()) return false;

  const uint16_t index = cellIndex(column, row);
  if (_cells[index] == character) return true;

  _cells[index] = character;
  _dirty[index] = true;
  return true;
}

bool ScreenBuffer::writeText(uint8_t column, uint8_t row, const char* text)
{
  if (!text || !_display || row >= _display->rows() || column >= Max7456::Columns) return false;

  while (*text && column < Max7456::Columns)
  {
    if (!writeChar(column++, row, static_cast<uint8_t>(*text++))) return false;
  }
  return true;
}

uint8_t ScreenBuffer::flush(uint8_t maxCells)
{
  if (!_display || !_display->isPresent() || maxCells == 0) return 0;

  const uint16_t visibleCells = static_cast<uint16_t>(Max7456::Columns) * _display->rows();
  uint8_t written = 0;

  for (uint16_t scanned = 0; scanned < visibleCells && written < maxCells; scanned++)
  {
    const uint16_t index = _cursor++ % visibleCells;
    if (!_dirty[index]) continue;

    const uint8_t column = index % Max7456::Columns;
    const uint8_t row = index / Max7456::Columns;
    if (!_display->writeChar(column, row, _cells[index])) break;

    _dirty[index] = false;
    written++;
  }

  return written;
}

uint16_t ScreenBuffer::cellIndex(uint8_t column, uint8_t row) const
{
  return static_cast<uint16_t>(row) * Max7456::Columns + column;
}

} // namespace Espfc::Device::Osd

#endif

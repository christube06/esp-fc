#include "Device/Osd/Max7456.hpp"

#include "Hal/Gpio.h"
#include <Arduino.h>

#if defined(ESPFC_SPI_0)

namespace Espfc::Device::Osd {

bool Max7456::begin(BusSPI& bus, uint8_t chipSelect)
{
  _bus = &bus;
  _chipSelect = chipSelect;
  _present = false;
  _rows = RowsNtsc;

  Hal::Gpio::digitalWrite(_chipSelect, HIGH);
  Hal::Gpio::pinMode(_chipSelect, OUTPUT);

  uint8_t osdm = 0;
  if (!readRegister(RegisterOsdm, osdm) || osdm != ExpectedOsdm) return false;

  if (!writeRegister(RegisterVm0, Vm0Reset)) return false;
  delay(50);

  uint8_t status = 0;
  if (!readRegister(RegisterStat, status)) return false;
  _rows = (status & StatPal) ? RowsPal : RowsNtsc;

  if (!writeRegister(RegisterVm0, static_cast<uint8_t>(Vm0Enable | (_rows == RowsPal ? Vm0Pal : 0)))) return false;
  _present = true;
  if (!clear())
  {
    _present = false;
    return false;
  }
  return true;
}

bool Max7456::isPresent() const
{
  return _present;
}

uint8_t Max7456::rows() const
{
  return _rows;
}

bool Max7456::clear()
{
  return _present && writeRegister(RegisterDmm, DmmClearDisplay);
}

bool Max7456::writeChar(uint8_t column, uint8_t row, uint8_t character)
{
  if (!_present || column >= Columns || row >= _rows) return false;

  const uint16_t address = static_cast<uint16_t>(row) * Columns + column;
  return writeRegister(RegisterDmah, address >> 8) && writeRegister(RegisterDmal, address & 0xff) &&
         writeRegister(RegisterDmdi, character);
}

bool Max7456::writeText(uint8_t column, uint8_t row, const char* text)
{
  if (!_present || !text || row >= _rows || column >= Columns) return false;

  while (*text && column < Columns)
  {
    if (!writeChar(column++, row, static_cast<uint8_t>(*text++))) return false;
  }
  return true;
}

bool Max7456::readRegister(uint8_t reg, uint8_t& value) const
{
  return _bus && _bus->read(_chipSelect, reg, 1, &value, SpiSpeed, SpiMode) == 1;
}

bool Max7456::writeRegister(uint8_t reg, uint8_t value) const
{
  return _bus && _bus->write(_chipSelect, reg, 1, &value, SpiSpeed, SpiMode);
}

} // namespace Espfc::Device::Osd

#endif

#pragma once
#if defined(ARDUINO) && defined(ARDUINO_ARCH_ESP32)

#include "../peripherals/gpio.hpp"
#include "incremental_encoder.hpp"
#include <driver/pulse_cnt.h>

namespace Akagane {

class PCNTEncoder : public IIncrementalEncoder {
public:
  PCNTEncoder() = default;

  void init(pin_number_t a_pin, pin_number_t b_pin, bool inverted = false);
  int16_t read() override;
  void clear() override;

private:
  pcnt_unit_handle_t pcnt_unit = nullptr;
};

} // namespace Akagane

#endif

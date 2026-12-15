#if defined(ARDUINO) && defined(ARDUINO_ARCH_ESP32)

#include "../peripherals/gpio.hpp"
#include "../utils/macro.hpp"
#include <driver/pulse_cnt.h>

namespace Akagane {

interface IIncrementalEncoder {
  virtual int16_t read();
  virtual void clear();
};

class PCNTEncoder : public IIncrementalEncoder {
public:
  PCNTEncoder() = default;

  void init(const Pin& a, const Pin& b, bool inverted = false);
  int16_t read() override;
  void clear() override;

private:
  pcnt_unit_handle_t pcnt_unit = nullptr;
};

} // namespace Akagane

#endif

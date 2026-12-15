#include "../utils/macro.hpp"
#include <cstdint>

namespace Akagane {

interface IIncrementalEncoder {
  virtual int16_t read();
  virtual void clear();
};

} // namespace Akagane

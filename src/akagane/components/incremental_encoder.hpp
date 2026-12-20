#pragma once

#include "../utils/macro.hpp"
#include <cstdint>

namespace Akagane {

interface IIncrementalEncoder {
  virtual int16_t read() = 0;
  virtual void clear() = 0;
};

} // namespace Akagane

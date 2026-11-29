#pragma once
#include <cstdint>

namespace nasti {
  enum class Opcode: std::uint8_t {
    #define X(o) o,
    #include "opcode.def"
    #undef X
  };
  struct Instruction {
    Opcode opcode;
    std::uint32_t value;
  };
}
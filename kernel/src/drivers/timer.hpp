#pragma once

#include <cstdint>

namespace kernel::drivers::timer {

void init();
std::uint64_t ticks();
std::uint64_t frequency_hz();

}  // namespace kernel::drivers::timer

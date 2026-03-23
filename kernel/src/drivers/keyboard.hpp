#pragma once

#include <cstdint>

namespace kernel::drivers::keyboard {

void init();
void push_key(std::uint16_t keycode);
bool pop_key(std::uint16_t& keycode);

}  // namespace kernel::drivers::keyboard

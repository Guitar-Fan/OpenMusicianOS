#pragma once

#include <cstdint>

namespace kernel::drivers::mouse {

struct State {
  std::int32_t x;
  std::int32_t y;
  bool left;
  bool right;
};

void init(std::int32_t start_x, std::int32_t start_y);
void update_relative(std::int32_t dx, std::int32_t dy, bool left, bool right);
State state();

}  // namespace kernel::drivers::mouse

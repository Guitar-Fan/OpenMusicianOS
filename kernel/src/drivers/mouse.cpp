#include "drivers/mouse.hpp"

namespace kernel::drivers::mouse {
namespace {

State g_state{0, 0, false, false};

}  // namespace

void init(std::int32_t start_x, std::int32_t start_y) {
  g_state.x = start_x;
  g_state.y = start_y;
  g_state.left = false;
  g_state.right = false;
}

void update_relative(std::int32_t dx, std::int32_t dy, bool left, bool right) {
  g_state.x += dx;
  g_state.y += dy;
  g_state.left = left;
  g_state.right = right;
}

State state() {
  return g_state;
}

}  // namespace kernel::drivers::mouse

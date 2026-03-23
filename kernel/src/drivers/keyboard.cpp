#include "drivers/keyboard.hpp"

#include <cstddef>

namespace kernel::drivers::keyboard {
namespace {

constexpr std::size_t kBufferSize = 64;
std::uint16_t g_buffer[kBufferSize] = {};
std::size_t g_head = 0;
std::size_t g_tail = 0;

std::size_t next_index(std::size_t i) {
  return (i + 1u) % kBufferSize;
}

}  // namespace

void init() {
  g_head = 0;
  g_tail = 0;
}

void push_key(std::uint16_t keycode) {
  const auto next = next_index(g_head);
  if (next == g_tail) {
    return;
  }
  g_buffer[g_head] = keycode;
  g_head = next;
}

bool pop_key(std::uint16_t& keycode) {
  if (g_tail == g_head) {
    return false;
  }
  keycode = g_buffer[g_tail];
  g_tail = next_index(g_tail);
  return true;
}

}  // namespace kernel::drivers::keyboard

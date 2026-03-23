#include "drivers/timer.hpp"

namespace kernel::drivers::timer {
namespace {

std::uint64_t g_freq = 0;

}  // namespace

void init() {
  std::uint64_t freq = 0;
  asm volatile("mrs %0, cntfrq_el0" : "=r"(freq));
  g_freq = freq;
}

std::uint64_t ticks() {
  std::uint64_t value = 0;
  asm volatile("mrs %0, cntpct_el0" : "=r"(value));
  return value;
}

std::uint64_t frequency_hz() {
  return g_freq;
}

}  // namespace kernel::drivers::timer

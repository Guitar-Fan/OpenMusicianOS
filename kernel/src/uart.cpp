#include "uart.hpp"

#include <cstdint>

namespace kernel {
namespace {

constexpr std::uintptr_t kUartBase = 0x09000000;
constexpr std::uintptr_t kUartFr = kUartBase + 0x18;
constexpr std::uintptr_t kUartDr = kUartBase + 0x00;
constexpr std::uint32_t kTxFifoFull = 1u << 5;

volatile std::uint32_t* reg(std::uintptr_t addr) {
  return reinterpret_cast<volatile std::uint32_t*>(addr);
}

}  // namespace

void uart_putc(char c) {
  while ((*reg(kUartFr) & kTxFifoFull) != 0u) {
  }
  *reg(kUartDr) = static_cast<std::uint32_t>(c);
}

void uart_puts(const char* s) {
  for (const char* p = s; *p != '\0'; ++p) {
    if (*p == '\n') {
      uart_putc('\r');
    }
    uart_putc(*p);
  }
}

void uart_put_u64(std::uint64_t value) {
  char buf[32] = {};
  int idx = 0;

  if (value == 0) {
    uart_putc('0');
    return;
  }

  while (value > 0 && idx < 31) {
    const auto digit = static_cast<char>('0' + (value % 10));
    buf[idx++] = digit;
    value /= 10;
  }

  while (idx > 0) {
    uart_putc(buf[--idx]);
  }
}

}  // namespace kernel

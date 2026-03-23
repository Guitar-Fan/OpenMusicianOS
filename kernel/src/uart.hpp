#pragma once

#include <cstdint>

namespace kernel {

void uart_putc(char c);
void uart_puts(const char* s);
void uart_put_u64(std::uint64_t value);

}  // namespace kernel

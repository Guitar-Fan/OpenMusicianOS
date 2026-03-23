#pragma once

#include <cstddef>
#include <cstdint>

namespace kernel::music {

void init(std::uint32_t sample_rate);
void render_block(std::int16_t* out, std::size_t frames);
std::uint32_t current_step();

}  // namespace kernel::music

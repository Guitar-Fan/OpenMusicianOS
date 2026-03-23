#pragma once

#include <cstddef>
#include <cstdint>

namespace kernel::drivers::audio {

void init(std::uint32_t sample_rate);
void set_master_gain_q15(std::uint16_t gain_q15);
void set_cycle_budget(std::uint64_t cycles_per_block);

void note_on(std::uint8_t midi_note, std::uint8_t velocity);
void note_off(std::uint8_t midi_note);

void mix_block(std::int16_t* out, std::size_t frames);

std::uint32_t active_voices();
std::uint32_t dynamic_voice_limit();
std::uint64_t cpu_cycles_last_block();

}  // namespace kernel::drivers::audio

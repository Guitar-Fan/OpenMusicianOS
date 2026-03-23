#include "drivers/audio.hpp"

#include <cstddef>
#include <cstdint>

namespace kernel::drivers::audio {
namespace {

struct Voice {
  bool active;
  bool releasing;
  std::uint8_t note;
  std::uint32_t phase;
  std::uint32_t increment;
  std::uint16_t env;
  std::uint16_t target_env;
  std::uint16_t attack_step;
  std::uint16_t release_step;
};

constexpr std::size_t kMaxVoices = 8;
Voice g_voices[kMaxVoices] = {};

std::uint32_t g_sample_rate = 48000;
std::uint16_t g_master_gain_q15 = 24000;
std::uint64_t g_cycle_budget = 160000;
std::uint64_t g_cycles_last = 0;
std::uint32_t g_dynamic_voice_limit = static_cast<std::uint32_t>(kMaxVoices);

constexpr std::uint32_t kSemitoneHzX100[12] = {
    26163, 27718, 29366, 31113, 32963, 34923, 36999, 39200, 41530, 44000, 46616, 49388};

std::uint64_t read_cycles() {
  std::uint64_t value = 0;
  asm volatile("mrs %0, cntpct_el0" : "=r"(value));
  return value;
}

std::uint32_t note_to_increment(std::uint8_t midi_note) {
  const int rel = static_cast<int>(midi_note) - 60;
  int octave = rel / 12;
  int semitone = rel % 12;
  if (semitone < 0) {
    semitone += 12;
    --octave;
  }

  std::uint64_t hz_x100 = kSemitoneHzX100[static_cast<std::size_t>(semitone)];
  if (octave > 0) {
    hz_x100 <<= static_cast<unsigned>(octave);
  } else if (octave < 0) {
    hz_x100 >>= static_cast<unsigned>(-octave);
  }

  return static_cast<std::uint32_t>((hz_x100 << 32) / (static_cast<std::uint64_t>(g_sample_rate) * 100ull));
}

Voice* find_voice_for_note(std::uint8_t midi_note) {
  for (auto& v : g_voices) {
    if (v.active && v.note == midi_note) {
      return &v;
    }
  }
  return nullptr;
}

Voice* find_free_or_quietest_voice() {
  Voice* quietest = &g_voices[0];
  for (auto& v : g_voices) {
    if (!v.active) {
      return &v;
    }
    if (v.env < quietest->env) {
      quietest = &v;
    }
  }
  return quietest;
}

std::int16_t synth_voice_sample(Voice& v) {
  v.phase += v.increment;
  const std::int16_t square = ((v.phase & 0x80000000u) != 0u) ? 14000 : -14000;
  const std::int16_t sub = ((v.phase & 0x40000000u) != 0u) ? 5000 : -5000;
  const std::int32_t raw = static_cast<std::int32_t>(square) + static_cast<std::int32_t>(sub);
  return static_cast<std::int16_t>((raw * static_cast<std::int32_t>(v.env)) >> 15);
}

void advance_envelope(Voice& v) {
  if (!v.releasing) {
    if (v.env < v.target_env) {
      const std::uint32_t next = static_cast<std::uint32_t>(v.env) + v.attack_step;
      v.env = static_cast<std::uint16_t>(next > v.target_env ? v.target_env : next);
    }
    return;
  }

  if (v.env > v.release_step) {
    v.env = static_cast<std::uint16_t>(v.env - v.release_step);
  } else {
    v.env = 0;
    v.active = false;
  }
}

void adapt_voice_limit(std::uint64_t cycles_used) {
  if (cycles_used > g_cycle_budget && g_dynamic_voice_limit > 2) {
    --g_dynamic_voice_limit;
  } else if (cycles_used < (g_cycle_budget / 2u) && g_dynamic_voice_limit < kMaxVoices) {
    ++g_dynamic_voice_limit;
  }
}

}  // namespace

void init(std::uint32_t sample_rate) {
  g_sample_rate = sample_rate ? sample_rate : 48000;
  g_master_gain_q15 = 24000;
  g_dynamic_voice_limit = static_cast<std::uint32_t>(kMaxVoices);

  for (auto& v : g_voices) {
    v = Voice{};
  }
}

void set_master_gain_q15(std::uint16_t gain_q15) {
  g_master_gain_q15 = gain_q15;
}

void set_cycle_budget(std::uint64_t cycles_per_block) {
  if (cycles_per_block > 0) {
    g_cycle_budget = cycles_per_block;
  }
}

void note_on(std::uint8_t midi_note, std::uint8_t velocity) {
  Voice* v = find_voice_for_note(midi_note);
  if (v == nullptr) {
    v = find_free_or_quietest_voice();
  }

  const std::uint16_t target = static_cast<std::uint16_t>(4000u + (static_cast<std::uint32_t>(velocity) * 96u));
  v->active = true;
  v->releasing = false;
  v->note = midi_note;
  v->increment = note_to_increment(midi_note);
  v->target_env = target;
  v->attack_step = 800;
  v->release_step = 180;
  if (v->env > target) {
    v->env = target;
  }
}

void note_off(std::uint8_t midi_note) {
  Voice* v = find_voice_for_note(midi_note);
  if (v != nullptr) {
    v->releasing = true;
  }
}

void mix_block(std::int16_t* out, std::size_t frames) {
  const auto start_cycles = read_cycles();

  for (std::size_t i = 0; i < frames; ++i) {
    std::int32_t mix = 0;
    std::uint32_t used_voices = 0;

    for (auto& v : g_voices) {
      if (!v.active) {
        continue;
      }
      if (used_voices >= g_dynamic_voice_limit) {
        break;
      }

      mix += synth_voice_sample(v);
      advance_envelope(v);
      ++used_voices;
    }

    mix = (mix * static_cast<std::int32_t>(g_master_gain_q15)) >> 15;
    if (mix > 32767) {
      mix = 32767;
    } else if (mix < -32768) {
      mix = -32768;
    }
    out[i] = static_cast<std::int16_t>(mix);
  }

  g_cycles_last = read_cycles() - start_cycles;
  adapt_voice_limit(g_cycles_last);
}

std::uint32_t active_voices() {
  std::uint32_t count = 0;
  for (const auto& v : g_voices) {
    if (v.active) {
      ++count;
    }
  }
  return count;
}

std::uint32_t dynamic_voice_limit() {
  return g_dynamic_voice_limit;
}

std::uint64_t cpu_cycles_last_block() {
  return g_cycles_last;
}

}  // namespace kernel::drivers::audio

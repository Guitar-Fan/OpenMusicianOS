#include "music/sequencer.hpp"

#include "drivers/audio.hpp"

namespace kernel::music {
namespace {

struct Step {
  std::uint8_t note;
  std::uint8_t velocity;
  std::uint16_t on_ms;
  std::uint16_t off_ms;
};

constexpr Step kPattern[] = {
    {48, 88, 140, 20}, {55, 92, 140, 20}, {60, 108, 180, 20}, {67, 112, 140, 40},
    {55, 94, 140, 20}, {62, 108, 140, 20}, {67, 116, 200, 20}, {72, 120, 180, 60}};
constexpr std::size_t kPatternLen = sizeof(kPattern) / sizeof(kPattern[0]);

std::uint32_t g_sample_rate = 48000;
std::size_t g_index = 0;
bool g_gate_on = false;
std::uint32_t g_samples_until_event = 0;

std::uint32_t ms_to_samples(std::uint16_t ms) {
  return (static_cast<std::uint32_t>(ms) * g_sample_rate) / 1000u;
}

void advance_state() {
  const Step& s = kPattern[g_index];
  if (!g_gate_on) {
    kernel::drivers::audio::note_on(s.note, s.velocity);
    g_samples_until_event = ms_to_samples(s.on_ms);
    g_gate_on = true;
    return;
  }

  kernel::drivers::audio::note_off(s.note);
  g_samples_until_event = ms_to_samples(s.off_ms);
  g_gate_on = false;
  g_index = (g_index + 1u) % kPatternLen;
}

}  // namespace

void init(std::uint32_t sample_rate) {
  g_sample_rate = sample_rate ? sample_rate : 48000;
  g_index = 0;
  g_gate_on = false;
  g_samples_until_event = 1;
}

void render_block(std::int16_t* out, std::size_t frames) {
  std::size_t remaining = frames;
  std::int16_t* ptr = out;

  while (remaining > 0) {
    if (g_samples_until_event == 0) {
      advance_state();
    }

    const std::size_t chunk = (g_samples_until_event < remaining) ? g_samples_until_event : remaining;
    // Generate chunk in one pass to keep overhead small.
    kernel::drivers::audio::mix_block(ptr, chunk);

    ptr += chunk;
    remaining -= chunk;
    g_samples_until_event -= static_cast<std::uint32_t>(chunk);
  }
}

std::uint32_t current_step() {
  return static_cast<std::uint32_t>(g_index);
}

}  // namespace kernel::music

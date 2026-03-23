#include "openmusician/synth.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <unordered_map>

namespace openmusician {
namespace {

constexpr float kPi = 3.14159265358979323846f;

float pitch_to_hz(const std::string& pitch) {
  if (pitch == "REST") {
    return 0.0f;
  }

  static const std::unordered_map<std::string, int> note_semitones{
      {"C", 0},  {"C#", 1}, {"D", 2},  {"D#", 3}, {"E", 4},  {"F", 5},
      {"F#", 6}, {"G", 7},  {"G#", 8}, {"A", 9},  {"A#", 10}, {"B", 11}};

  if (pitch.size() < 2) {
    return 0.0f;
  }

  std::string note = pitch.substr(0, 1);
  std::size_t idx = 1;
  if (idx < pitch.size() && pitch[idx] == '#') {
    note.push_back('#');
    ++idx;
  }

  if (idx >= pitch.size()) {
    return 0.0f;
  }

  const int octave = pitch[idx] - '0';
  const auto it = note_semitones.find(note);
  if (it == note_semitones.end()) {
    return 0.0f;
  }

  const int midi = (octave + 1) * 12 + it->second;
  return 440.0f * std::pow(2.0f, (static_cast<float>(midi) - 69.0f) / 12.0f);
}

void write_u16(std::ofstream& out, std::uint16_t v) {
  out.put(static_cast<char>(v & 0xFF));
  out.put(static_cast<char>((v >> 8) & 0xFF));
}

void write_u32(std::ofstream& out, std::uint32_t v) {
  out.put(static_cast<char>(v & 0xFF));
  out.put(static_cast<char>((v >> 8) & 0xFF));
  out.put(static_cast<char>((v >> 16) & 0xFF));
  out.put(static_cast<char>((v >> 24) & 0xFF));
}

}  // namespace

std::vector<float> synthesize_song(const Song& song, int sample_rate) {
  const float seconds_per_beat = 60.0f / static_cast<float>(song.tempo_bpm);

  std::size_t max_length = 0;
  std::vector<std::vector<float>> track_buffers;

  for (const auto& track : song.tracks) {
    std::vector<float> track_pcm;

    for (const auto& event : track.events) {
      const std::size_t sample_count =
          static_cast<std::size_t>(event.beats * seconds_per_beat * static_cast<float>(sample_rate));
      const float hz = pitch_to_hz(event.pitch);

      for (std::size_t i = 0; i < sample_count; ++i) {
        if (hz == 0.0f) {
          track_pcm.push_back(0.0f);
          continue;
        }
        const float t = static_cast<float>(i) / static_cast<float>(sample_rate);
        const float env = std::exp(-3.5f * (static_cast<float>(i) / static_cast<float>(sample_count + 1)));
        track_pcm.push_back(0.2f * env * std::sin(2.0f * kPi * hz * t));
      }
    }

    max_length = std::max(max_length, track_pcm.size());
    track_buffers.push_back(std::move(track_pcm));
  }

  std::vector<float> mixed(max_length, 0.0f);
  for (const auto& track_pcm : track_buffers) {
    for (std::size_t i = 0; i < track_pcm.size(); ++i) {
      mixed[i] += track_pcm[i];
    }
  }

  const float norm = song.tracks.empty() ? 1.0f : 1.0f / static_cast<float>(song.tracks.size());
  for (auto& s : mixed) {
    s = std::clamp(s * norm, -1.0f, 1.0f);
  }

  return mixed;
}

bool write_wav(const std::string& output_path, const std::vector<float>& samples, int sample_rate) {
  std::ofstream out(output_path, std::ios::binary);
  if (!out) {
    return false;
  }

  const std::uint16_t channels = 1;
  const std::uint16_t bits_per_sample = 16;
  const std::uint32_t byte_rate = sample_rate * channels * (bits_per_sample / 8);
  const std::uint16_t block_align = channels * (bits_per_sample / 8);
  const std::uint32_t data_size = static_cast<std::uint32_t>(samples.size() * sizeof(std::int16_t));

  out.write("RIFF", 4);
  write_u32(out, 36 + data_size);
  out.write("WAVE", 4);

  out.write("fmt ", 4);
  write_u32(out, 16);
  write_u16(out, 1);
  write_u16(out, channels);
  write_u32(out, static_cast<std::uint32_t>(sample_rate));
  write_u32(out, byte_rate);
  write_u16(out, block_align);
  write_u16(out, bits_per_sample);

  out.write("data", 4);
  write_u32(out, data_size);

  for (float s : samples) {
    const auto pcm = static_cast<std::int16_t>(std::clamp(s, -1.0f, 1.0f) * 32767.0f);
    write_u16(out, static_cast<std::uint16_t>(pcm));
  }

  return true;
}

}  // namespace openmusician

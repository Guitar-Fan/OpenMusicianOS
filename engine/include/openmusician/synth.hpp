#pragma once

#include <string>
#include <vector>

#include "openmusician/notation.hpp"

namespace openmusician {

// Converts a parsed song into mono PCM samples in range [-1.0, 1.0].
std::vector<float> synthesize_song(const Song& song, int sample_rate = 44100);

// Writes 16-bit PCM WAV.
bool write_wav(const std::string& output_path, const std::vector<float>& samples, int sample_rate = 44100);

}  // namespace openmusician

#include "openmusician/notation.hpp"

#include <sstream>
#include <stdexcept>

namespace openmusician {
namespace {

std::string trim(const std::string& s) {
  const auto first = s.find_first_not_of(" \t\r\n");
  if (first == std::string::npos) {
    return "";
  }
  const auto last = s.find_last_not_of(" \t\r\n");
  return s.substr(first, last - first + 1);
}

}  // namespace

Song parse_song_text(const std::string& input) {
  Song song;
  std::istringstream stream(input);
  std::string line;
  Track* current = nullptr;

  while (std::getline(stream, line)) {
    const auto cleaned = trim(line);
    if (cleaned.empty() || cleaned.rfind("#", 0) == 0) {
      continue;
    }

    std::istringstream line_stream(cleaned);
    std::string token;
    line_stream >> token;

    if (token == "TEMPO") {
      int bpm = 0;
      line_stream >> bpm;
      if (bpm <= 0) {
        throw std::runtime_error("Invalid TEMPO value");
      }
      song.tempo_bpm = bpm;
      continue;
    }

    if (token == "TRACK") {
      std::string track_name;
      line_stream >> track_name;
      if (track_name.empty()) {
        throw std::runtime_error("TRACK requires a name");
      }
      song.tracks.push_back(Track{track_name, {}});
      current = &song.tracks.back();
      continue;
    }

    if (token == "ENDTRACK") {
      current = nullptr;
      continue;
    }

    if (!current) {
      throw std::runtime_error("Note found outside TRACK block");
    }

    float beats = 0.0f;
    line_stream >> beats;
    if (beats <= 0.0f) {
      throw std::runtime_error("Note duration must be > 0");
    }

    current->events.push_back(NoteEvent{token, beats});
  }

  if (song.tracks.empty()) {
    throw std::runtime_error("Song must contain at least one TRACK");
  }

  return song;
}

}  // namespace openmusician

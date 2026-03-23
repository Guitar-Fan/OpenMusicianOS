#pragma once

#include <string>
#include <vector>

namespace openmusician {

struct NoteEvent {
  std::string pitch;
  float beats;
};

struct Track {
  std::string name;
  std::vector<NoteEvent> events;
};

struct Song {
  int tempo_bpm = 120;
  std::vector<Track> tracks;
};

// Custom text format parser for simple beginner-friendly notation.
Song parse_song_text(const std::string& input);

}  // namespace openmusician

#include <string>

#include "openmusician/notation.hpp"

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

namespace {
std::string g_status = "OpenMusicianOS Web engine loaded.";
}

extern "C" {
#ifdef __EMSCRIPTEN__
EMSCRIPTEN_KEEPALIVE
#endif
const char* parse_notation_status(const char* input) {
  try {
    const auto song = openmusician::parse_song_text(input ? std::string(input) : std::string());
    g_status = "OK tempo=" + std::to_string(song.tempo_bpm) + " tracks=" + std::to_string(song.tracks.size());
  } catch (const std::exception& ex) {
    g_status = std::string("Parse error: ") + ex.what();
  }
  return g_status.c_str();
}
}

int main() {
  return 0;
}

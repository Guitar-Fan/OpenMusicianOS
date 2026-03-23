#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>

#include "openmusician/notation.hpp"
#include "openmusician/synth.hpp"

int main(int argc, char** argv) {
  try {
    if (argc < 3) {
      std::cerr << "Usage: openmusician_cli <notation.txt> <output.wav>\n";
      return 1;
    }

    std::ifstream in(argv[1]);
    if (!in) {
      std::cerr << "Failed to open notation file: " << argv[1] << "\n";
      return 1;
    }

    const std::string notation((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

    const auto song = openmusician::parse_song_text(notation);
    const auto samples = openmusician::synthesize_song(song);

    if (!openmusician::write_wav(argv[2], samples)) {
      std::cerr << "Failed to write wav file: " << argv[2] << "\n";
      return 1;
    }

    std::cout << "Rendered " << samples.size() << " samples to " << argv[2] << "\n";
    return 0;
  } catch (const std::runtime_error& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
}

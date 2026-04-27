#include <cwctype>
#include <filesystem>
#include <iostream>
#include <ostream>

#include "../lib/AudioMixer/AudioMixer.h"

namespace fs = std::filesystem;

int main(int argc, char** argv) {
  if (argc < 3) {
    std::cout << "Too few arguments" << std::endl;
    return 1;
  }

  char* txt_file = argv[1];
  char* wav_file = argv[2];

  if (!fs::exists(txt_file)) {
    std::cout << "File " << txt_file << " not found." << std::endl;
    return 1;
  }

  if (fs::path(txt_file).extension() != ".txt") {
    std::cout << "Input file should be .txt but yours is " << wav_file
              << std::endl;
    return 1;
  }

  if (fs::path(wav_file).extension() != ".wav") {
    std::cout << "Output file should be .wav but yours is " << wav_file
              << std::endl;
    return 1;
  }

  if (!audio_mixer::CreateWav(txt_file, wav_file)) {
    return 1;
  }

  std::cout << wav_file << " created successfully!" << std::endl;

  return 0;
}

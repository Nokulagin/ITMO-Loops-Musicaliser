#pragma once

#include <string>

#include "../dsl/DSLParsers.h"
#include "../instruments/Instruments.h"
namespace audio_mixer {

void SortNotes(std::vector<instr::Note*>& notes);
uint64_t FindLastSample(dsl::GeneralParser& parser);
bool CreateWav(std::string input_name, std::string output_name);

}  // namespace audio_mixer

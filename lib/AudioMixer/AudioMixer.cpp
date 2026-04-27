#include <cstdint>
#include <fstream>
#include <ios>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "../dsl/DSLParsers.h"
#include "../instruments/Instruments.h"
#include "../instruments/Notes.h"
#include "../wav/WavEditor.h"
#include "AudioMixer.h"

const int kFrameSize = kGeneralFrequency;

namespace audio_mixer {

void SortNotes(std::vector<instr::Note*>& notes) {
  for (int i = 0; i < notes.size(); i++) {
    for (int j = i; j < notes.size(); j++) {
      if (notes[i]->start() > notes[j]->start()) {
        std::swap(notes[i], notes[j]);
      }
    }
  }
}

uint64_t FindLastSample(dsl::GeneralParser& parser) {
  uint64_t last_sample = 0;
  for (auto name : parser.instruments_names_) {
    for (auto note : parser.notes_[name]) {
      uint64_t note_end = note->start() + note->duration() +
                          parser.instruments_[name]->release();
      if (note_end > last_sample) {
        last_sample = note_end;
      }
    }
  }

  return last_sample;
}

uint64_t FindLastEchoTailSample(dsl::GeneralParser& parser) {
  uint64_t max_echo_tail = 0;
  for (auto name : parser.instruments_names_) {
    instr::Instrument* instr = parser.instruments_[name];
    for (auto effect : instr->effects()) {
      uint64_t tail = effect->TailSize();
      if (tail > max_echo_tail) {
        max_echo_tail = tail;
      }
    }
  }

  return max_echo_tail;
}

bool CreateWav(std::string input_name, std::string output_name) {
  std::ifstream in(input_name);
  if (!in.is_open()) {
    std::cerr << "Couldn't open file " << input_name << std::endl;
    return false;
  }

  dsl::GeneralParser parser(in);
  if (!parser.Parse()) {
    return false;
  }

  std::ofstream out(output_name, std::ios::binary);
  if (!out.is_open()) {
    std::cerr << "Couldn't open file " << output_name << std::endl;
  }

  for (auto name : parser.instruments_names_) {
    SortNotes(parser.notes_[name]);
  }

  wav::WriteWavHeader(out);

  uint64_t frame_start = 0;
  uint64_t last_sample = FindLastSample(parser);
  uint64_t max_echo_tail = FindLastEchoTailSample(parser);
  last_sample += max_echo_tail;

  while (frame_start < last_sample) {
    std::vector<float> signals_to_write(kFrameSize, 0);

    for (auto name : parser.instruments_names_) {
      std::vector<float> temp_instr_signals(kFrameSize, 0);

      for (auto note : parser.notes_[name]) {
        if (note->start() + note->duration() +
                parser.instruments_[name]->release() <=
            frame_start) {
          continue;
        }

        if (note->start() >= frame_start + kFrameSize) {
          break;
        }

        parser.instruments_[name]->Play(temp_instr_signals, *note, frame_start);
      }

      for (int i = 0; i < parser.instruments_[name]->effects().size(); i++) {
        parser.instruments_[name]->effects()[i]->Apply(temp_instr_signals);
      }

      for (int i = 0; i < kFrameSize; i++) {
        signals_to_write[i] += temp_instr_signals[i];
      }
    }

    wav::WriteWavData(out, signals_to_write);
    frame_start += kFrameSize;

    if (frame_start >= last_sample) {
      for (auto name : parser.instruments_names_) {
      }
    }
  }

  uint32_t data_size = frame_start * 2;
  uint32_t file_size = data_size + 36;
  wav::WriteWavSizes(out, file_size, data_size);

  return true;
}
}  // namespace audio_mixer

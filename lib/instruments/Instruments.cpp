#include <cmath>
#include <cstdint>
#include <vector>

#include "Instruments.h"
#include "Notes.h"

namespace instr {

float Instrument::FindMult(uint64_t t, Note& note, float& last_attack_mult) {
  float mult = 1;

  if (t <= attack_ && note.duration() >= t && attack_ > 0) {
    mult = (static_cast<float>(t) / attack_);
  }

  if (note.duration() == t) {
    last_attack_mult = mult;
  }

  if (note.duration() < t && t <= note.duration() + release_ && release_ > 0) {
    mult = last_attack_mult *
           (1 - (static_cast<float>(t - note.duration()) / release_));
  }

  return mult;
}

void Sampler::Play(std::vector<float>& data, Note& note, uint64_t frame_start) {
  uint64_t loop_length = loop_end_ - loop_start_ + 1;
  double step = note.pitch() / root_;
  float last_attack_mult = 1;
  float velocity = static_cast<float>(note.velocity()) / 100;

  for (int i = 0; i < data.size(); i++) {
    uint64_t global = frame_start + i;
    if (global < note.start()) {
      continue;
    }
    uint64_t t = global - note.start();

    if (t > note.duration() + release_) {
      break;
    }

    float mult = FindMult(t, note, last_attack_mult);

    uint64_t sample_t = std::floor(step * t);
    if (sample_t >= loop_start_ && loop_end_ != 0) {
      data[i] +=
          velocity * mult *
          samples_[loop_start_ + ((sample_t - loop_start_) % loop_length)];
      continue;
    }
    if (sample_t >= (samples_.size())) {
      break;
    }
    data[i] += velocity * mult * samples_[sample_t];
  }
}

void Square::Play(std::vector<float>& data, Note& note, uint64_t frame_start) {
  float last_attack_mult = 1;
  float velocity = static_cast<float>(note.velocity()) / 100;

  for (int i = 0; i < data.size(); i++) {
    uint64_t global = frame_start + i;
    if (global < note.start()) {
      continue;
    }
    uint64_t t = global - note.start();

    if (t > note.duration() + release_) {
      break;
    }

    float mult = FindMult(t, note, last_attack_mult);

    if (note.phase() < (static_cast<double>(duty_) / 100 * 2 * M_PI)) {
      data[i] += velocity * mult;
    } else {
      data[i] -= velocity * mult;
    }
    note.SetPhase(note.phase() +
                  ((2 * M_PI * note.pitch()) / kGeneralFrequency));
    if (note.phase() > 2 * M_PI) {
      note.SetPhase(note.phase() - 2 * M_PI);
    }
  }
}

void Sine::Play(std::vector<float>& data, Note& note, uint64_t frame_start) {
  float last_attack_mult = 1;
  float velocity = static_cast<float>(note.velocity()) / 100;

  for (int i = 0; i < data.size(); i++) {
    uint64_t global = frame_start + i;
    if (global < note.start()) {
      continue;
    }
    uint64_t t = global - note.start();

    if (t > note.duration() + release_) {
      break;
    }

    float mult = FindMult(t, note, last_attack_mult);

    data[i] += velocity * mult * std::sin(note.phase());

    note.SetPhase(note.phase() +
                  ((2 * M_PI * note.pitch()) / kGeneralFrequency));
    if (note.phase() > 2 * M_PI) {
      note.SetPhase(note.phase() - 2 * M_PI);
    }
  }
}

void Triangle::Play(std::vector<float>& data, Note& note,
                    uint64_t frame_start) {
  float last_attack_mult = 1;
  float velocity = static_cast<float>(note.velocity()) / 100;

  for (int i = 0; i < data.size(); i++) {
    uint64_t global = frame_start + i;
    if (global < note.start()) {
      continue;
    }
    uint64_t t = global - note.start();

    if (t > note.duration() + release_) {
      break;
    }

    float mult = FindMult(t, note, last_attack_mult);

    if (note.phase() < M_PI) {
      data[i] += (-1) * velocity * mult +
                 ((2 * velocity * mult) / M_PI) * note.phase();
    } else {
      data[i] +=
          (3) * velocity * mult - ((2 * velocity * mult) / M_PI) * note.phase();
    }

    note.SetPhase(note.phase() +
                  ((2 * M_PI * note.pitch()) / kGeneralFrequency));
    if (note.phase() > 2 * M_PI) {
      note.SetPhase(note.phase() - 2 * M_PI);
    }
  }
}

}  // namespace instr

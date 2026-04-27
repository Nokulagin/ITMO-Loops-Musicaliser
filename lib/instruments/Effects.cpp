#include <cmath>
#include <vector>

#include "Effects.h"
#include "Notes.h"

namespace instr {

void Gain::Apply(std::vector<float>& data) {
  for (int i = 0; i < data.size(); i++) {
    data[i] *= gain_;
  }
}

void Echo::Apply(std::vector<float>& data) {
  std::vector<float> next_tail(tail_.size(), 0);
  for (int i = 0; i < data.size(); i++) {
    if (i < tail_.size()) {
      data[i] += tail_[i];
      tail_[i] = 0;
    }
    float echo = data[i] * decay_;

    if (i + delay_ >= data.size()) {
      next_tail[i + delay_ - data.size()] = echo;
    } else {
      data[i + delay_] += echo;
    }
  }

  for (int i = data.size(); i < tail_.size(); i++) {
    next_tail[i - data.size()] += tail_[i];
  }

  tail_ = next_tail;
}

void Tremolo::Apply(std::vector<float>& data) {
  for (int i = 0; i < data.size(); i++) {
    data[i] *= (1 - depth_ + depth_ * std::sin(phase_));

    phase_ += (2 * M_PI * freq_) / kGeneralFrequency;
    if (phase_ > 2 * M_PI) {
      phase_ -= 2 * M_PI;
    }
  }
}

}  // namespace instr

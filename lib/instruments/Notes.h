#pragma once

#include <cmath>
#include <cstdint>

const int kGeneralFrequency = 44100;

namespace instr {

class Note {
 public:
  Note(int start, double pitch, int duration, int velocity, int bpm,
       int resolution, uint64_t pattern_start)
      : pitch_(pitch),
        velocity_(velocity),
        start_(start),
        duration_(duration),
        phase_(0) {
    start_ =
        std::ceil(kGeneralFrequency * (static_cast<double>(60 * start) /
                                       static_cast<double>(bpm * resolution))) +
        pattern_start;
    duration_ =
        std::floor(kGeneralFrequency * (static_cast<double>(60 * duration) /
                                        static_cast<double>(bpm * resolution)));
  }

  uint64_t start() const { return start_; }
  double pitch() const { return pitch_; }
  uint64_t duration() const { return duration_; }
  int velocity() const { return velocity_; }
  double phase() const { return phase_; }

  void SetPhase(double new_phase) { phase_ = new_phase; }

 private:
  uint64_t start_;
  double pitch_;
  uint64_t duration_;
  int velocity_;
  double phase_;
};
}  // namespace instr

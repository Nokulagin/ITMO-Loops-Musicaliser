#pragma once

#include <cstdint>
#include <iostream>
#include <vector>
namespace instr {

class Effect {
 public:
  virtual ~Effect() = default;

  virtual void Apply(std::vector<float>& data) = 0;
  virtual uint64_t TailSize() const { return 0; }
};

class Gain : public Effect {
 public:
  Gain(double gain) : gain_(gain) {}
  void Apply(std::vector<float>& data);

 private:
  double gain_;
};

class Echo : public Effect {
 public:
  Echo(double delay, double decay)
      : delay_(delay), decay_(decay), tail_(std::vector<float>(delay + 1, 0)) {}
  void Apply(std::vector<float>& data);
  uint64_t TailSize() const { return delay_; }

 private:
  uint64_t delay_;
  double decay_;
  std::vector<float> tail_;
};

class Tremolo : public Effect {
 public:
  Tremolo(double freq, double depth) : freq_(freq), depth_(depth), phase_(0) {}
  void Apply(std::vector<float>& data);

  double phase() const { return phase_; }
  void SetPhase(double new_phase) { phase_ = new_phase; }

 private:
  double freq_;
  double depth_;
  double phase_;
};
}  // namespace instr

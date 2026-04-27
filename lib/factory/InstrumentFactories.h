#pragma once

#include "../instruments/Instruments.h"

namespace instr {
namespace factory {

struct InstrumentParams {
  std::unordered_map<std::string, double> double_args;
  std::unordered_map<std::string, int> int_args;
  std::unordered_map<std::string, std::string> str_args;
  std::unordered_map<std::string, std::pair<int, int>> int_pair_args;
};

enum class InstrArgType {
  kDouble,
  kInt,
  kStr,
  kIntPair,
};

struct InstrArgSpec {
  std::string name;
  InstrArgType type;
};

class InstrumentFactory {
 public:
  virtual ~InstrumentFactory() = default;
  InstrumentFactory(std::string& name) : instr_name_(name) {}

  virtual bool Validate() = 0;
  virtual Instrument* Create() = 0;

  const std::vector<InstrArgSpec>& arg_specs() const { return arg_specs_; }
  InstrumentParams& params() { return params_; }
  std::vector<Effect*>& effects() { return effects_; }
  const std::string& name() const { return instr_name_; }

 protected:
  std::string instr_name_;
  std::vector<InstrArgSpec> arg_specs_;
  InstrumentParams params_;
  std::vector<Effect*> effects_;
};

class SamplerFactory final : public InstrumentFactory {
 public:
  SamplerFactory(std::string& name);
  bool Validate();
  Instrument* Create();
};

class SquareFactory final : public InstrumentFactory {
 public:
  SquareFactory(std::string& name);
  bool Validate();
  Instrument* Create();
};

class SineFactory final : public InstrumentFactory {
 public:
  SineFactory(std::string& name);
  bool Validate();
  Instrument* Create();
};

class TriangleFactory final : public InstrumentFactory {
 public:
  TriangleFactory(std::string& name);
  bool Validate();
  Instrument* Create();
};
}  // namespace factory
}  // namespace instr

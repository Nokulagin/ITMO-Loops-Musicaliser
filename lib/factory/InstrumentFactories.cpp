#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "../instruments/Instruments.h"
#include "../instruments/Notes.h"
#include "../wav/WavEditor.h"
#include "InstrumentFactories.h"

namespace fs = std::filesystem;

namespace instr {
namespace factory {

// arguments specifications

SamplerFactory::SamplerFactory(std::string& name) : InstrumentFactory(name) {
  arg_specs_ = {{"attack", InstrArgType::kDouble},
                {"release", InstrArgType::kDouble},
                {"sample", InstrArgType::kStr},
                {"root", InstrArgType::kStr},
                {"loop", InstrArgType::kIntPair}};
}

SquareFactory::SquareFactory(std::string& name) : InstrumentFactory(name) {
  arg_specs_ = {{"attack", InstrArgType::kDouble},
                {"release", InstrArgType::kDouble},
                {"duty", InstrArgType::kInt}};
}

SineFactory::SineFactory(std::string& name) : InstrumentFactory(name) {
  arg_specs_ = {{"attack", InstrArgType::kDouble},
                {"release", InstrArgType::kDouble}};
}

TriangleFactory::TriangleFactory(std::string& name) : InstrumentFactory(name) {
  arg_specs_ = {{"attack", InstrArgType::kDouble},
                {"release", InstrArgType::kDouble}};
}

// validation funcs

bool SamplerFactory::Validate() {
  if (params_.str_args.find("root") == params_.str_args.end()) {
    std::cerr << "Instrument " << instr_name_
              << " wasn't provided argument root";
    return false;
  }
  if (frequencies.find(params_.str_args["root"]) == frequencies.end()) {
    std::cerr << "Note doesn't exist in root argument of instrument "
              << instr_name_;
    return false;
  }

  if (params_.str_args.find("sample") == params_.str_args.end()) {
    std::cerr << "Instrument " << instr_name_
              << " wasn't provided argument sample";
    return false;
  }
  std::string sample = params_.str_args["sample"];

  if (!fs::exists(sample)) {
    std::cerr << "Provided sample " << sample
              << " doesn't exist in instruments " << instr_name_;
    return false;
  }

  if (fs::path(sample).extension() != ".wav") {
    std::cerr << "Provided sample is not in a .wav format: " << sample
              << " in insturment " << instr_name_;
    return false;
  }

  if (!wav::ValidateWav(sample)) {
    std::cerr << sample
              << " has incorrect header or can't be opened in instrument "
              << instr_name_;
    return false;
  }

  if (params_.int_pair_args.find("loop") != params_.int_pair_args.end()) {
    std::pair<int, int> loop = params_.int_pair_args["loop"];
    if (loop.second < loop.first) {
      std::cerr << "Start of loop is later than end in instrument "
                << instr_name_;
      return false;
    }
  }

  return true;
}

bool SquareFactory::Validate() {
  if (params_.int_args.find("duty") == params_.int_args.end()) {
    std::cerr << "Instrument " << instr_name_
              << " wasn't provided duty argument";
    return false;
  }
  int duty = params_.int_args["duty"];
  if (duty < 0 || duty > 100) {
    std::cerr << "Duty argument of intrument " << instr_name_
              << " is not out of range (0, 100)";
    return false;
  }
  return true;
}

bool SineFactory::Validate() { return true; }

bool TriangleFactory::Validate() { return true; }

// Create funcs

Instrument* SamplerFactory::Create() {
  uint64_t attack;
  if (params_.double_args.find("attack") == params_.double_args.end()) {
    attack = 0;
  } else {
    attack = std::floor(kGeneralFrequency * params_.double_args["attack"]);
  }

  uint64_t release;
  if (params_.double_args.find("release") == params_.double_args.end()) {
    release = 0;
  } else {
    release = std::floor(kGeneralFrequency * params_.double_args["release"]);
  }

  std::pair<int, int> loop;
  if (params_.int_pair_args.find("loop") == params_.int_pair_args.end()) {
    loop = {0, 0};
  } else {
    loop = params_.int_pair_args["loop"];
  }

  std::ifstream sample_file(params_.str_args["sample"]);
  std::vector<float> samples = wav::ReadSample(sample_file);

  double root = frequencies[params_.str_args["root"]];

  return new Sampler(instr_name_, attack, release, samples, loop, root,
                     effects_);
}

Instrument* SquareFactory::Create() {
  uint64_t attack;
  if (params_.double_args.find("attack") == params_.double_args.end()) {
    attack = 0;
  } else {
    attack = std::floor(kGeneralFrequency * params_.double_args["attack"]);
  }

  uint64_t release;
  if (params_.double_args.find("release") == params_.double_args.end()) {
    release = 0;
  } else {
    release = std::floor(kGeneralFrequency * params_.double_args["release"]);
  }

  int duty = params_.int_args["duty"];

  return new Square(instr_name_, attack, release, duty, effects_);
}

Instrument* SineFactory::Create() {
  uint64_t attack;
  if (params_.double_args.find("attack") == params_.double_args.end()) {
    attack = 0;
  } else {
    attack = std::floor(kGeneralFrequency * params_.double_args["attack"]);
  }

  uint64_t release;
  if (params_.double_args.find("release") == params_.double_args.end()) {
    release = 0;
  } else {
    release = std::floor(kGeneralFrequency * params_.double_args["release"]);
  }

  return new Sine(instr_name_, attack, release, effects_);
}

Instrument* TriangleFactory::Create() {
  uint64_t attack;
  if (params_.double_args.find("attack") == params_.double_args.end()) {
    attack = 0;
  } else {
    attack = std::floor(kGeneralFrequency * params_.double_args["attack"]);
  }

  uint64_t release;
  if (params_.double_args.find("release") == params_.double_args.end()) {
    release = 0;
  } else {
    release = std::floor(kGeneralFrequency * params_.double_args["release"]);
  }

  return new Sine(instr_name_, attack, release, effects_);
}
}  // namespace factory
}  // namespace instr

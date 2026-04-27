#include <cmath>
#include <iostream>

#include "../instruments/Effects.h"
#include "../instruments/Notes.h"
#include "EffectFactories.h"

namespace instr {
namespace factory {

bool GainEffFactory::Validate() {
  if (params_.double_args.find("gain") == params_.double_args.end()) {
    std::cerr << "Effect gain is missing argument gain";
    return false;
  }

  return true;
}

Effect* GainEffFactory::Create() {
  double gain = params_.double_args["gain"];
  return new Gain(gain);
}

bool EchoEffFactory::Validate() {
  if (params_.double_args.find("delay") == params_.double_args.end()) {
    std::cerr << "Effect echo is missing argument delay";
    return false;
  }
  if (params_.double_args.find("decay") == params_.double_args.end()) {
    std::cerr << "Effect echo is missing argument decay";
    return false;
  }

  return true;
}

Effect* EchoEffFactory::Create() {
  double delay = std::floor(params_.double_args["delay"] * kGeneralFrequency);
  double decay = params_.double_args["decay"];

  return new Echo(delay, decay);
}

bool TremoloEffFactory::Validate() {
  if (params_.double_args.find("freq") == params_.double_args.end()) {
    std::cerr << "Effect tremolo is missing argument freq";
    return false;
  }
  if (params_.double_args.find("depth") == params_.double_args.end()) {
    std::cerr << "Effect tremolo is missing argument depth";
    return false;
  }

  return true;
}

Effect* TremoloEffFactory::Create() {
  double freq = params_.double_args["freq"];
  double depth = params_.double_args["depth"];

  return new Tremolo(freq, depth);
}
}  // namespace factory
}  // namespace instr

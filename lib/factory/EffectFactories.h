#pragma once

#include <string>
#include <unordered_map>

#include "../instruments/Effects.h"

namespace instr {
namespace factory {

enum class EffectArgType {
  kDouble,
};

struct EffectArgSpec {
  std::string name;
  EffectArgType type;
};

struct EffectParams {
  std::unordered_map<std::string, double> double_args;
};

class EffectFactory {
 public:
  EffectFactory(std::string& type) : type_(type) {}
  virtual ~EffectFactory() = default;

  virtual bool Validate() = 0;
  virtual Effect* Create() = 0;

  const std::vector<EffectArgSpec>& arg_specs() const { return arg_specs_; }
  EffectParams& params() { return params_; }
  const std::string& type() const { return type_; }

 protected:
  std::string type_;
  std::vector<EffectArgSpec> arg_specs_;
  EffectParams params_;
};

class GainEffFactory final : public EffectFactory {
 public:
  GainEffFactory(std::string& type) : EffectFactory(type) {
    arg_specs_ = {{"gain", EffectArgType::kDouble}};
  }
  bool Validate();
  Effect* Create();
};

class EchoEffFactory final : public EffectFactory {
 public:
  EchoEffFactory(std::string& type) : EffectFactory(type) {
    arg_specs_ = {{"decay", EffectArgType::kDouble},
                  {"delay", EffectArgType::kDouble}};
  }
  bool Validate();
  Effect* Create();
};

class TremoloEffFactory final : public EffectFactory {
 public:
  TremoloEffFactory(std::string& type) : EffectFactory(type) {
    arg_specs_ = {{"freq", EffectArgType::kDouble},
                  {"depth", EffectArgType::kDouble}};
  }
  bool Validate();
  Effect* Create();
};
}  // namespace factory
}  // namespace instr

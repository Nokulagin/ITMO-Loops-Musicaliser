#include <cstdint>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

#include "../factory/EffectFactories.h"
#include "DSLParsers.h"

namespace dsl {

EffectParser::EffectParser(std::ifstream& in, uint64_t line_number,
                           std::string& type, std::stringstream& ss)
    : ParserBase(in, line_number) {
  if (type == "gain") {
    effect_factory_ = new instr::factory::GainEffFactory(type);
  } else if (type == "echo") {
    effect_factory_ = new instr::factory::EchoEffFactory(type);
  } else if (type == "tremolo") {
    effect_factory_ = new instr::factory::TremoloEffFactory(type);
  }
  line_buffer_ << ss.rdbuf();
}

std::optional<std::string> EffectParser::ParseArgValue(std::string& word,
                                                       std::string arg_name) {
  std::string arg_str = word.substr(word.find('=') + 1, word.size());
  if (arg_str.empty()) {
    std::cerr << "Assigned nothing to " << arg_name << " ";
    return {};
  }

  return arg_str;
}

bool EffectParser::Parse() {
  while (auto word = ConsumeWord()) {
    std::string arg = word.value();
    int pos = arg.find('=');
    if (pos == -1) {
      std::cerr << "Incorrect argument format for effect "
                << effect_factory_->type() << " | line " << line_number_
                << std::endl;
      return false;
    }
    std::string arg_name = arg.substr(0, pos);

    int i;
    for (i = 0; i < effect_factory_->arg_specs().size(); i++) {
      if (effect_factory_->arg_specs()[i].name == arg_name) {
        break;
      }
    }

    if (i == effect_factory_->arg_specs().size()) {
      std::cerr << "Unknown argument " << arg_name << " for effect "
                << effect_factory_->type() << " | line " << line_number_
                << std::endl;
      return false;
    }

    switch (effect_factory_->arg_specs()[i].type) {
      case instr::factory::EffectArgType::kDouble: {
        double arg_val;
        if (effect_factory_->params().double_args.find(arg_name) !=
            effect_factory_->params().double_args.end()) {
          std::cerr << "Duplicate " << arg_name << " argument for effect "
                    << effect_factory_->type() << " | line " << line_number_
                    << std::endl;
          return false;
        }
        if (auto arg_val_opt = ParseDoubleArg(arg, arg_name)) {
          arg_val = arg_val_opt.value();
          effect_factory_->params().double_args[arg_name] = arg_val;
          continue;
        }
        std::cerr << "for effect " << effect_factory_->type() << " | line "
                  << line_number_ << std::endl;
        return false;
      }
    }
  }

  if (!effect_factory_->Validate()) {
    std::cerr << " | line " << line_number_ << std::endl;
    return false;
  }
  return true;
}
}  // namespace dsl

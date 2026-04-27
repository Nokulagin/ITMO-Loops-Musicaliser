#include <cstdint>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../factory/InstrumentFactories.h"
#include "../instruments/Effects.h"
#include "DSLParsers.h"

namespace dsl {

InstrumentParser::InstrumentParser(std::ifstream& in, uint64_t line_number,
                                   std::string& name, std::string& type)
    : ParserBase(in, line_number) {
  if (type == "sampler") {
    instr_factory_ = new instr::factory::SamplerFactory(name);
  } else if (type == "square") {
    instr_factory_ = new instr::factory::SquareFactory(name);
  } else if (type == "sine") {
    instr_factory_ = new instr::factory::SineFactory(name);
  } else if (type == "triangle") {
    instr_factory_ = new instr::factory::TriangleFactory(name);
  }
}

bool InstrumentParser::IsEffect(std::string& word) {
  if (word == "gain") {
    return true;
  }
  if (word == "echo") {
    return true;
  }
  if (word == "tremolo") {
    return true;
  }

  return false;
}

instr::Effect* InstrumentParser::ParseEffect() {
  if (auto type = ConsumeWord()) {
    if (!IsEffect(type.value())) {
      std::cerr << "Unknown effect type " << type.value() << " | line "
                << line_number_ << std::endl;
      return nullptr;
    }
    EffectParser effect_parser(file_, line_number_, type.value(), line_buffer_);
    if (!effect_parser.Parse()) {
      return nullptr;
    }
    return effect_parser.CreateEffect();
  }
  std::cerr << "Effect of instrument " << instr_factory_->name()
            << " is missing type | line " << line_number_ << std::endl;
  return nullptr;
}

bool InstrumentParser::Parse() {
  while (GetLine()) {
    std::string word;

    if (auto temp_word = ConsumeWord()) {
      word = temp_word.value();
    } else {
      continue;
    }

    if (word == "end") {
      if (!instr_factory_->Validate()) {
        std::cerr << " | line " << line_number_ << std::endl;
        return false;
      }
      return true;
    }

    if (word == "effect") {
      instr::Effect* effect = ParseEffect();
      if (!effect) {
        return false;
      }

      instr_factory_->effects().push_back(effect);
      continue;
    }

    int pos = word.find('=');
    if (pos == -1) {
      std::cerr << "Incorrect argument format " << word << " in instrument "
                << instr_factory_->name() << " | line " << line_number_
                << std::endl;
      return false;
    }
    std::string arg_name = word.substr(0, pos);

    int i;
    for (i = 0; i < instr_factory_->arg_specs().size(); i++) {
      if (instr_factory_->arg_specs()[i].name == arg_name) {
        break;
      }
    }

    if (i == instr_factory_->arg_specs().size()) {
      std::cerr << "Unknown argument " << arg_name << " in instrument "
                << instr_factory_->name() << " | line " << line_number_
                << std::endl;
      return false;
    }

    switch (instr_factory_->arg_specs()[i].type) {
      case instr::factory::InstrArgType::kInt: {
        int arg_val;
        if (instr_factory_->params().int_args.find(arg_name) !=
            instr_factory_->params().int_args.end()) {
          std::cerr << "Duplicate " << arg_name << " argument in instrument "
                    << instr_factory_->name() << " | line " << line_number_
                    << std::endl;
          return false;
        }
        if (auto arg_val_opt = ParseIntArg(word, arg_name)) {
          arg_val = arg_val_opt.value();
          instr_factory_->params().int_args[arg_name] = arg_val;
          continue;
        }
        std::cerr << "in instrument " << instr_factory_->name() << " | line "
                  << line_number_ << std::endl;
        return false;
      }

      case instr::factory::InstrArgType::kDouble: {
        double arg_val;
        if (instr_factory_->params().double_args.find(arg_name) !=
            instr_factory_->params().double_args.end()) {
          std::cerr << "Duplicate " << arg_name << " argument in instrument "
                    << instr_factory_->name() << " | line " << line_number_
                    << std::endl;
          return false;
        }
        if (auto arg_val_opt = ParseDoubleArg(word, arg_name)) {
          arg_val = arg_val_opt.value();
          instr_factory_->params().double_args[arg_name] = arg_val;
          continue;
        }
        std::cerr << "in instrument " << instr_factory_->name() << " | line "
                  << line_number_ << std::endl;
        return false;
      }

      case instr::factory::InstrArgType::kStr: {
        std::string arg_val;
        if (instr_factory_->params().str_args.find(arg_name) !=
            instr_factory_->params().str_args.end()) {
          std::cerr << "Duplicate " << arg_name << " argument in instrument "
                    << instr_factory_->name() << " | line " << line_number_
                    << std::endl;
          return false;
        }
        if (auto arg_val_opt = ParseStringArg(word, arg_name)) {
          arg_val = arg_val_opt.value();
          instr_factory_->params().str_args[arg_name] = arg_val;
          continue;
        }
        std::cerr << "in instrument " << instr_factory_->name() << " | line "
                  << line_number_ << std::endl;
        return false;
      }

      case instr::factory::InstrArgType::kIntPair: {
        std::pair<int, int> arg_val;
        if (instr_factory_->params().int_pair_args.find(arg_name) !=
            instr_factory_->params().int_pair_args.end()) {
          std::cerr << "Duplicate " << arg_name << " argument in instrument "
                    << instr_factory_->name() << " | line " << line_number_
                    << std::endl;
          return false;
        }
        if (auto arg_val_opt = ParseIntPairArg(word, arg_name)) {
          arg_val = arg_val_opt.value();
          instr_factory_->params().int_pair_args[arg_name] = arg_val;
          continue;
        }
        std::cerr << "in instrument " << instr_factory_->name() << " | line "
                  << line_number_ << std::endl;
        return false;
      }
    }
  }

  std::cerr << "File ended before end of definition of instrument "
            << instr_factory_->name() << " | line " << line_number_
            << std::endl;
  return false;
}
}  // namespace dsl

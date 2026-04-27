#pragma once

#include <cstdint>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <streambuf>
#include <string>
#include <unordered_map>

#include "../factory/EffectFactories.h"
#include "../factory/InstrumentFactories.h"
#include "../instruments/Effects.h"
#include "../instruments/Instruments.h"
#include "../instruments/Notes.h"

namespace dsl {

class ParserBase {
 public:
  ParserBase(std::ifstream& in, uint64_t line_number)
      : file_(in), line_number_(line_number) {}
  virtual ~ParserBase() = default;

  virtual bool Parse() = 0;

  uint64_t GetLineNumber() const { return line_number_; }

 protected:
  std::ifstream& file_;
  std::stringstream line_buffer_;
  uint64_t line_number_;

  bool GetLine();
  std::optional<std::string> ConsumeWord();

  std::optional<double> ProccessStrToDouble(std::string& word);
  std::optional<int> ProccessStrToInt(std::string& word);
  virtual std::optional<std::string> ParseArgValue(std::string& word,
                                                   std::string arg_name);
  std::optional<double> ParseDoubleArg(std::string& word, std::string arg_name);
  std::optional<int> ParseIntArg(std::string& word, std::string arg_name);
  std::optional<std::string> ParseStringArg(std::string& word,
                                            std::string arg_name);
  std::optional<std::pair<int, int>> ParseIntPairArg(std::string& word,
                                                     std::string arg_name);
};

class GeneralParser final : public ParserBase {
 public:
  GeneralParser(std::ifstream& in, uint64_t line_number = 0)
      : ParserBase(in, line_number), bpm_(0) {}
  ~GeneralParser() {
    for (auto name : instruments_names_) {
      delete instruments_[name];
      for (auto note : notes_[name]) {
        delete note;
      }
    }
  }
  GeneralParser(const GeneralParser& other) = delete;
  GeneralParser& operator=(const GeneralParser& other) = delete;

  bool Parse();

 private:
  enum class Token {
    kBpm,
    kPattern,
    kInstrument,
    kUnknownToken,
    kEnd,
  };

  Token Tokenize(std::string& word);
  bool IsInstrument(std::string& word);

  bool ProccessBpm();
  bool ProccessInstrument();
  bool ProccessPattern(std::string& name, uint64_t pattern_start);
  bool ParseNote(std::string& name, std::string& instr_name, int resolution,
                 int start, uint64_t pattern_start);
  bool ProccessPatternCall(std::string& name, int start, int resolution,
                           uint64_t pattern_start);

  std::optional<int> ParseResolution(std::string& name);

 public:
  int bpm_;
  std::unordered_map<std::string, instr::Instrument*> instruments_;
  std::vector<std::string> instruments_names_;
  std::unordered_map<std::string, std::pair<uint64_t, uint64_t>> patterns_;
  std::unordered_map<std::string, std::vector<instr::Note*>> notes_;
};

class InstrumentParser final : public ParserBase {
 public:
  InstrumentParser(std::ifstream& in, uint64_t line_number, std::string& name,
                   std::string& type);
  ~InstrumentParser() { delete instr_factory_; }
  InstrumentParser(const InstrumentParser& other) = delete;
  InstrumentParser& operator=(const InstrumentParser& other) = delete;

  bool Parse();
  instr::Instrument* CreateInstrument() { return instr_factory_->Create(); }

 private:
  instr::factory::InstrumentFactory* instr_factory_;

  instr::Effect* ParseEffect();
  bool IsEffect(std::string& word);
};

class EffectParser final : public ParserBase {
 public:
  EffectParser(std::ifstream& in, uint64_t line_number, std::string& type,
               std::stringstream& ss);
  ~EffectParser() { delete effect_factory_; }
  EffectParser(const EffectParser& other) = delete;
  EffectParser& operator=(const EffectParser& other) = delete;

  std::optional<std::string> ParseArgValue(std::string& word,
                                           std::string arg_name);

  bool Parse();

  instr::Effect* CreateEffect() { return effect_factory_->Create(); }

 private:
  instr::factory::EffectFactory* effect_factory_;
};
}  // namespace dsl

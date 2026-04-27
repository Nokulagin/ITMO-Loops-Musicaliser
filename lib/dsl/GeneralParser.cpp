#include <cmath>
#include <cstdint>
#include <ios>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

#include "../instruments/Instruments.h"
#include "../instruments/Notes.h"
#include "DSLParsers.h"

namespace dsl {

GeneralParser::Token GeneralParser::Tokenize(std::string& word) {
  if (word == "bpm") {
    return Token::kBpm;
  }
  if (word == "instrument") {
    return Token::kInstrument;
  }
  if (word == "pattern") {
    return Token::kPattern;
  }
  if (word == "end") {
    return Token::kEnd;
  }

  return Token::kUnknownToken;
}

bool GeneralParser::IsInstrument(std::string& word) {
  if (word == "sampler") {
    return true;
  }
  if (word == "square") {
    return true;
  }
  if (word == "sine") {
    return true;
  }
  if (word == "triangle") {
    return true;
  }

  return false;
}

bool GeneralParser::ProccessBpm() {
  if (auto next_word = ConsumeWord()) {
    if (auto val = ProccessStrToInt(next_word.value())) {
      bpm_ = *val;
    } else {
      std::cerr << " | line " << line_number_ << std::endl;
      return false;
    }
  } else {
    std::cerr << "Bpm value missing | line " << line_number_ << std::endl;
    return false;
  }

  return true;
}

bool GeneralParser::ProccessInstrument() {
  std::string name;
  std::string type;

  if (auto next_word = ConsumeWord()) {
    name = next_word.value();
    if (instruments_.find(name) != instruments_.end()) {
      std::cerr << "Redefinition of instrument " << name << " | line "
                << line_number_ << std::endl;
      return false;
    }
  } else {
    std::cerr << "Missing instrument name | line " << line_number_ << std::endl;
    return false;
  }

  if (auto next_word = ConsumeWord()) {
    type = next_word.value();
  } else {
    std::cerr << "Instrument " << name << " is missing instrument type | line "
              << line_number_ << std::endl;
    return false;
  }

  if (auto next_word = ConsumeWord()) {
    std::cerr << "Extra arguments for instrument " << name
              << " declaration | line " << line_number_ << std::endl;
    return false;
  }

  if (!IsInstrument(type)) {
    std::cerr << "Instrument " << type << " doesn't exist | line "
              << line_number_ << std::endl;
    return false;
  }
  InstrumentParser inst_parser(file_, line_number_, name, type);
  if (!inst_parser.Parse()) {
    return false;
  }

  instruments_[name] = inst_parser.CreateInstrument();
  instruments_names_.push_back(name);
  line_number_ = inst_parser.GetLineNumber();

  return true;
}

bool GeneralParser::ParseNote(std::string& pattern_name,
                              std::string& instr_name, int resolution,
                              int start, uint64_t pattern_start) {
  int duration;
  double pitch;
  int velocity;

  if (instruments_.find(instr_name) == instruments_.end()) {
    std::cerr << "Instrument " << instr_name << " is not defined | line "
              << line_number_ << std::endl;
    return false;
  }

  if (auto pitch_str = ConsumeWord()) {
    if (instr::frequencies.find(pitch_str.value()) ==
        instr::frequencies.end()) {
      std::cerr << "Such note doesn't exist: " << pitch_str.value()
                << " | line " << line_number_ << std::endl;
      return false;
    }
    pitch = instr::frequencies[pitch_str.value()];
  } else {
    std::cerr << "Note is missing pitch | line " << line_number_ << std::endl;
    return false;
  }

  if (auto duration_str = ConsumeWord()) {
    if (auto duration_val = ProccessStrToInt(duration_str.value())) {
      duration = duration_val.value();
    } else {
      std::cerr << " for duration of a note | line " << line_number_
                << std::endl;
      return false;
    }
  } else {
    std::cerr << "Note is missing duration | line " << line_number_
              << std::endl;
    return false;
  }

  if (auto velocity_str = ConsumeWord()) {
    if (auto velocity_val = ProccessStrToInt(velocity_str.value())) {
      if (velocity_val.value() < 0 || velocity_val.value() > 100) {
        std::cerr << "Velocity is out of bounds (0, 100) | line "
                  << line_number_ << std::endl;
        return false;
      }
      velocity = velocity_val.value();
    } else {
      std::cerr << " for duration of a note | line " << line_number_
                << std::endl;
      return false;
    }
  } else {
    std::cerr << "Note is missing duration | line " << line_number_
              << std::endl;
    return false;
  }

  if (ConsumeWord()) {
    std::cerr << "Extra arguments for note | line " << line_number_
              << std::endl;
    return false;
  }

  instr::Note* note = new instr::Note(start, pitch, duration, velocity, bpm_,
                                      resolution, pattern_start);
  notes_[instr_name].push_back(note);

  return true;
}

bool GeneralParser::ProccessPatternCall(std::string& name, int start,
                                        int resolution,
                                        uint64_t pattern_start) {
  uint64_t return_point = static_cast<uint64_t>(file_.tellg());
  std::string pattern_name = name.substr(1);
  uint64_t relative_start =
      std::ceil(kGeneralFrequency * (static_cast<double>(60 * start) /
                                     static_cast<double>(bpm_ * resolution))) +
      pattern_start;

  if (patterns_.find(pattern_name) == patterns_.end()) {
    std::cerr << "Pattern with name " << pattern_name
              << " was not defined | line " << line_number_ << std::endl;
    return false;
  }

  file_.seekg(patterns_[pattern_name].first, std::ios::beg);
  uint64_t old_line_number = line_number_;
  line_number_ = patterns_[pattern_name].second;

  if (!ProccessPattern(pattern_name, relative_start)) {
    return false;
  }

  file_.seekg(return_point);
  line_number_ = old_line_number;

  return true;
}

std::optional<int> GeneralParser::ParseResolution(std::string& name) {
  if (auto res = ConsumeWord()) {
    if (res.value() != "resolution") {
      std::cerr << "Pattern " << name << " is missing resolution | line "
                << line_number_ << std::endl;
      return {};
    }
    if (auto res_str = ConsumeWord()) {
      if (auto res_val = ProccessStrToInt(res_str.value())) {
        if (res_val.value() <= 0) {
          std::cerr << "Incorrect resolution value for pattern " << name
                    << " | line " << line_number_ << std::endl;
          return {};
        }
        return res_val;

      } else {
        std::cerr << " for pattern " << name << " | line " << line_number_
                  << std::endl;
        return {};
      }
    } else {
      std::cerr << "Pattern " << name << " is missing resolution value | line "
                << line_number_ << std::endl;
      return {};
    }

  } else {
    std::cerr << "Pattern " << name << " is missing resolution | line "
              << line_number_ << std::endl;
    return {};
  }
}

bool GeneralParser::ProccessPattern(std::string& name, uint64_t pattern_start) {
  if (name != "main") {
    GetLine();
    ConsumeWord();
    ConsumeWord();
  }

  if (bpm_ == 0) {
    std::cerr << "Bpm was not defined" << std::endl;
    return false;
  }
  int resolution;

  if (auto res = ParseResolution(name)) {
    resolution = res.value();
  } else {
    return false;
  }

  while (GetLine()) {
    std::string word;
    if (auto next_word = ConsumeWord()) {
      word = next_word.value();
    } else {
      continue;
    }

    if (word == "end") {
      return true;
    }

    int start;
    if (auto start_val = ProccessStrToInt(word)) {
      start = start_val.value();
    } else {
      std::cerr << " for start of a note or pattern | line " << line_number_
                << std::endl;
      return false;
    }

    if (auto next_word = ConsumeWord()) {
      word = next_word.value();
    } else {
      std::cerr << "Missing note or pattern call | line " << line_number_
                << std::endl;
      return false;
    }

    if (word[0] == '@') {
      if (!ProccessPatternCall(word, start, resolution, pattern_start)) {
        return false;
      }
      continue;
    }

    if (ParseNote(name, word, resolution, start, pattern_start)) {
      continue;
    }

    return false;
  }

  std::cerr << "File ended before end of a pattern " << name << std::endl;
  return false;
}

bool GeneralParser::Parse() {
  bool is_in_pattern = false;

  while (GetLine()) {
    std::string word;
    if (auto temp_word = ConsumeWord()) {
      word = temp_word.value();
    } else {
      continue;
    }

    switch (Tokenize(word)) {
      case Token::kBpm: {
        if (!ProccessBpm()) {
          return false;
        }
        continue;
      }

      case Token::kInstrument: {
        if (!ProccessInstrument()) {
          return false;
        }
        continue;
      }

      case Token::kPattern: {
        if (auto pattern_name = ConsumeWord()) {
          if (pattern_name.value() == "main") {
            return ProccessPattern(pattern_name.value(), 0);
          }
          if (patterns_.find(pattern_name.value()) == patterns_.end()) {
            patterns_[pattern_name.value()] = {
                static_cast<uint64_t>(file_.tellg()) -
                    line_buffer_.str().size() - 1,
                line_number_};
            is_in_pattern = true;
            continue;
          }

          std::cerr << "Redefinition of pattern " << pattern_name.value()
                    << " | line " << line_number_ << std::endl;
        }

        std::cerr << "Missing pattern name | line " << line_number_
                  << std::endl;

        return false;
      }

      case Token::kEnd: {
        if (is_in_pattern) {
          is_in_pattern = false;
          continue;
        }

        std::cerr << "End doesn't end any definition | line " << line_number_
                  << std::endl;
        return false;
      }
      case Token::kUnknownToken: {
        if (is_in_pattern) {
          continue;
        }
        std::cerr << "Unknown keyword: " << word << std::endl;
        return false;
      }
    }
  }

  return true;
}
}  // namespace dsl

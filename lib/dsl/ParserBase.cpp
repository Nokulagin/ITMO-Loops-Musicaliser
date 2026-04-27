#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

#include "DSLParsers.h"

namespace dsl {

bool ParserBase::GetLine() {
  line_buffer_.str(std::string());
  line_buffer_.clear();
  std::string line;
  if (!std::getline(file_, line)) {
    return false;
  }
  line_number_++;
  line_buffer_ << line;
  return true;
}

std::optional<std::string> ParserBase::ConsumeWord() {
  std::string word;

  if (line_buffer_ >> word) {
    if (word.find('#') == 0) {
      return {};
    }
    return word;
  }

  return {};
}

std::optional<int> ParserBase::ProccessStrToInt(std::string& val) {
  int out;
  try {
    out = std::stoi(val);
  } catch (std::invalid_argument) {
    std::cerr << "Invalid argument: " << val << " ";
    return {};
  } catch (std::out_of_range) {
    std::cerr << "Argument value out of range: " << val << " ";
    return {};
  }

  return out;
}

std::optional<double> ParserBase::ProccessStrToDouble(std::string& val) {
  double out;
  try {
    out = std::stod(val);
  } catch (std::invalid_argument) {
    std::cerr << "Invalid argument: " << val << " ";
    return {};
  } catch (std::out_of_range) {
    std::cerr << "Argument value out of range: " << val << " ";
    return {};
  }

  return out;
}

std::optional<std::string> ParserBase::ParseArgValue(std::string& word,
                                                     std::string arg_name) {
  std::string arg_str = word.substr(word.find('=') + 1, word.size());
  if (arg_str.empty()) {
    std::cerr << "Assigned nothing to " << arg_name << " ";
    return {};
  }
  if (ConsumeWord()) {
    std::cerr << "Extra arguments present in " << arg_name
              << " argument assignment of ";
    return {};
  }

  return arg_str;
}

std::optional<double> ParserBase::ParseDoubleArg(std::string& word,
                                                 std::string arg_name) {
  std::string arg_str;
  if (auto arg_str_opt = ParseArgValue(word, arg_name)) {
    arg_str = arg_str_opt.value();
  } else {
    return {};
  }
  if (auto arg = ProccessStrToDouble(arg_str)) {
    return arg;
  }

  std::cerr << " in " << arg_name << " argument of ";
  return {};
}

std::optional<int> ParserBase::ParseIntArg(std::string& word,
                                           std::string arg_name) {
  std::string arg_str;
  if (auto arg_str_opt = ParseArgValue(word, arg_name)) {
    arg_str = arg_str_opt.value();
  } else {
    return {};
  }
  if (auto arg = ProccessStrToInt(arg_str)) {
    return arg;
  }

  std::cerr << " in " << arg_name << " argument of ";
  return {};
}

std::optional<std::string> ParserBase::ParseStringArg(std::string& word,
                                                      std::string arg_name) {
  if (auto arg_str_opt = ParseArgValue(word, arg_name)) {
    return arg_str_opt.value();
  } else {
    return {};
  }
  return {};
}

std::optional<std::pair<int, int>> ParserBase::ParseIntPairArg(
    std::string& word, std::string arg_name) {
  std::string pair_str;
  if (auto pair_str_opt = ParseArgValue(word, arg_name)) {
    pair_str = pair_str_opt.value();
  } else {
    return {};
  }

  int comma_ind = pair_str.find(',');
  if (comma_ind == -1) {
    std::cerr << "Incorrect argument " << arg_name << " value format ";
    return {};
  }

  std::string pair_first_str = pair_str.substr(0, comma_ind);
  if (pair_first_str.empty()) {
    std::cerr << "Missing first value for argument " << arg_name << " ";
    return {};
  }
  std::string pair_second_str = pair_str.substr(comma_ind + 1, pair_str.size());
  if (pair_second_str.empty()) {
    std::cerr << "Missing second value for argument " << arg_name << " ";
    return {};
  }

  std::pair<int, int> pair;
  if (auto pair_first = ProccessStrToInt(pair_first_str)) {
    pair.first = pair_first.value();
  } else {
    std::cerr << " in first value of argument " << arg_name << " ";
    return {};
  }

  if (auto pair_second = ProccessStrToInt(pair_second_str)) {
    pair.second = pair_second.value();
  } else {
    std::cerr << " in second value of argument " << arg_name << " ";
    return {};
  }

  return pair;
}
}  // namespace dsl

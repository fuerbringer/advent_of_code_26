#pragma once
#include <optional>
#include <string>
#include <regex>
#include <utility>
#include <format>

enum class Button
{
  APPEND = 0,
  BACKSPACE,
  DIVIDE,
  MULTIPLY,
  OCTAL,
  REPLACE,
  INVALID
};

enum class Base
{
  DECIMAL = 10,
  OCTAL = 8
};

struct Instruction
{
  Button button = Button::INVALID;
  std::optional<int> paramA = std::nullopt;
  std::optional<int> paramB = std::nullopt;
  std::string to_string() 
  {
    std::string str = "[";
    switch(button) {
      case Button::APPEND:
        str += std::to_string(paramA.value());
        break;
      case Button::BACKSPACE:
        str += "bksp";
        break;
      case Button::DIVIDE:
        str += "/";
        str += std::to_string(paramA.value());
        break;
      case Button::MULTIPLY:
        str += "*";
        str += std::to_string(paramA.value());
        break;
      case Button::OCTAL:
        str += "oct";
        break;
      case Button::REPLACE:
        str += std::to_string(paramA.value());
        str += "->";
        str += std::to_string(paramB.value());
        break;
      case Button::INVALID:
        break;
    }
    str += "]";
    return str;
  }
  auto operator<=>(const Instruction&) const = default;
};

Instruction parse(const std::string in)
{
  Instruction instr;
  instr.button = Button::INVALID;

  std::regex append_pattern(R"(\[(\d*)\])");
  std::regex backspace_pattern(R"(\[bksp\])");
  std::regex divide_pattern(R"(\[\/(\d*)\])");
  std::regex multiply_pattern(R"(\[\*(\d*)\])");
  std::regex octal_pattern(R"(\[oct\])");
  std::regex replace_pattern(R"(\[(\d*)->(\d*)\])");
  std::smatch matches;

  if(std::regex_match(in, matches, append_pattern)) {
    instr.button = Button::APPEND;
    instr.paramA = std::stoi(matches[1].str());
  }
  if(std::regex_match(in, matches, backspace_pattern)) {
    instr.button = Button::BACKSPACE;
  }
  if(std::regex_match(in, matches, divide_pattern)) {
    instr.button = Button::DIVIDE;
    instr.paramA = std::stoi(matches[1].str());
  }
  if(std::regex_match(in, matches, multiply_pattern)) {
    instr.button = Button::MULTIPLY;
    instr.paramA = std::stoi(matches[1].str());
  }
  if(std::regex_match(in, matches, octal_pattern)) {
    instr.button = Button::OCTAL;
  }
  if(std::regex_match(in, matches, replace_pattern)) {
    instr.button = Button::REPLACE;
    instr.paramA = std::stoi(matches[1].str());
    instr.paramB = std::stoi(matches[2].str());
  }

  return instr;
}

class Microwave
{
  public:
  int getValue()
  {
    return value;
  }

  void print()
  {
    if(base == Base::DECIMAL) {
      std::cout << std::dec << value << std::endl;
    } else if(base == Base::OCTAL) {
      std::cout << std::oct << value << std::endl;
    }
  }

  void process(Instruction instr)
  {
    const auto& btn = instr.button;
    const auto& a = instr.paramA;
    const auto& b = instr.paramB;
    switch(btn) {
      case Button::APPEND:
        if(a.has_value()) {
          append(a.value());
        }
        break;
      case Button::BACKSPACE:
        backspace();
        break;
      case Button::DIVIDE:
        if(a.has_value()) {
          divide(a.value());
        }
        break;
      case Button::MULTIPLY:
        if(a.has_value()) {
          multiply(a.value());
        }
        break;
      case Button::OCTAL:
        octal();
        break;
      case Button::REPLACE:
        if(a.has_value() && b.has_value()) {
          replace(a.value(), b.value());
        }
        break;
      default: return;
    }
  }

  void append(const int a) 
  {
    if(value == 0) {
      value = a;
    } else {
      auto current = std::to_string(value);
      current += std::to_string(a);
      value = std::stoi(current);
    }
  }

  void backspace()
  {
    auto current = std::to_string(value);
    if(current.length() == 1) {
      value = 0; 
    } else {
      current.pop_back();
      value = std::stoi(current);
    } 
  } 

  void divide(const int a)
  {
    value /= a;
  }

  void multiply(const int a)
  {
    value *= a;
  }

  void octal()
  {
    base = Base::OCTAL; 
    value = std::stoi(std::format("{:o}", value));
  }

  void replace(const int a, const int b)
  {
    auto current = std::to_string(value);
    const char from = '0' + a;
    const char to = '0' + b;
    std::replace(current.begin(), current.end(), from, to);
    value = std::stoi(current);
  }
  private:
  int value = 0;
  Base base = Base::DECIMAL;
};

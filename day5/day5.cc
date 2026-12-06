#include <iostream>
#include <string_view>
#include <ranges>
#include <vector>
#include <set>

#include "input.h"
#include "microwave.h"

int main()
{
  auto input = INPUT[0];
  std::vector<std::string> buttons;
  for(const auto button : std::views::split(INPUT[0], ' ')) {
    buttons.emplace_back(button.begin(), button.end());
  }

  std::set<std::vector<Instruction>> instruction_perms;

  for(size_t j = 0; j < buttons.size(); j++) {
    instruction_perms.insert({parse(buttons[j])});

    for(size_t k = 0; k < buttons.size(); k++) {
      instruction_perms.insert({parse(buttons[j]), parse(buttons[k])});

      for(size_t l = 0; l < buttons.size(); l++) {
        instruction_perms.insert({parse(buttons[j]), parse(buttons[k]), parse(buttons[l])});

      }
    }
  }

  int total = 0;
  std::set<int> numbers;
  for(const auto& set : instruction_perms) {
    Microwave m;
    std::string log;
    for(auto instr : set) {
      log += instr.to_string();
      m.process(instr);
    }
    auto v = m.getValue(); 
    if(!numbers.contains(v)) {
      if(v > 0) {
        std::cout << v << ": " << log << std::endl;
        numbers.insert(v);
        total += v;
      }
    }
  }
  
  std::cout << "ans1 = " << total << std::endl;
  return 0;
}

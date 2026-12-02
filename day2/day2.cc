#include <algorithm>
#include <ranges>
#include <iostream>
#include <span>
#include <vector>

#include "input.h"
#include "lut.h"

namespace
{
  const std::string waypoints = "roygbv";

  size_t travel(const std::string program)
  {
    return std::ranges::fold_left(
        program | std::views::pairwise, 
        LookupTable::get({waypoints[0], program[0]}),
        [](size_t acc, auto pair) {
          return acc + LookupTable::get(pair);
        }
    );
  }

  std::string rearrange(const std::string old_program)
  {
    std::string new_program;
    new_program.reserve(old_program.size());

    for(auto i = waypoints.length() - 1; i > 0; i--) {
      new_program += std::string(std::ranges::count(old_program, waypoints[i]), waypoints[i]);
    }

    auto count_initial = std::ranges::count(old_program, waypoints[0]);
    new_program.insert(0, count_initial, waypoints[0]);

    return new_program;
  }
}

int main()
{
  std::cout << "ans1 = " << travel({INPUT}) << std::endl;
  std::cout << "ans2 = " << travel(rearrange({INPUT})) << std::endl;

  return 0;
}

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
}

int main()
{
  std::cout << "part 1 ans = " << travel({INPUT}) << std::endl;

  return 0;
}

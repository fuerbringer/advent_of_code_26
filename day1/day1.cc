#include <algorithm>
#include <format>
#include <iostream>
#include <numeric>
#include <span>
#include <unordered_map>
#include <vector>

#include "input.h"

namespace
{
  // for sorting by 16 most significant bits 
  int32_t pack(std::pair<int16_t, int16_t> input_and_count)
  {
    /*     |        32 bit        |
     *     |  16 bit  |  16 bit   |
     *     |  input   |  count    |
     */
    return (input_and_count.second << 16 | input_and_count.first);
  }

  int32_t unpack_input(int32_t packed) { return packed & 0xFFFF; }
  int32_t unpack_count(int32_t packed) { return packed >> 16; }
}

int main()
{
  std::unordered_map<int16_t, int16_t> counts;
  std::for_each(INPUT, INPUT + INPUT_LENGTH, [&counts](const auto i) { counts[i]++; });

  std::vector<int32_t> packed(counts.size());
  std::transform(counts.begin(), counts.end(), packed.begin(), pack);
  std::sort(packed.begin(), packed.end(), std::greater<int32_t>());

  const auto first3 = std::span(packed).first(3);
  const auto last3 = std::span(packed).last(3);
  const int32_t ans1 = std::accumulate(first3.begin(), first3.end(), 1, [](auto a, auto b) { return a * unpack_input(b); });
  const int32_t ans2 = std::accumulate(last3.begin(), last3.end(), 1, [](auto a, auto b) { return a * unpack_input(b); });

  for(auto v : first3) {
    std::cout << std::format("{} {}", unpack_input(v), unpack_count(v)) << std::endl;
  }
  std::cout << std::format("ans1 = {}", ans1) << std::endl;

  for(auto v : last3) {
    std::cout << std::format("{} {}", unpack_input(v), unpack_count(v)) << std::endl;
  }
  std::cout << std::format("ans2 = {}", ans2) << std::endl;

  return 0;
}

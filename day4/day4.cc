#include <iostream>
#include <numeric>

#include "input.h"

size_t solve(const std::string& barcode)
{
  const size_t len = barcode.length();
  for(size_t l = 1; l < len; ++l) {
    std::string temp(l, '?');
    bool mismatch = false;
    for(size_t i = 0; i < len && !mismatch; ++i) {
      auto& p = temp[i % l];

      if(p == '?') {
        p = barcode[i];
      } else if(barcode[i] != '?') {
        mismatch = (p != barcode[i]);
      }
    }
    if(!mismatch)
      return l;
  }
  return len;
}

int main()
{
  size_t total = std::accumulate(INPUT.begin(), INPUT.end(), 0u, [](size_t acc, const std::string& barcode){ return acc + solve(barcode); });
  std::cout << "ans1 = "<< total << std::endl;
  return 0;
}

#pragma once
#include <bitset>
#include <cstdint>
#include <array>
#include <string>

using StringMatrix = std::vector<std::string>;

/**
 * The idea: turn the 2d string array into a bitset 
 * because bit operations are faster and can be done in parallel
 * and reduces memory drastically.
 */
class BitMatrix
{
  public:
    BitMatrix(const StringMatrix& source)
    {
      populate(source);
    }

    size_t getSquareCount()
    {
      size_t sum = 0;
      for(auto y = 0u; y < rows.size(); y++)
      {
        for(auto x = y + 1; x < rows.size(); x++)
        {
          const auto h = x - y;
          const auto& a = rows[y];
          const auto& b = rows[x];
          const auto common = a & b; ///< filter for rectangles
          const auto squarePairs = common & (common >> h); ///< filter for squares
          // since w=h the popcount is already the square count:
          sum += squarePairs.count();
        }
      }
      return sum;
    }

  private:
    void populate(const StringMatrix& source)
    {
      for(auto y = 0u; y < source.size(); y++) {
        for(auto x = 0u; x < source[y].size(); x++) {
          if(source[y][x] == TRUE_BIT) {
            rows[y].set(COL_COUNT - 1 - x);
          }
        }
      }
    }

    const char TRUE_BIT = '#';
    static constexpr size_t ROW_COUNT = 150;
    static constexpr size_t COL_COUNT = 150;

    std::array<std::bitset<COL_COUNT>, ROW_COUNT> rows;
}; // class BitMatrix

#include <iostream>
#include "input.h"
#include "bitmatrix.h"

int main()
{
  BitMatrix b(INPUT);
  std::cout << "ans1 = " << b.getSquareCount() << std::endl;

  return 0;
}

#include "linear_algebra.h"
#include <iostream>

int main(int argc, char **argv) {
  LA::Matrix<int> a(3, 3);
  LA::Matrix<int> b(3, 3);
  LA::Matrix<int> c = a + b;
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      std::cout << c[i][j] << " ";
  std::cout << "hello world!" << std::endl;
  return 0;
  return 0;
}

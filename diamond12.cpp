// Read and verify the ten-vertex demands in diamond12.txt.
#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
#include <iostream>
#include <string>

bool checkCase(const std::string &key) {
  if (key.size() != 7 || (key[0] != '0' && key[0] != '1') ||
      key.find_first_not_of("012345678") != std::string::npos)
    return false;
  Board h(10);
  for (int i = 1; i < 10; i++)
    for (int j = 0; j < i; j++)
      h.flip(i, j);
  for (int i = 1; i < 4; i++)
    for (int j = 0; j < i; j++)
      h.flip(i, j);
  if (key[0] == '1')
    h.flip(2, 4);
  else
    h.flip(4, 5);
  int need[] = {0, 0, 2, 2, 3, 3, 3, 3, 3, 3};
  for (int i = 4; i < 10; i++) {
    int v = key[i - 3] - '0';
    for (int j : {1, 0}) {
      int c = v % 3;
      v /= 3;
      if (c)
        h.flip(j, i);
      if (c == 2)
        --need[i];
    }
  }
  for (int j = 0; j < 2; j++) {
    int deg = countBits(h.a[j]);
    if (deg % 2)
      return false;
    need[j] = deg / 2;
  }
  for (int i = 0; i < 10; i++)
    h.s[i] = countBits(h.a[i]) - 2 * need[i];
  return h.fixed();
}
int main() {
  std::string k;
  int n = 0;
  while (std::getline(std::cin, k)) {
    if (!checkCase(k)) {
      std::cerr << "Rejected " << k << '\n';
      return 1;
    }
    ++n;
  }
  if (!std::cin.eof() || !n)
    return 1;
  std::cout << "Verified " << n << " tasks, " << fixedResponses
            << " red moves, " << fixedMisses << " misses" << '\n';
}

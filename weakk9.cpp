// K9 with triangle 012 unavailable. Alice starts. Bob needs
// two blue edges each at 0,1 and three at every other vertex.
#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main

int main() {
  Board h(9);
  for (int i = 3; i < 9; ++i)
    for (int j = 0; j < i; ++j)
      h.flip(i, j);
  for (int i = 0; i < 9; ++i) {
    int demand = i < 2 ? 2 : 3;
    h.s[i] = countBits(h.a[i]) - 2 * demand;
  }
  assert(h.fixed());
  printf("verified %lld replies %lld misses\n", fixedResponses, fixedMisses);
}

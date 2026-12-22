// 04/56 in fourlinks.md with 56 withdrawn and the two links split.
#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main

int main() {
  Board h(10);
  for (int i = 1; i < 10; ++i)
    for (int j = 0; j < i; ++j)
      h.flip(i, j);
  for (int e : {1, 2, 12, 4, 34})
    h.flip(e / 10, e % 10);
  for (int i = 0; i < 10; ++i) {
    int demand = i == 0 ? 2 : i == 3 ? 4 : 3;
    h.s[i] = countBits(h.a[i]) - 2 * demand;
  }
  assert(h.fixed());
  printf("verified %lld replies %lld misses\n", fixedResponses, fixedMisses);
}

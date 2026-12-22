// K9 minus 012, plus two links. Alice plays first.
#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main

int main() {
  Board h(10);
  for (int i = 3; i < 9; ++i)
    for (int j = 0; j < i; ++j)
      h.flip(i, j);
  h.flip(9, 1);
  h.flip(9, 2);
  for (int i = 0; i < 10; ++i) {
    int need = i == 9 ? 1 : (i == 0 ? 2 : 3);
    h.s[i] = countBits(h.a[i]) - 2 * need;
  }
  assert(h.fixed());
  printf("verified %lld replies %lld misses\n", fixedResponses, fixedMisses);
}

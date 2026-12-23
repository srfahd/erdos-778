// Check the remaining nine after three leaves are set aside.
#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main

int main() {
  int count = 0;
  // Leaves 0,1,2 started negative, 3..8 positive. Edge 23 is red.
  // Either delete one additional edge, or increase one demand.
  for (int y = 0; y < 9; ++y)
    for (int x = 0; x <= y; ++x) {
      if ((x == 2 && y == 3) || (x == y && x == 3))
        continue;
      Board h(9);
      for (int i = 0; i < 9; ++i)
        for (int j = 0; j < i; ++j)
          if (!(j == 2 && i == 3) && !(j == x && i == y))
            h.flip(i, j);
      for (int i = 0; i < 9; ++i) {
        int need = (i < 3 ? 2 : 3) + (x == y && i == x);
        h.s[i] = countBits(h.a[i]) - 2 * need;
        assert(!h.single(i));
      }
      assert(h.fixed());
      ++count;
    }
  assert(count == 43);
  printf("%d %lld %lld\n", count, fixedResponses, fixedMisses);
}

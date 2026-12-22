// Withdraw 23 and take 07 into the six-move game.
// Consecutive labels 2 and 3 stand for two unused ordinary vertices.
#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main

int main() {
  for (int k : {4, 5}) {
    Board h(10);
    for (int i = 0; i < 10; ++i)
      for (int j = 0; j < i; ++j)
        h.flip(i, j);
    for (int e : {1, k, 7, 14, 45})
      h.flip(e / 10, e % 10);
    for (int i = 0; i < 10; ++i)
      h.s[i] = countBits(h.a[i]) - 6;
    bool ok = h.fixed();
    printf("A0%d %s cumulative replies %lld cache misses %lld\n", k,
           ok ? "verified" : "unclear", fixedResponses, fixedMisses);
    fflush(stdout);
    if (!ok)
      return 1;
  }
  return 0;
}

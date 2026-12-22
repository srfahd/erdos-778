#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
int main() {
  for (int red : {12, 1}) {
    Board h(9);
    for (int i = 1; i < 9; i++)
      for (int j = 0; j < i; j++)
        h.flip(i, j);
    h.flip(red / 10, red % 10);
    for (int i = 0; i < 9; i++)
      h.s[i] = countBits(h.a[i]) - 6 + 2 * (i == 0);
    bool ok = h.fixed();
    printf("%02d %s %lld %lld\n", red, ok ? "verified" : "unclear",
           fixedResponses, fixedMisses);
    fflush(stdout);
    if (!ok)
      return 1;
  }
}

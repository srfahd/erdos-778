// Verify the nine leaves after a spoke interruption.
#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
int main() {
  for (int high : {0, 1}) {
    Board h(9);
    for (int i = 1; i < 9; i++)
      for (int j = 0; j < i; j++)
        h.flip(i, j);
    if (!high)
      h.flip(1, 2);
    for (int i = 0; i < 9; i++)
      h.s[i] = countBits(h.a[i]) - 6 - 2 * (high && i == 0);
    bool ok = h.fixed();
    printf("%d %s %lld %lld\n", high, ok ? "verified" : "unclear",
           fixedResponses, fixedMisses);
    if (!ok)
      return 1;
  }
}

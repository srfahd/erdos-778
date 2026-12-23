#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
int main() {
  for (int k : {2, 1}) {
    Board h(10);
    for (int i = 1; i < 10; i++)
      for (int j = 0; j < i; j++)
        h.flip(i, j);
    for (int e : {1, 2, 12, 13, 23, 34})
      h.flip(e / 10, e % 10);
    h.flip(k == 1 ? 0 : 2, 4);
    for (int i = 0; i < 10; i++)
      h.s[i] = countBits(h.a[i]) - 6 + 2 * (i == 0 || i == 2);
    bool ok = h.fixed();
    printf("E%d %s %lld %lld\n", k, ok ? "verified" : "unclear", fixedResponses,
           fixedMisses);
    fflush(stdout);
    if (!ok) return 1;
  }
}

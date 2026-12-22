#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
int main() {
  Board h(10);
  for (int i = 3; i < 9; i++)
    for (int j = 0; j < i; j++)
      h.flip(i, j);
  for (int i = 0; i < 3; i++)
    h.flip(i, 9);
  for (int i = 0; i < 10; i++)
    h.s[i] = countBits(h.a[i]) - 2 * (i == 9 ? 1 : 3);
  bool ok = h.fixed();
  printf("A04 reduced graph %s replies %lld cache misses %lld\n",
         ok ? "verified" : "unclear", fixedResponses, fixedMisses);
  return ok ? 0 : 1;
}

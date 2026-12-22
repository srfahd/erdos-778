// 13/2X 23/45 after the 18/2B change. Use one extra split at 1.
#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
int main() {
  Board h(10);
  for (int i = 4; i < 10; i++)
    for (int j = 0; j < i; j++)
      h.flip(i, j);
  h.flip(1, 4);
  for (int i = 0; i < 10; i++) {
    int need = i == 1 || i == 2 ? 2 : 3;
    h.s[i] = countBits(h.a[i]) - 2 * need;
  }
  assert(h.fixed());
  printf("verified %lld replies %lld misses\n", fixedResponses, fixedMisses);
}

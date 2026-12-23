#define ELEVEN_BOUND
#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
int main() {
  Board h(11);
  for (int i = 4; i < 10; i++)
    for (int j = 0; j < i; j++)
      h.flip(i, j);
  h.flip(10, 0);
  h.flip(10, 4);
  h.flip(1, 5);
  for (int i = 0; i < 11; i++) {
    int need = i == 10 ? 1 : (i == 1 || i == 5 ? 2 : 3);
    h.s[i] = countBits(h.a[i]) - 2 * need;
  }
  bool result = h.fixed();
  printf("%d %lld %lld\n", int(result), fixedResponses, fixedMisses);
  assert(result);
}

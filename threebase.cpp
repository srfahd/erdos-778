// Two holes on the nine leaves, then a repeated contact with three spokes.
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main

int main() {
  // Vertex 0 needs two blue edges, every other vertex three.
  for (int e : {0x01, 0x06, 0x12, 0x07}) {
    Board b(9);
    for (int i = 0; i < 9; ++i) {
      b.s[i] = i ? 2 : 4;
      for (int j = 0; j < i; ++j)
        b.flip(i, j);
    }
    b.play(e == 0x07 ? 0 : 6, e == 0x07 ? 1 : 7, -1);
    b.play(e >> 4, e & 15, -1);
    assert(b.fixed());
    printf("%02x %lld replies %lld misses\n", e, fixedResponses, fixedMisses);
    fflush(stdout);
  }
  // 0 is the surviving negative, 1 the repeated endpoint.
  // 6,7 are the two initial positives. The center is 9.
  Board b(10);
  for (int i = 0; i < 9; ++i) {
    for (int j = 0; j < i; ++j)
      b.flip(i, j);
    if (2 <= i && i <= 4)
      b.flip(i, 9);
  }
  for (int i = 0; i < 10; ++i) {
    int demand = i == 0 || i == 9 ? 1 : i == 1 ? 4 : i == 6 ? 2 : 3;
    b.s[i] = countBits(b.a[i]) - 2 * demand;
  }
  b.play(6, 7, -1);
  assert(b.fixed());
  printf("repeated %lld replies %lld misses\n", fixedResponses, fixedMisses);
}

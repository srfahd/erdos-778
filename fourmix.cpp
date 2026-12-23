// The mixed interruption. Nine leaves and their three free spokes.
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main

int main() {
  int n = 0;
  for (int extra : {0x34,0x35,0x38,0x39,0x45,0x49,0x56,0x58,0x59,0x89,0x9a,0x5c,
                    3,4,5,9}) {
    Board b(10); // label i gets index i-3
    for (int i = 3; i <= 11; ++i) {
      for (int j = 3; j < i; ++j) b.flip(i-3,j-3);
      if (5 <= i && i <= 7) b.flip(i-3,9);
    }
    for (int i = 3; i <= 12; ++i) {
      int goal = i == 12 ? 1 : i <= 4 ? 2 : 3;
      if (extra == i) ++goal;
      b.s[i-3] = countBits(b.a[i-3]) - 2*goal;
    }
    b.play(1,5,-1); // red 48
    if (extra >= 16) b.play(extra/16-3,extra%16-3,-1);
    assert(b.fixed());
    ++n;
    printf("%d %x %lld %lld\n",n,extra,fixedResponses,fixedMisses);
    fflush(stdout);
  }
}

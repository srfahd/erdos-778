// On a mixed interruption with the last spoke conceded, test
// protection against every fixed list of seven candidate witnesses.
#define DIRECT15
#define main unused_fixed_main
#include "replay15.cpp"
#undef main

int main() {
  int count = 0;
  for (int mask = 1; mask < 4096; ++mask) if (countBits(mask) == 7) {
    // Leaf 5 is initially negative, leaf 6 initially positive.
    // 56 is the mixed red edge. All spoke scores have been charged.
    Board a(7);
    int w[7], n = 0;
    for (int i = 0; i < 12; ++i)
      if (mask >> i & 1) w[n++] = i;
    for (int i = 0; i < 7; ++i) {
      int v = w[i];
      int d = (v < 6 ? -1 : 1) + (v == 5 || v == 6);
      a.s[i] = 2 + d;
      for (int j = 0; j < i; ++j)
        if (!(v == 6 && w[j] == 5)) a.flip(i, j);
    }
    for (int i = 0; i < 7; ++i) {
      int all = 11 - (w[i] == 5 || w[i] == 6);
      int singles = all - countBits(a.a[i]);
      assert(a.single(i) == bool(singles % 2));
    }
    if (!a.fixed()) {
      printf("failed %d\n",mask);
      return 1;
    }
    ++count;
  }
  printf("verified %d choices %lld replies %zu states\n",
         count, fixedResponses, solved.size());
}

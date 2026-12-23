#ifdef NDEBUG
#error Assertions required
#endif
#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"

int main() {
  int v[] = {0, 1, 2, 4, 6, 7, 8, 9, 10};
  for (int u : {1, 2, 3, 7, 8}) {
    Board x(11);
    for (int i = 0; i < 11; ++i)
      x.a[i] = 2047 ^ (1 << i);
    for (int i = 1; i <= 6; ++i)
      x.play(0, i, i <= 2 ? 1 : -1);
    x.s[0] = 2;
    x.play(1, 2, 1);
    x.play(1, 7, 1);
    x.play(5, 6, -1);
    x.play(3, 5, 1);
    x.play(4, 6, -1);
    x.play(u, 6, 1);
    if (u == 1)
      x.play(1, 4, -1);
    else
      x.play(u == 3 ? 2 : 1, 6, -1);
    assert(!x.freeMove(3, 5));
    Board y(9);
    int upper = x.s[3] + x.s[5], moves = 0;
    for (int i = 0; i < 9; ++i) {
      y.s[i] = x.s[v[i]];
      for (int j = 0; j < i; ++j)
        if (x.freeMove(v[i], v[j])) {
          y.flip(i, j);
          ++moves;
        }
    }
    for (int i = 0; i < 9; ++i) {
      bool single = x.freeMove(3, v[i]) != x.freeMove(5, v[i]);
      assert(single == (u != 3 && v[i] == 6));
      assert(y.single(i) == single);
      upper += single;
      moves += single;
    }
    assert(upper == 0 && moves == 28);
    assert(solve(y));
    printf("At %d, entries %zu calls %lld fixed replies %lld\n", u, seen.size(),
           trials, fixedResponses);
    fflush(stdout);
  }
  return 0;
}

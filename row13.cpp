#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <string>

Board start(string s) {
  Board x(11);
  for (int i = 0; i < 11; ++i)
    x.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 6; ++i)
    x.play(0, i, i <= 2 ? 1 : -1);
  x.s[0] = 2;
  x.play(1, 2, 1);
  for (int i = 0; i < int(s.size()); i += 2)
    x.play(s[i] - '0', s[i + 1] - '0', i % 4 ? -1 : 1);
  return x;
}

bool direct(Board y) {
  Option replies[Board::maxMoves];
  int m = choices(y, replies, true);
  for (int i = 0; i < m; ++i) {
    Board z = y;
    z.play(replies[i].i, replies[i].j, -1);
    if (goal(z, 4))
      return true;
  }
  return false;
}

int main() {
  int before = 0, after = 0, transfers = 0;
  Board x = start("17561316");
  Board z = start("17561516");
  for (int i = 0; i < 11; ++i)
    for (int j = 0; j < i; ++j)
      if (x.freeMove(i, j)) {
        Board b = x;
        b.play(i, j, 1);
        if (i != 6 && j != 6) {
          assert(direct(b));
          ++before;
          continue;
        }
        int u = i + j - 6;
        if (u == 3) {
          b.play(4, 6, -1);
          for (int r = 0; r < 11; ++r)
            for (int s = 0; s < r; ++s)
              if (b.freeMove(r, s)) {
                Board y = b;
                y.play(r, s, 1);
                assert(direct(y));
                ++after;
              }
          continue;
        }
        assert(u == 2 || u == 4 || u >= 7);
        b.play(3, 6, -1);
        int p[] = {0, 1, 2, 5, 4, 3, 6, 7, 8, 9, 10};
        if (u == 4)
          swap(p[4], p[5]);
        Board y = z;
        y.play(u == 4 ? 3 : u, 6, 1);
        y.play(u == 4 ? 4 : 3, 6, -1);
        for (int r = 0; r < 11; ++r) {
          assert(b.s[r] == y.s[p[r]]);
          for (int s = 0; s <= r; ++s)
            assert(b.freeMove(r, s) == y.freeMove(p[r], p[s]));
        }
        ++transfers;
      }
  assert(before == 37 && after == 42 && transfers == 6);
  printf("Direct %d and %d, transfers %d, fixed replies %lld\n", before, after,
         transfers, fixedResponses);
}

#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"

// Optional rejection only. Never accept a position using this test.

bool reject213(Board b) {
  for (int t : {4, 6}) {
    Board a = b;
    bool ok = true;
    for (int j = 0; j < a.n; ++j) {
      a.s[j] += t - 2;
      if (a.s[j] < 0)
        ok = false;
    }
    if (!ok)
      continue;
    for (int i = 0; i < a.n; ++i) {
      if (b.s[i] >= t) {
        Board h = a;
        h.s[i] -= 2 * t - 2;
        if (h.fixed())
          return true;
      }
      for (int j = 0; j < i; ++j) {
        int slack = b.s[i] + b.s[j] - 2 * t + 2 - 2 * b.freeMove(i, j);
        if (slack < 0)
          continue;
        Board h = a;
        h.s[i] = slack;
        if (h.freeMove(i, j))
          h.flip(i, j);
        for (int u = 0; u < h.n; ++u)
          if (h.a[j] >> u & 1)
            h.flip(i, u);
        h.forget(j);
        if (h.fixed())
          return true;
      }
    }
  }
  return false;
}

static_assert(sizeof(size_t) == 8);
constexpr int Bits = 24;
static Key fixed_open[1 << Bits];
long long misses;

bool verify213(const Board &b, bool quick = false) {
  ++trials;
  Key k = b.key(true);
  auto &slot = fixed_open[Hash{}(k) >> (64 - Bits)];
  bool hit = slot / 4 == k;
  if (hit && (slot % 4 != NeedPlay || quick))
    return slot % 4 == Passed;
  if (!hit) {
    ++misses;
    int lo = 30, hi = -30;
    for (int i = 0; i < b.n; i++) {
      int upper = b.s[i] + countBits(b.a[i]) + b.single(i);
      lo = min(lo, upper);
      hi = max(hi, upper);
    }
    if (hi + lo <= 0 || goal(b, 4) || goal(b, 2)) {
      slot = 4 * k + Passed;
      return true;
    }
    slot = 4 * k + NeedPlay;
  }
  if (quick)
    return false;
  Option rs[Board::maxMoves], bs[Board::maxMoves];
  int n = choices(b, rs, false);
  for (int i = 0; i < n; i++) {
    Board x = b;
    x.play(rs[i].i, rs[i].j, 1);
    if (reject213(x)) {
      slot = 4 * k + Unknown;
      return false;
    }
  }
  if (!n)
    return false;
  for (int i = 0; i < n; i++) {
    Board x = b;
    x.play(rs[i].i, rs[i].j, 1);
    int m = choices(x, bs, true);
    bool ok = false;
    for (int pass = 0; pass < 2 && !ok; pass++)
      for (int j = 0; j < m && !ok; j++) {
        Board y = x;
        y.play(bs[j].i, bs[j].j, -1);
        ok = verify213(y, pass == 0);
      }
    if (!ok) {
      slot = 4 * k + Unknown;
      return false;
    }
  }
  slot = 4 * k + Passed;
  return true;
}

int main() {
  int v[] = {0, 1, 2, 3, 5, 7, 8, 9, 10};
  for (int u : {2, 7}) {
    Board x(11);
    for (int i = 0; i < 11; ++i)
      x.a[i] = 2047 ^ (1 << i);
    for (int i = 1; i <= 6; ++i)
      x.play(0, i, i <= 2 ? 1 : -1);
    x.s[0] = 2;
    x.play(1, 2, 1);
    x.play(1, 7, 1);
    x.play(5, 6, -1);
    x.play(5, u, 1);
    x.play(3, 6, -1);
    x.play(4, 6, 1);
    x.play(u == 2 ? 2 : 1, 3, -1);
    assert(!x.freeMove(4, 6) && x.s[4] == 0 && x.s[6] == -2);
    Board y(9);
    int moves = 0;
    for (int i = 0; i < 9; ++i) {
      y.s[i] = x.s[v[i]];
      for (int j = 0; j < i; ++j)
        if (x.freeMove(v[i], v[j])) {
          y.flip(i, j);
          ++moves;
        }
    }
    for (int i = 0; i < 9; ++i) {
      bool single = v[i] == 3 || v[i] == 5;
      assert(x.freeMove(4, v[i]) == (v[i] != 0));
      assert(x.freeMove(6, v[i]) == (v[i] != 0 && !single));
      assert(y.single(i) == single);
      moves += single;
    }
    assert(moves == 30);
    assert(verify213(y));
    printf("At %d, misses %lld calls %lld fixed replies %lld\n", u, misses,
           trials, fixedResponses);
    fflush(stdout);
  }
  return 0;
}

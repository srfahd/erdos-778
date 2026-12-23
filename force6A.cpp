#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <sstream>
#include <string>

int label(char c) {
  assert(('0' <= c && c <= '9') || c == 'A');
  return c == 'A' ? 10 : c - '0';
}
bool close256(const Board &x) {
  Option replies[Board::maxMoves];
  int m = choices(x, replies, true);
  for (int j = 0; j < m; ++j) {
    Board y = x;
    y.play(replies[j].i, replies[j].j, -1);
    if (goal(y, 4))
      return true;
  }
  return false;
}
Board after256(string history) {
  Board b(11);
  for (int i = 0; i < 11; ++i)
    b.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 6; ++i)
    b.play(0, i, i <= 2 ? 1 : -1);
  b.s[0] = 2;
  b.play(1, 2, 1);
  b.play(9, 10, 1);
  b.play(5, 6, -1);
  assert(history.size() % 4 == 0);
  for (int i = 0; i < history.size(); i += 2)
    b.play(label(history[i]), label(history[i + 1]), i % 4 == 0 ? 1 : -1);
  return b;
}

// Remove the pair 1,2. Use blue minus red on the remaining nine.
Board reduce(const Board &x) {
  int p[] = {0, 3, 4, 5, 6, 7, 8, 9, 10};
  assert(!x.freeMove(1, 2));
  int floor = x.s[1] + x.s[2];
  Board b(9);
  for (int i = 0; i < 9; i++) {
    int w = p[i];
    assert(!x.single(w));
    floor -= x.freeMove(1, w) != x.freeMove(2, w);
    b.s[i] = -x.s[w];
    for (int j = 0; j < i; j++)
      if (x.freeMove(w, p[j]))
        b.flip(i, j);
  }
  for (int i = 0; i < 9; i++)
    assert(b.single(i) == (x.freeMove(1, p[i]) != x.freeMove(2, p[i])));
  assert(floor >= 2);
  return b;
}

bool strict(const Board &b) {
  for (int t : {4, 6})
    for (int i = 0; i < b.n; i++) {
      if (b.s[i] > -t)
        continue;
      Board h = b;
      for (int j = 0; j < b.n; j++)
        h.s[j] = (j == i ? -t : t - 2) - b.s[j];
      if (h.fixed())
        return true;
    }
  return false;
}

// Bob next. Every successful return certifies a win for Alice.
bool force(const Board &b, bool quick = false) {
  ++trials;
  Key k = b.key(true);
  auto it = seen.find(k);
  if (it != seen.end() && (it->second != NeedPlay || quick))
    return it->second == Passed;
  if (it == seen.end()) {
    if (strict(b)) {
      seen[k] = Passed;
      return true;
    }
    seen[k] = NeedPlay;
  }
  if (quick)
    return false;
  Option blue[Board::maxMoves], red[Board::maxMoves];
  int n = choices(b, blue, false);
  assert(n > 0);
  for (int i = 0; i < n; i++) {
    Board x = b;
    x.play(blue[i].i, blue[i].j, 1);
    int m = choices(x, red, true);
    bool ok = false;
    if (!m) {
      auto a = minmax_element(x.s, x.s + x.n);
      ok = *a.first + *a.second <= -2;
    }
    for (int pass = 0; pass < 2 && !ok; pass++)
      for (int j = 0; j < m && !ok; j++) {
        Board y = x;
        y.play(red[j].i, red[j].j, -1);
        ok = force(y, !pass);
      }
    if (!ok) {
      seen[k] = Unknown;
      return false;
    }
  }
  seen[k] = Passed;
  return true;
}

int main() {
  Board b = after256("5736463538494A393A59");
  b.play(5, 10, 1);
  int red = 0, blue = 0;
  for (int i = 0; i < 11; i++)
    for (int j = i + 1; j < 11; j++) {
      if (!b.freeMove(i, j))
        continue;
      Board x = b;
      x.play(i, j, -1);
      if (i == 6 && j == 10) {
        assert(x.freeMove(6, 9));
        for (int u = 0; u < 11; u++)
          for (int v = u + 1; v < 11; v++) {
            if (!x.freeMove(u, v) || (u == 6 && v == 9))
              continue;
            Board y = x;
            y.play(u, v, 1);
            assert(close256(y));
            ++blue;
          }
      } else {
        x.play(6, 10, 1);
        assert(force(reduce(x)));
        ++red;
      }
    }
  assert(red == 34 && blue == 33);
  printf("red %d blue %d entries %zu calls %lld fixed %lld\n", red, blue,
         seen.size(), trials, fixedResponses);

  seen.clear();
  trials = 0;
  b.play(6, 10, -1);
  b.play(6, 9, 1);
  b.play(0, 10, -1);
  assert(b.s[6] == -2 && b.s[10] == 2);
  assert(b.a[6] == b.a[10] && b.a[6] == 390);
  int p[] = {0, 1, 2, 3, 4, 5, 7, 8, 9};
  Board r(9);
  for (int i = 0; i < 9; i++) {
    r.s[i] = b.s[p[i]];
    for (int j = 0; j < i; j++)
      if (b.freeMove(p[i], p[j]))
        r.flip(i, j);
    assert(!b.single(p[i]));
  }
  for (int i = 0; i < 9; i++)
    assert(!r.single(i));
  assert(solve(r));
  printf("last entries %zu calls %lld cumulative fixed %lld\n", seen.size(),
         trials, fixedResponses);
}

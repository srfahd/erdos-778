#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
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
Board project(const Board &x, int u, int v) {
  assert((x.n == 11 || x.n == 9) && u != v);
  assert(!x.single(u) && !x.single(v) && !x.freeMove(u, v));
  int p[9], n = 0, upper = x.s[u] + x.s[v] + 2 * x.freeMove(u, v);
  for (int i = 0; i < x.n; i++) {
    if (i != u && i != v)
      p[n++] = i;
  }
  assert(n == x.n - 2);
  Board b(n);
  for (int i = 0; i < n; i++) {
    b.s[i] = x.s[p[i]];
    for (int j = 0; j < i; j++)
      if (x.freeMove(p[i], p[j]))
        b.flip(i, j);
    upper += (x.freeMove(p[i], u) != x.freeMove(p[i], v));
  }
  for (int i = 0; i < n; i++)
    assert(int(b.single(i)) == int(x.single(p[i])) + int(x.freeMove(p[i], u) !=
                                                         x.freeMove(p[i], v)));
  assert(upper <= 0);
  return b;
}

// Optional rejection only. Test if Alice can commit to one or two high
// scores and a strict floor. The reader never accepts an exit on this basis.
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

bool verify213(const Board &b, bool quick = false) {
  ++trials;
  Key k = b.key(true);
  auto it = seen.find(k);
  if (it != seen.end() && (it->second != NeedPlay || quick))
    return it->second == Passed;
  if (it == seen.end()) {
    int lo = 30, hi = -30;
    for (int i = 0; i < b.n; i++) {
      int upper = b.s[i] + countBits(b.a[i]) + b.single(i);
      lo = min(lo, upper);
      hi = max(hi, upper);
    }
    if (hi + lo <= 0 || goal(b, 4) || goal(b, 2)) {
      seen[k] = Passed;
      return true;
    }
    seen[k] = NeedPlay;
  }
  // A score above four does not rule out a later successful reply.
  if (quick)
    return false;
  Option rs[Board::maxMoves], bs[Board::maxMoves];
  int n = choices(b, rs, false);
  for (int i = 0; i < n; i++) {
    Board x = b;
    x.play(rs[i].i, rs[i].j, 1);
    if (reject213(x)) {
      seen[k] = Unknown;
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
      seen[k] = Unknown;
      return false;
    }
  }
  seen[k] = Passed;
  return true;
}

int main() {
  string prefix = "5736463538493469";
  Board b = after256(prefix);
  int immediate = 0, doubled = 0, simple = 0;
  for (int i = 0; i < 11; ++i)
    for (int j = i + 1; j < 11; ++j) {
      if (!b.freeMove(i, j))
        continue;
      Board h = b;
      h.play(i, j, 1);
      if (i != 6 && j != 6) {
        assert(close256(h));
        ++immediate;
        continue;
      }
      int v = i == 6 ? j : i;
      if (v == 1 || v == 2 || v == 7) {
        h.play(v == 2 ? 2 : 1, 5, -1);
        h = project(h, 4, 6);
        ++doubled;
      } else {
        assert(v == 8 || v == 10);
        h.play(v == 8 ? 6 : 4, 10, -1);
        ++simple;
      }
      assert(verify213(project(h, h.n - 2, h.n - 1)));
    }
  printf("Immediate %d double %d simple %d entries %zu calls %lld fixed "
         "replies %lld\n",
         immediate, doubled, simple, seen.size(), trials, fixedResponses);
}

#define main parent_main
#include "replay15.cpp"
#undef main

struct Option {
  int priority, i, j;
  bool operator<(const Option &x) const {
#ifdef ORDER_19_TIES
    if (priority == x.priority)
      return i != x.i ? i < x.i : j < x.j;
#endif
    return priority > x.priority;
  }
};
int choices(const Board &b, Option *out, bool blue) {
  int w[Board::slots], n = 0;
  for (int i = 0; i < b.n; i++) {
    int d = b.s[i], f = countBits(b.a[i]);
    if (blue) {
      if (d >= 5) w[i] = 100000;
      else if (d <= -3) w[i] = 50000 - d * 50 + f;
      else if (d == -2) w[i] = 12000 - f;
      else if (d >= 3) w[i] = 10500 + d * 350 - f;
      else if (d == 2) w[i] = 4000 + f;
      else if (d == -1) w[i] = 2300 + f;
      else if (d == 1) w[i] = 1800 + f;
      else w[i] = 400 + f;
    } else {
      if (d <= -3) w[i] = 50000 - d * 50 + f;
      else if (d <= -2) w[i] = 4800 + f;
      else if (d >= 3) w[i] = 8000 + d * 250 + f;
      else if (d == 2) w[i] = 4600 + f;
      else if (d == -1) w[i] = 2000 + f;
      else if (d == 1) w[i] = 2100 + f;
      else w[i] = 400 + f;
    }
  }
  for (int i = 0; i < b.n; i++)
    for (int j = 0; j <= i; j++)
      if (b.freeMove(i, j))
        out[n++] = {w[i] + (i == j ? 0 : w[j]), i, j};
  sort(out, out + n);
  return n;
}

// The same margins as Board::target, trying possible witnesses.
bool goal(const Board &b, int t) {
  Board h = b;
  int low = 20;
  for (int i = 0; i < b.n; i++) {
    h.s[i] = t - b.s[i];
    low = min(low, b.s[i]);
    if (h.s[i] < 0)
      return false;
  }
  if (low > 1 - t)
    return false;
  for (int i = 0; i < b.n; i++) {
    if (b.s[i] > 1 - t)
      continue;
    if (b.s[i] <= -t) {
      Board x = h;
      x.s[i] = -t - b.s[i];
      if (x.fixed())
        return true;
    }
    for (int j = 0; j < b.n; j++) {
      if (j == i)
        continue;
      int margin = 2 - 2 * t - b.s[i] - b.s[j];
      bool edge = b.freeMove(i, j);
      if (margin < edge)
        continue;
      for (int k = -1; k < (edge ? b.n : 0); k++) {
        Board x = h;
        x.s[i] = margin;
        if (edge) {
          x.flip(i, j);
          if (k < 0) {
            x.s[i] -= 2;
          } else {
            if (k == i || k == j || (!b.freeMove(i, k) && !b.freeMove(j, k)))
              continue;
            x.flip(b.freeMove(i, k) ? i : j, k);
            x.s[i]--;
            x.s[k]--;
          }
        }
        for (int v = 0; v < b.n; v++)
          if ((x.a[j] >> v) & 1)
            x.flip(i, v);
        x.forget(j);
        if (x.fixed())
          return true;
      }
    }
  }
  return false;
}

enum Status { Unknown, Passed, NeedPlay };
unordered_map<Key, Status, Hash> seen;
long long trials;

bool solve(const Board &b, bool quick = false) {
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
  if (quick || *max_element(b.s, b.s + b.n) > 4)
    return false;
  Option rs[Board::maxMoves], bs[Board::maxMoves];
  int n = choices(b, rs, false);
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
        ok = solve(y, pass == 0);
      }
    if (!ok) {
      seen[k] = Unknown;
      return false;
    }
  }
  seen[k] = Passed;
  return true;
}

Board opening(int f, bool spoke = false) {
  Board x(9);
  for (int i = 0; i < 9; i++)
    x.a[i] = 511u ^ (1u << i);
  for (int j = 1; j <= 8; j++)
    x.play(0, j, j <= 3 || (spoke && j == 7) ? 1 : -1);
  x.s[0] = 2;
  x.play(1, 2, 1);
  x.play(f / 10, f % 10, 1);
  return x;
}

#ifndef FRESH_REDUCTION
int main() {
  for (int f : {13, 14, 34}) {
    Board x = opening(f);
    int rows = 0, cores = 0;
    for (int i = 1; i <= 8; i++)
      for (int j = i; j <= 8; j++) {
        if (i != j && !x.freeMove(i, j))
          continue;
        if (f == 13 && (i != j || i < 4))
          continue;
        if (f == 14 && i < 3)
          continue;
        if (f == 34 && i < 3 && j == 3)
          continue;
        int z = 5;
        while (z == i || z == j)
          z++;
        Board y = x;
        if (i == j) {
          y.s[i]++;
          rows++;
        } else {
          y.play(i, j, 1);
          cores++;
        }
        for (int v = 0; v < 9; v++)
          assert(y.single(v) == (v == i && i == j));
        if (f == 13)
          y.play(1, z, -1);
        if (f == 14)
          y.play(1, i == 3 ? 3 : z, -1);
        if (f == 34) {
          if (i == 3)
            y.play(3, z, -1);
          else
            y.play(i == 2 ? 2 : 1, 3, -1);
        }
        assert(solve(y));
      }
    printf("3%d rows %d core %d states %zu calls %lld fixed replies %lld\n",
           f, rows, cores, seen.size(), trials, fixedResponses);
    fflush(stdout);
  }
  Board y = opening(34, true);
  y.play(7, 8, -1);
  y.play(1, 3, 1);
  y.play(1, 5, -1);
  assert(solve(y));
  printf("After spoke, states %zu calls %lld fixed replies %lld\n",
         seen.size(), trials, fixedResponses);
}
#endif

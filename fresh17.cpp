#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <string>

int label(char c) {
  assert(('0' <= c && c <= '9') || c == 'A');
  return c == 'A' ? 10 : c - '0';
}

Board start213(string s) {
  Board b(11);
  for (int i = 0; i < 11; i++)
    b.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 6; i++)
    b.play(0, i, i <= 2 ? 1 : -1);
  b.s[0] = 2;
  b.play(1, 2, 1);
  for (int i = 0; i < int(s.size()); i += 2)
    b.play(label(s[i]), label(s[i + 1]), i % 4 ? -1 : 1);
  return b;
}

#include <sstream>

Board project(const Board &x, int u, int v) {
  assert(x.n == 11 && u != v);
  int p[9], n = 0, upper = x.s[u] + x.s[v] + 2 * x.freeMove(u, v);
  for (int i = 0; i < 11; i++) {
    assert(!x.single(i));
    if (i != u && i != v)
      p[n++] = i;
  }
  assert(n == 9);
  Board b(9);
  for (int i = 0; i < 9; i++) {
    b.s[i] = x.s[p[i]];
    for (int j = 0; j < i; j++)
      if (x.freeMove(p[i], p[j]))
        b.flip(i, j);
    upper += (x.freeMove(p[i], u) != x.freeMove(p[i], v));
  }
  for (int i = 0; i < 9; i++)
    assert(b.single(i) == (x.freeMove(p[i], u) != x.freeMove(p[i], v)));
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
  if (quick || *max_element(b.s, b.s + b.n) > 4)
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

struct Stage213 {
  string history, exits, exceptions;
};

const Stage213 stages[] = {
    {"",
     "2315 2516 2615 2915 2A15 3415 3516 3615 3715 3815 3915 "
     "3A15 4915 4A15 5716 5816 5916 5A16 6715 6815 6915 6A15 "
     "7915 7A15 8915 8A15",
     "07 08 09 0A 15 16 18 19 1A 24 27 28 45 46 47 48 56 78"},
    {"1815",
     "0745 0845 0916 0A16 1645 1945 1A45 2316 2425 2524 2624 "
     "2716 2824 2916 2A25 3456 3516 3625 3716 3816 3916 3A16 "
     "4716 4816 4916 4A16 5716 5816 5916 5A16 6724 6824 6924 "
     "6A24 7816 7916 7A16 8916 8A16",
     "45 46 56"},
    {"4516",
     "0946 0A24 1526 1926 1A26 2326 2426 2526 2624 2726 2868 "
     "2926 2A26 3426 3526 3624 3726 3826 3926 3A26 4626 4726 "
     "4826 4926 4A26 5624 5726 5826 5926 5A26 6724 6808 6924 "
     "6A24 7826 7926 7A26 8926 8A26",
     "07 08 18"},
    {"5615",
     "0925 0A25 1624 1924 1A24 2324 2425 2524 2624 2724 2824 "
     "2924 2A24 3425 3524 3624 3724 3824 3924 3A24 4524 4624 "
     "4725 4808 4924 4A24 5724 5824 5924 5A24 6724 6824 6924 "
     "6A24 7824 7924 7A24 8924 8A24",
     "07 08 18"},
    {"45160807",
     "1526 1926 1A26 2326 2426 2526 2624 2726 2826 2926 2A26 "
     "3426 3526 3624 3726 3826 3926 3A26 4626 4726 4826 4926 "
     "4A26 5624 5726 5826 5926 5A26 6724 6824 6924 6A24 7826 "
     "7926 7A26 8926 8A26",
     "09 0A 18"},
    {"56150807",
     "1624 1924 1A24 2324 2425 2524 2624 2724 2824 2924 2A24 "
     "3424 3524 3624 3724 3824 3924 3A24 4524 4624 4724 4825 "
     "4924 4A24 5724 5824 5924 5A24 6724 6824 6924 6A24 7824 "
     "7924 7A24 8924 8A24",
     "09 0A 18"},
    {"18154516",
     "0926 0A26 2326 2426 2526 2624 2726 2826 2926 2A26 3426 "
     "3526 3624 3726 3826 3926 3A26 4625 4726 4826 4926 4A26 "
     "5624 5726 5826 5926 5A26 6724 6824 6924 6A24 7826 7926 "
     "7A26 8926 8A26",
     "07 08 19 1A"},
};

int main() {
  int exits = 0;
  for (auto &row : stages) {
    Board x = start213("139A1714" + row.history);
    bool covered[11][11] = {};
    auto mark = [&](const string &w) {
      int i = label(w[0]), j = label(w[1]);
      assert(i < j && x.freeMove(i, j) && !covered[i][j]);
      covered[i][j] = true;
    };
    string w;
    istringstream words(row.exits);
    while (words >> w) {
      assert(w.size() == 4 && w[2] < w[3] && (w[3] < '9'));
      mark(w);
      Board y = x;
      y.play(label(w[0]), label(w[1]), 1);
      y.play(label(w[2]), label(w[3]), -1);
      assert(verify213(project(y, 9, 10)));
      ++exits;
    }
    istringstream others(row.exceptions);
    while (others >> w) {
      assert(w.size() == 2);
      mark(w);
    }
    for (int i = 0; i < 11; i++)
      for (int j = i + 1; j < 11; j++)
        assert(covered[i][j] == x.freeMove(i, j));
    printf("After %s exits %d entries %zu calls %lld fixed replies %lld\n",
           row.history.c_str(), exits, seen.size(), trials, fixedResponses);
    fflush(stdout);
  }
  printf("Exits %d entries %zu calls %lld fixed replies %lld\n", exits,
         seen.size(), trials, fixedResponses);
}

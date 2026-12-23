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

Board project(const Board &x, int u, int v, bool strong = false) {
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
  if (strong) {
    for (int w : {u, v})
      assert(x.s[w] + countBits(x.a[w]) <= 4);
  } else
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

struct Line213 {
  string history, exits, exceptions;
};

const Line213 parts213[] = {
    {"4724",
     "0745 0825 0908 0A08 1548 1648 1817 1945 1A45 2345 2526 "
     "2625 2845 2946 2A46 3467 3534 3634 3757 3815 3934 3A34 "
     "4507 4607 4907 4A07 5607 5717 5816 5926 5A26 6717 6815 "
     "6925 6A25 7807 7907 7A07 8948 8A48",
     "17 48"},
    {"4824",
     "0708 0807 0946 0A46 1547 1647 1747 1947 1A47 2328 2547 "
     "2647 2845 2945 2A45 3534 3634 3725 3815 3934 3A34 4508 "
     "4608 4926 4A26 5647 5716 5816 5916 5A16 6715 6815 6915 "
     "6A15 7947 7A47 8915 8A15",
     "18 34 47 78"},
    {"7824",
     "0747 0815 0915 0A15 1547 1647 1715 1815 1915 1A15 2325 "
     "2547 2647 2825 2925 2A25 3445 3515 3616 3715 3815 3915 "
     "3A15 4507 4607 4915 4A15 5615 5747 5815 5915 5A15 6747 "
     "6816 6916 6A16 7915 7A15 8915 8A15",
     "47 48"},
    {"2425",
     "0956 0A56 1615 1715 1815 1915 1A15 2326 2926 2A26 3415 "
     "3526 3615 3726 3815 3915 3A15 4526 4615 4726 4815 4915 "
     "4A15 5628 5926 5A26 6728 6815 6915 6A15 7826 7915 7A15 "
     "8915 8A15",
     "07 08 15 26 28 57 58"},
    {"47241745",
     "0757 0815 0915 0A15 1534 1615 1815 1915 1A15 2315 2534 "
     "2615 2815 2915 2A15 3446 3534 3615 3757 3815 3915 3A15 "
     "4846 4946 4A46 5634 5734 5848 5934 5A16 6757 6815 6915 "
     "6A15 7857 7957 7A57 8915 8A15",
     "46"},
    {"472417454648",
     "0757 0815 0915 0A15 1534 1615 1815 1915 1A15 2315 2534 "
     "2615 2815 2915 2A15 3534 3615 3757 3815 3915 3A15 4915 "
     "4A15 5634 5734 5834 5934 5A18 6757 6815 6915 6A15 7857 "
     "7957 7A57 8915 8A15",
     "34"},
    {"4724174546483449",
     "0757 0815 0915 0A15 154A 1615 1815 1915 1A15 2315 254A "
     "2615 2815 2925 2A15 354A 3615 3757 3815 3915 3A15 564A "
     "574A 584A 5915 5A15 6757 6815 6915 6A15 7857 7957 7A57 "
     "8915 8A15",
     "4A"},
    {"48241845",
     "0715 0815 0915 0A15 1547 1615 1715 1915 1A15 2315 2547 "
     "2615 2815 2915 2A15 3446 3534 3615 3715 3815 3915 3A15 "
     "4746 4946 4A46 5647 5747 5847 5916 5A16 6715 6815 6915 "
     "6A15 7815 7915 7A15 8915 8A15",
     "46"},
    {"482418454647",
     "0715 0815 0915 0A15 1534 1615 1715 1915 1A15 2315 2534 "
     "2615 2815 2915 2A15 3534 3615 3715 3815 3915 3A15 4915 "
     "4A15 5634 5734 5815 5915 5A15 6715 6815 6915 6A15 7815 "
     "7915 7A15 8915 8A15",
     "34"},
    {"4824184546473449",
     "0715 0815 0915 0A15 154A 1615 1715 1915 1A15 2315 254A "
     "2615 2815 2915 2A15 354A 3615 3715 3815 3915 3A15 564A "
     "574A 584A 5915 5A15 6715 6815 6915 6A15 7815 7915 7A15 "
     "8915 8A15",
     "4A"},
    {"48243415",
     "0725 0858 0925 0A35 1625 1757 1825 1925 1A25 2325 2526 "
     "2625 2858 2925 2A25 3525 3625 3725 3825 3925 3A25 4525 "
     "4625 4725 4925 4A25 5625 5725 5868 5958 5A25 6725 6825 "
     "6925 6A25 7825 7925 7A25 8925 8A25",
     ""},
    {"48247845",
     "0747 0847 0947 0A47 1547 1615 1747 1815 1915 1A15 2325 "
     "2547 2625 2825 2925 2A25 3446 3547 3647 3747 3847 3947 "
     "3A47 4746 4946 4A46 5647 5747 5847 5947 5A47 6747 6847 "
     "6947 6A47 7947 7A47 8947 8A47",
     "46"},
    {"482478454647",
     "0715 0858 0915 0A15 1534 1615 1715 1815 1915 1A15 2325 "
     "2534 2625 2825 2925 2A25 3534 3634 3734 3858 3934 3A34 "
     "4915 4A15 5634 5734 5834 5934 5A34 6715 6858 6915 6A15 "
     "7915 7A15 8958 8A58",
     "34"},
    {"4824784546473449",
     "0715 0858 0915 0A15 154A 1615 1715 1815 1915 1A15 2325 "
     "254A 2625 2825 2925 2A25 354A 3615 3715 3858 3915 3A15 "
     "564A 574A 584A 5915 5A15 6757 6858 6915 6A15 7915 7A57 "
     "8958 8A58",
     "4A"},
};

int main() {
  int exits = 0, flexible = 0, full = 0;
  string root = "139A2714";
  for (auto &row : parts213) {
    Board x = start213(root + row.history);

    bool covered[11][11] = {};
    auto mark = [&](const string &w) {
      int i = label(w[0]), j = label(w[1]);
      assert(i < j && x.freeMove(i, j) && !covered[i][j]);
      covered[i][j] = true;
    };
    string w;
    istringstream words(row.exits);
    while (words >> w) {
      if (w.size() == 4) {
        assert(w[3] < '9' || w.substr(2) == "4A");
        w += "9A";
      } else {
        assert(w.size() == 6);
        ++flexible;
      }
      assert(w[2] < w[3]);
      mark(w);
      Board y = x;
      y.play(label(w[0]), label(w[1]), 1);
      y.play(label(w[2]), label(w[3]), -1);
      int u = label(w[4]), v = label(w[5]);
      assert(u < v && verify213(project(y, u, v)));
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
  size_t before = seen.size();
  for (string line : {"47241745464834", "48241845464734", "48247845464734"})
    for (string r0 : {"", "090A", "0A09"})
      for (string r1 : {"", "191A", "1A19"}) {
        string p = root + r0 + r1 + line;
        Board b = start213(p);
        if (b.s[9] > b.s[10])
          continue;
        Board y = start213(p + "494A59");
        assert(goal(y, 4));
        ++full;
      }
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, flexible, full, before, trials, fixedResponses);
}

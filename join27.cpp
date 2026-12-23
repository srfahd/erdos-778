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
    {"2826",
     "0756 0856 0956 0A56 1516 1615 1756 1856 1936 1A15 "
     "2356 2956 2A56 3415 3516 3615 3716 3815 3915 3A15 "
     "4516 4615 4715 4815 4915 4A15 5716 5816 5916 5A16 "
     "6715 6815 6915 6A15 7856 7916 7A15 8915 8A15",
     "56"},
    {"5815",
     "0756 0926 0A26 1657 1726 1826 1926 1A26 2326 2926 "
     "2A26 3435 3526 3626 3726 3826 3926 3A26 4526 4657 "
     "4757 4857 4926 4A26 5628 5926 5A26 6757 6848 6957 "
     "6A57 7826 7957 7A57 8945 8A48",
     "08 26 28 57"},
    {"28265623",
     "0937 0A37 1516 1615 1715 1815 1915 1A15 3415 3516 "
     "3615 3715 3815 3915 3A15 4516 4615 4715 4815 4915 "
     "4A15 5716 5816 5916 5A16 6715 6815 6915 6A15 7815 "
     "7915 7A15 8915 8A15",
     "07 08 29 2A"},
    {"58152826",
     "0723 0856 0936 0A23 1623 1723 1868 1916 1A16 2356 "
     "2956 2A56 3468 3523 3648 3757 3856 3968 3A68 4568 "
     "4623 4757 4868 4968 4A68 5723 5968 5A68 6757 6845 "
     "6923 6A23 7808 7957 7A57 8967 8A68",
     "56"},
    {"282656230737",
     "0834 0934 0A34 1516 1615 1715 1815 1915 1A15 2934 "
     "2A34 3408 3508 3608 3808 3908 3A08 4516 4615 4838 "
     "4915 4A15 5716 5838 5916 5A16 6715 6838 6915 6A15 "
     "7815 7915 7A15 8938 8A38",
     "47"},
    {"581528265623",
     "0708 0948 0A38 1638 1716 1838 1916 1A16 3468 3548 "
     "3648 3757 3868 3948 3A48 4538 4638 4757 4868 4938 "
     "4A38 5737 5938 5A38 6757 6838 6938 6A38 7838 7957 "
     "7A57 8938 8A38",
     "08 29 2A"},
    {"2826562307374715",
     "0835 0935 0A35 1657 1757 1857 1957 1A57 2935 2A35 "
     "3457 3508 3657 3857 3957 3A57 4534 4657 4857 4957 "
     "4A57 5838 5957 5A57 6757 6857 6957 6A57 7857 7957 "
     "7A57 8957 8A57",
     "57"},
    {"5815282656230838",
     "0734 0934 0A34 1648 1716 1848 1916 1A16 2934 2A34 "
     "3407 3507 3607 3707 3948 3A48 4568 4637 4737 4968 "
     "4A68 5737 5948 5A48 6737 6848 6948 6A48 7848 7937 "
     "7A37 8948 8A48",
     "48"},
    {"28265623073747155767",
     "0836 0936 0A36 1736 1816 1916 1A16 2936 2A36 3416 "
     "3516 3608 3816 3916 3A16 4516 4634 4838 4916 4A16 "
     "5838 5916 5A16 6838 6938 6A38 7817 7908 7A08 8938 "
     "8A38",
     "16"},
    {"58152826562308384868",
     "0736 0936 0A36 1716 1836 1916 1A16 2936 2A36 3416 "
     "3516 3607 3716 3916 3A16 4516 4634 4737 4916 4A16 "
     "5737 5916 5A16 6737 6937 6A37 7818 7937 7A37 8907 "
     "8A07",
     "16"},
};

bool cap213(const Board &b, bool quick = false) {
  ++trials;
  Key k = b.key(true);
  auto it = seen.find(k);
  if (it != seen.end() && (it->second != NeedPlay || quick))
    return it->second == Passed;
  if (it == seen.end()) {
    if (goal(b, 4)) {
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
  for (int i = 0; i < n; ++i) {
    Board x = b;
    x.play(rs[i].i, rs[i].j, 1);
    int m = choices(x, bs, true);
    auto weight = [&](int v) {
      int d = x.s[v], low = 0, tight = 0;
      for (int u = 0; u < x.n; ++u)
        if (x.freeMove(u, v)) {
          low += x.s[u] == -1;
          tight += x.s[u] == -2;
        }
      if (d >= 5)
        return 500000;
      if (d <= -3)
        return 300000;
      if (d == -2)
        return 100000 + 100 * countBits(x.a[v]);
      if (d == -1)
        return 20000 + 2000 * tight + low;
      if (d == 0)
        return 8000 + 2000 * tight + low;
      return 400 * d;
    };
    for (int j = 0; j < m; ++j)
      bs[j].priority =
          weight(bs[j].i) + (bs[j].i == bs[j].j ? 0 : weight(bs[j].j));
    sort(bs, bs + m);
    bool ok = false;
    for (int pass = 0; pass < 2 && !ok; ++pass)
      for (int j = 0; j < (pass ? min(m, 3) : m) && !ok; ++j) {
        Board y = x;
        y.play(bs[j].i, bs[j].j, -1);
        ok = cap213(y, !pass);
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
  int exits = 0, flexible = 0, full = 0;
  string root = "139A27142425";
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
        assert(w[3] < '9');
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
  seen.clear();
  root += "28265623";
  for (string a : {"", "090A", "0A09"})
    for (string b : {"", "191A", "1A19"})
      for (string c : {"", "292A", "2A29"}) {
        string line = a + b + c + "0737471557671635";
        if (!cap213(start213(root + line))) {
          fprintf(stderr, "Failed at %s\n", line.c_str());
          abort();
        }
        ++full;
      }
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, flexible, full, before + seen.size(), trials, fixedResponses);
}

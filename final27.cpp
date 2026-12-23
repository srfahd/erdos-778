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
    {"5726",
     "0816 0916 0A16 1516 1617 1716 1816 1916 1A16 2356 "
     "2816 2916 2A16 3416 3516 3616 3767 3816 3916 3A16 "
     "4567 4616 4767 4816 4916 4A16 5616 5816 5907 5A16 "
     "6707 6816 6915 6A15 7867 7967 7A67 8946 8A16",
     "07"},
    {"57260767",
     "0816 0916 0A16 1516 1716 1816 1916 1A16 2316 2816 "
     "2916 2A16 3416 3516 3646 3716 3816 3916 3A16 4516 "
     "4616 4716 4816 4916 4A16 5616 5816 5916 5A16 6816 "
     "6916 6A16 7816 7916 7A16 8916 8A16",
     "16"},
    {"572607671608",
     "0956 0A46 1518 1815 1915 1A15 2315 2846 2936 2A15 "
     "3415 3518 3618 3715 3815 3915 3A15 4518 4615 4715 "
     "4815 4915 4A15 5618 5815 5918 5A18 6815 6915 6A15 "
     "7815 7915 7A15 8915 8A15",
     "17"},
    {"5726076716081715",
     "0918 0A18 1856 1918 1A18 2318 2856 2918 2A18 3418 "
     "3547 3618 3747 3847 3918 3A18 4518 4618 4756 4818 "
     "4918 4A18 5847 5918 5A18 6847 6918 6A18 7856 7947 "
     "7A47 8947 8A47",
     "56"},
    {"57260767160817155618",
     "0978 0A78 1978 1A78 2328 2928 2A28 3478 3578 3678 "
     "3778 3847 3978 3A78 4578 4678 4878 4978 4A78 5847 "
     "5978 5A78 6847 6978 6A78 7978 7A78 8947 8A47",
     "28 47 78"},
    {"572607671608171556182847",
     "0923 0A23 1923 1A23 2348 2923 2A23 3478 3578 3678 "
     "3778 3834 3978 3A78 4523 4623 4823 4923 4A23 5823 "
     "5923 5A23 6823 6923 6A23 7978 7A78 8923 8A23",
     "78"},
    {"572607671608171556187847",
     "0937 0A37 1937 1A37 2328 2928 2A28 3428 3528 3628 "
     "3748 3834 3928 3A28 4537 4637 4837 4928 4A28 5837 "
     "5928 5A28 6837 6928 6A28 7937 7A37 8937 8A37",
     "28"},
    {"572607671608171556184778",
     "0928 0A28 1928 1A28 2328 2928 2A28 3428 3528 3628 "
     "3728 3828 3928 3A28 4528 4628 4828 4928 4A28 5828 "
     "5928 5A28 6828 6928 6A28 7928 7A28 8928 8A28",
     "28"},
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
  string answers = "341A190A2334093423";
  for (int code = 0; code < 9; ++code) {
    string s;
    int x = code;
    for (int i = 0; i < 2; ++i, x /= 3) {
      int a = x % 3;
      if (a) {
        s += char('0' + i);
        s += a == 1 ? '9' : 'A';
        s += char('0' + i);
        s += a == 1 ? 'A' : '9';
      }
    }
    Board b = start213(root + s + "57260767160817155618284778" +
                       answers.substr(2 * code, 2));
    assert(cap213(project(b, 0, 1, true)));
    ++full;
  }
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, flexible, full, before + seen.size(), trials, fixedResponses);
}

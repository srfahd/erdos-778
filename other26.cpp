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
    {"1528",
     "3418 3518 3618 3717 3816 3918 3A18 4518 4618 4718 "
     "4816 4918 4A18 5618 5718 5816 5918 5A18 6717 6818 "
     "6918 6A18 7817 7917 7A18 8916 8A16",
     "07 08 09 0A 16 17 18 19 1A 29 2A"},
    {"1728",
     "0735 0815 0915 0A15 1658 1815 1915 1A15 2915 2A15 "
     "3415 3515 3615 3778 3815 3915 3A15 4515 4615 4715 "
     "4815 4915 4A15 5615 5778 5815 5915 5A15 6715 6815 "
     "6915 6A15 7815 7957 7A15 8915 8A15",
     "15"},
    {"15280708",
     "0918 0A18 1618 1918 1A18 2918 2A18 3418 3518 3618 "
     "3718 3818 3918 3A18 4518 4618 4718 4818 4918 4A18 "
     "5618 5718 5818 5918 5A18 6718 6818 6918 6A18 7817 "
     "7918 7A18 8918 8A18",
     "17 18"},
    {"15280807",
     "3416 3516 3617 3716 3816 3916 3A16 4516 4617 4716 "
     "4816 4916 4A16 5617 5716 5816 5916 5A16 6718 6817 "
     "6917 6A17 7816 7916 7A16 8916 8A16",
     "09 0A 16 17 18 19 1A 29 2A"},
    {"15281618",
     "0708 0908 0A08 1738 1938 1A38 2938 2A38 3408 3508 "
     "3608 3708 3817 3908 3A08 4508 4608 4708 4817 4908 "
     "4A08 5608 5708 5817 5908 5A08 6708 6808 6908 6A08 "
     "7808 7908 7A08 8908 8A08",
     "08"},
    {"15281718",
     "0778 0908 0A08 1638 1938 1A38 2908 2A08 3408 3508 "
     "3608 3778 3816 3908 3A08 4508 4608 4778 4816 4908 "
     "4A08 5608 5778 5816 5908 5A08 6778 6808 6908 6A08 "
     "7837 7978 7A78 8908 8A08",
     "08"},
    {"15281816",
     "3417 3517 3617 3717 3817 3917 3A17 4517 4617 4717 "
     "4817 4917 4A17 5617 5717 5817 5917 5A17 6717 6817 "
     "6917 6A17 7837 7937 7A37 8917 8A17",
     "07 08 09 0A 17 19 1A 29 2A"},
    {"152807081718",
     "0978 0A78 1678 1978 1A78 2978 2A78 3478 3578 3678 "
     "3778 3878 3978 3A78 4578 4678 4778 4878 4978 4A78 "
     "5678 5778 5878 5978 5A78 6778 6878 6978 6A78 7978 "
     "7A78 8978 8A78",
     "78"},
    {"1528070817187837",
     "0947 0A47 1647 1916 1A16 2947 2A47 3457 3547 3647 "
     "3947 3A47 4516 4657 4738 4857 4957 4A57 5647 5738 "
     "5847 5947 5A47 6747 6847 6947 6A47 7947 7A47 8947 "
     "8A47",
     "38"},
    {"15280708171878373847",
     "0916 0A16 1645 1916 1A16 2916 2A16 3416 3516 3657 "
     "3916 3A16 4516 4657 4816 4916 4A16 5646 5816 5916 "
     "5A16 6757 6857 6957 6A57 7957 7A57 8916 8A16",
     "57"},
    {"152807081816",
     "3417 3517 3617 3747 3817 3947 3A47 4517 4617 4737 "
     "4817 4937 4A37 5617 5737 5817 5937 5A37 6737 6817 "
     "6937 6A37 7837 7937 7A37 8937 8A37",
     "09 0A 17 19 1A 29 2A"},
    {"152808071618",
     "3417 3517 3617 3717 3817 3917 3A17 4517 4617 4717 "
     "4817 4917 4A17 5617 5717 5817 5917 5A17 6736 6817 "
     "6917 6A17 7817 7917 7A17 8917 8A17",
     "09 0A 17 19 1A 29 2A"},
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
  string root = "139A271424252623";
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
  string answers = "341A190A1634093416"
                   "0A1634091634343434"
                   "093416343434093416";
  assert(answers.size() == 54);
  for (int code = 0; code < 27; ++code) {
    string s;
    int x = code;
    for (int i = 0; i < 3; ++i, x /= 3) {
      int a = x % 3;
      if (a) {
        s += char('0' + i);
        s += a == 1 ? '9' : 'A';
        s += char('0' + i);
        s += a == 1 ? 'A' : '9';
      }
    }
    Board b = start213(root + "15280708" + s + "17187837384757" +
                       answers.substr(2 * code, 2));
    assert(cap213(project(b, 0, 2, true)));
    ++full;
  }
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, flexible, full, before + seen.size(), trials, fixedResponses);
}

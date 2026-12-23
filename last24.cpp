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
    {"6723",
     "0708 0908 0A08 1418 1614 1716 1816 1916 1A16 3416 3516 "
     "3607 3716 3816 3916 3A16 4516 4617 4716 4816 4916 4A16 "
     "5607 5716 5816 5916 5A16 6838 6907 6A07 7816 7916 7A16 "
     "8916 8A16",
     "08 29 2A"},
    {"6823",
     "0708 0907 0A07 1418 1618 1716 1878 1918 1A18 3408 3517 "
     "3607 3716 3878 3958 3A16 4516 4617 4716 4808 4958 4A16 "
     "5607 5716 5878 5916 5A16 6738 6907 6A07 7808 7916 7A16 "
     "8908 8A78",
     "08 29 2A"},
    {"7823",
     "0716 0916 0A16 1416 1618 1716 1816 1916 1A16 3416 3516 "
     "3616 3716 3868 3916 3A16 4516 4616 4716 4868 4916 4A16 "
     "5616 5716 5868 5916 5A16 6716 6838 6916 6A16 7916 7A16 "
     "8968 8A68",
     "08 29 2A"},
    {"78230807",
     "0968 0A68 1416 1618 1716 1916 1A16 2968 2A68 3468 3568 "
     "3658 3768 3868 3968 3A68 4568 4638 4768 4868 4968 4A68 "
     "5638 5768 5868 5968 5A68 6738 6938 6A38 7968 7A68 8968 "
     "8A68",
     "18 68"},
    {"67230807",
     "1416 1617 1716 1916 1A16 3416 3516 3617 3716 3868 3916 "
     "3A16 4516 4617 4716 4838 4916 4A16 5617 5716 5868 5916 "
     "5A16 6838 6917 6A17 7838 7916 7A16 8938 8A38",
     "09 0A 18 29 2A"},
    {"67231817",
     "0708 0907 0A07 1416 1614 1916 1A16 3407 3507 3607 3716 "
     "3878 3907 3A07 4507 4607 4716 4838 4907 4A07 5607 5716 "
     "5878 5907 5A07 6838 6907 6A07 7838 7916 7A16 8938 8A38",
     "08 29 2A"},
    {"68230807",
     "0978 0A78 1417 1617 1718 1917 1A17 2978 2A78 3478 3578 "
     "3678 3758 3878 3978 3A78 4578 4678 4738 4878 4978 4A78 "
     "5678 5738 5878 5978 5A78 6738 6978 6A78 7938 7A38 8978 "
     "8A78",
     "18 78"},
    {"782308071816",
     "0968 0A68 1468 1768 1968 1A68 2968 2A68 3468 3568 3668 "
     "3768 3868 3968 3A68 4568 4668 4768 4868 4968 4A68 5668 "
     "5768 5868 5968 5A68 6768 6968 6A68 7968 7A68 8968 8A68",
     "68"},
    {"682308077838",
     "0948 0A48 1416 1617 1716 1916 1A16 2948 2A48 3458 3516 "
     "3658 3758 3958 3A58 4558 4658 4758 4858 4958 4A58 5658 "
     "5758 5848 5958 5A58 6758 6958 6A58 7958 7A58 8958 8A58",
     "18"},
    {"682308071817",
     "0978 0A78 1478 1678 1978 1A78 2978 2A78 3478 3578 3678 "
     "3778 3878 3978 3A78 4578 4678 4778 4878 4978 4A78 5678 "
     "5778 5878 5978 5A78 6778 6978 6A78 7978 7A78 8978 8A78",
     "78"},
    {"672308071817",
     "0978 0A78 1478 1678 1978 1A78 2978 2A78 3478 3578 3678 "
     "3778 3878 3978 3A78 4578 4678 4778 4878 4978 4A78 5678 "
     "5778 5878 5978 5A78 6878 6978 6A78 7978 7A78 8978 8A78",
     "78"},
    {"6823080778381858",
     "0916 0A16 1416 1635 1735 1916 1A16 2916 2A16 3416 3617 "
     "3716 3916 3A16 4516 4617 4716 4816 4916 4A16 5617 5716 "
     "5916 5A16 6716 6917 6A17 7916 7A16 8948 8A48",
     "35"},
    {"6823080718177838",
     "0958 0A58 1458 1637 1958 1A58 2958 2A58 3458 3548 3658 "
     "3958 3A58 4558 4658 4758 4858 4958 4A58 5658 5748 5958 "
     "5A58 6758 6958 6A58 7958 7A58 8958 8A58",
     "37 58"},
    {"6723080718177838",
     "0958 0A58 1416 1658 1916 1A16 2958 2A58 3458 3568 3658 "
     "3758 3958 3A58 4568 4658 4758 4858 4958 4A58 5658 5768 "
     "5968 5A68 6858 6958 6A58 7958 7A58 8958 8A58",
     "58"},
    {"68230807783818583516",
     "0948 0A48 1417 1917 1A17 2948 2A48 3417 3648 3748 3917 "
     "3A17 4517 4617 4746 4867 4917 4A17 5648 5748 5917 5A17 "
     "6748 6917 6A17 7948 7A48 8948 8A48",
     "17"},
    {"68230807181778383758",
     "0948 0A48 1416 1916 1A16 2948 2A48 3416 3548 3648 3916 "
     "3A16 4516 4645 4716 4856 4916 4A16 5648 5748 5916 5A16 "
     "6748 6948 6A48 7916 7A16 8948 8A48",
     "16"},
    {"67230807181778385868",
     "0948 0A48 1416 1916 1A16 2948 2A48 3416 3516 3648 3716 "
     "3916 3A16 4516 4616 4716 4836 4916 4A16 5616 5716 5916 "
     "5A16 6916 6A16 7916 7A16 8948 8A48",
     "16"},
    {"682308077838185835161714",
     "0948 0A48 1948 1A48 2948 2A48 3448 3648 3748 3948 3A48 "
     "4548 4648 4748 4948 4A48 5648 5748 5948 5A48 6748 6948 "
     "6A48 7948 7A48 8948 8A48",
     "48"},
    {"682308071817783837581614",
     "0948 0A48 1948 1A48 2948 2A48 3448 3548 3648 3948 3A48 "
     "4548 4648 4748 4948 4A48 5648 5748 5948 5A48 6748 6948 "
     "6A48 7948 7A48 8948 8A48",
     "48"},
    {"672308071817783858681614",
     "0948 0A48 1948 1A48 2948 2A48 3448 3548 3648 3748 3948 "
     "3A48 4548 4648 4748 4948 4A48 5648 5748 5948 5A48 6948 "
     "6A48 7948 7A48 8948 8A48",
     "48"},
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
  string root = "139A241525272826";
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
  root += "6823080718177838";
  auto strong = [&](string line, int u = 0, int v = 1) {
    Board x = start213(root + line);
    if (!cap213(project(x, u, v, true))) {
      fprintf(stderr, "Failed at %s\n", line.c_str());
      abort();
    }
    ++full;
  };
  auto split = [](int code) {
    string s;
    assert(0 <= code && code < 27);
    for (int i = 0; i < 3; i++, code /= 3) {
      int digit = code % 3;
      if (digit) {
        s += char('0' + i);
        s += digit == 1 ? '9' : 'A';
        s += char('0' + i);
        s += digit == 1 ? 'A' : '9';
      }
    }
    return s;
  };
  string table = "894848484889488948484889484848894848488948894848484848";
  for (int i = 0; i < 27; i++)
    strong(split(i) + "58" + table.substr(2 * i, 2), 0, 2);
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, flexible, full, before + seen.size(), trials, fixedResponses);
}

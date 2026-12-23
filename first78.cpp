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

bool cap213(const Board &b, bool quick = false) {
  ++trials;
  Key k = b.key(true);
  auto &slot = fixed_open[Hash{}(k) >> (64 - Bits)];
  bool hit = slot / 4 == k;
  if (hit && (slot % 4 != NeedPlay || quick))
    return slot % 4 == Passed;
  if (!hit) {
    ++misses;
    if (goal(b, 4)) {
      slot = 4 * k + Passed;
      return true;
    }
    slot = 4 * k + NeedPlay;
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
      slot = 4 * k + Unknown;
      return false;
    }
  }
  slot = 4 * k + Passed;
  return true;
}

struct Stage {
  string path, exits, others;
};
const Stage branch[] = {
    {"2425",
     "0745 0856 1615 1715 1815 2315 2615 2756 2856 2945 2A45 3426 3516 3615 "
     "3757 3858 3915 3A15 4526 4615 4717 4818 4956 4A15 5618 5707 5808 5926 "
     "5A26 6715 6815 6926 6A15 7957 7A57 8958 8A58",
     "15"},
    {"4707",
     "0828 1518 1618 1715 2325 2425 2526 2625 2725 2825 2925 2A25 3426 3526 "
     "3625 3727 3828 3925 3A25 4526 4625 4828 4925 4A26 5627 5727 5828 5927 "
     "5A28 6727 6828 6925 6A25 7927 7A27 8928 8A28",
     "18"},
    {"47071815",
     "0858 1716 2325 2425 2524 2624 2725 2925 2A25 3425 3528 3625 3725 3828 "
     "3925 3A25 4528 4625 4858 4925 4A25 5628 5726 5828 5928 5A28 6725 6858 "
     "6925 6A25 7925 7A25 8958 8A58",
     "16 28"},
    {"470718151628",
     "0858 2325 2425 2517 2625 2725 2925 2A25 3425 3517 3645 3717 3858 3945 "
     "3A45 4517 4625 4858 4925 4A25 5617 5717 5817 5917 5A17 6757 6858 6945 "
     "6A45 7957 7A57 8958 8A58",
     "17"},
    {"470718152858",
     "0825 1625 1725 2325 2425 2625 2725 2925 2A25 3425 3525 3625 3725 3825 "
     "3925 3A25 4525 4625 4825 4925 4A25 5625 5725 5925 5A25 6725 6825 6925 "
     "6A25 7925 7A25 8925 8A25",
     "25"},
    {"4707181528582526",
     "0856 1656 1756 2356 2456 2756 2956 2A56 3456 3568 3645 3756 3856 3956 "
     "3A56 4527 4656 4856 4956 4A56 5624 5768 5968 5A68 6757 6956 6A56 7956 "
     "7A56 8956 8A56",
     "68"},
};
const string base = "139A7814";
const string path17 = "470718151628", path68 = "4707181528582526";
int ordinary, direct, strong;

void exit9(string s) {
  assert(s.size() % 4 == 0);
  assert(verify213(project(start213(base + s), 9, 10)));
  ++ordinary;
}

void exit01(string s) {
  assert(s.size() % 4 == 0);
  assert(cap213(project(start213(base + s), 0, 1, true)));
  ++strong;
}

void atFour(string s) {
  assert(s.size() % 4 == 0);
  assert(goal(start213(base + s), 4));
  ++direct;
}

void next78(string p) {
  const string labels = "0123456789A";
  Board b = start213(base + p);
  for (int i = 0; i < 11; ++i)
    for (int j = i + 1; j < 11; ++j) {
      if (!b.freeMove(i, j))
        continue;
      string w = labels.substr(i, 1) + labels[j];
      if (p == path17 + "1719") {
        if (w == "09" || w == "29" || w == "58" || w == "89") {
          exit9(p + w + "1A");
          continue;
        }
        if (w == "25" || w == "57" || w == "79")
          continue; // Strong withdrawal below
      }
      Board x = b;
      x.play(i, j, 1);
      Option a[Board::maxMoves];
      int m = choices(x, a, true);
      bool ok = false;
      for (int k = 0; k < m && !ok; ++k) {
        Board y = x;
        y.play(a[k].i, a[k].j, -1);
        ok = goal(y, 4) || goal(y, 2);
      }
      assert(ok);
      ++direct;
    }
}

int main() {
  const string labels = "0123456789A";
  Board b = start213(base);
  bool found[11][11] = {};
  int count = 0;
  string item;
  istringstream reps(
      "07 09 15 17 19 23 24 25 27 29 34 35 37 39 45 47 49 56 57 59 79");
  while (reps >> item) {
    assert(!found[label(item[0])][label(item[1])]);
    for (int mask = 0; mask < 8; ++mask) {
      string image = labels;
      for (int k = 0; k < 3; ++k)
        if ((mask >> k) & 1)
          swap(image[5 + 2 * k], image[6 + 2 * k]);
      int i = label(image[label(item[0])]), j = label(image[label(item[1])]);
      if (i > j)
        swap(i, j);
      found[i][j] = true;
    }
    ++count;
  }
  int moves = 0;
  for (int i = 0; i < 11; ++i)
    for (int j = i + 1; j < 11; ++j) {
      assert(b.freeMove(i, j) == found[i][j]);
      moves += found[i][j];
    }
  assert(moves == 44 && count == 21);
  for (string e : {"0745", "2924", "3524", "3724", "4524", "4924"})
    exit9(e);
  for (auto line : branch) {
    Board x = start213(base + line.path);
    bool covered[11][11] = {};
    auto mark = [&](string e) {
      int i = label(e[0]), j = label(e[1]);
      assert(i < j && x.freeMove(i, j) && !covered[i][j]);
      covered[i][j] = true;
    };
    istringstream exits(line.exits), remaining(line.others);
    while (exits >> item) {
      assert(item.size() == 4 && item[2] < item[3] && item[3] < '9');
      mark(item);
      exit9(line.path + item);
    }
    while (remaining >> item) {
      assert(item.size() == 2);
      mark(item);
    }
    for (int i = 0; i < 11; ++i)
      for (int j = i + 1; j < 11; ++j) {
        if (i <= 1 && j >= 9)
          assert(x.freeMove(i, j) && !covered[i][j]);
        else
          assert(x.freeMove(i, j) == covered[i][j]);
      }
  }
  printf("%d ordinary, %lld misses, %lld calls, %lld fixed replies\n", ordinary,
         misses, trials, fixedResponses);
  fflush(stdout);
  atFour(path17 + "191A175A");
  atFour(path17 + "090A191A172A");
  atFour(path68 + "090A685A");
  atFour(path68 + "191A685A");
  atFour(path68 + "090A191A682A");
  next78(path17 + "1719");
  next78(path17 + "0A091719");
  fill(fixed_open, fixed_open + (1 << Bits), Key(0));
  exit01(path17 + "090A1A191745");
  exit01(path68 + "090A1A196835");
  for (string e : {"2549", "5749", "7945"})
    exit01(path17 + "1719" + e);
  printf("%d ordinary, %d direct, %d strong, %lld misses, %lld calls, %lld "
         "fixed replies\n",
         ordinary, direct, strong, misses, trials, fixedResponses);
}

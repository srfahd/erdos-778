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
    {"4817",
     "0708 0908 0A08 1526 1625 1826 1916 1A15 2326 2528 "
     "2628 2826 2925 2A25 3426 3508 3608 3725 3825 3925 "
     "3A25 4526 4625 4925 4A25 5623 5726 5826 5926 5A26 "
     "6725 6825 6925 6A25 7825 7925 7A25 8928 8A28",
     "08"},
    {"48170807",
     "1568 1625 1868 1916 1A15 2325 2526 2625 2925 2A25 "
     "3425 3526 3625 3725 3868 3925 3A25 4568 4625 4925 "
     "4A25 5678 5768 5868 5926 5A26 6725 6858 6925 6A25 "
     "7858 7925 7A25 8958 8A58",
     "09 0A 28"},
    {"481708072825",
     "0956 0A56 1538 1658 1858 1958 1A58 2358 2658 2958 "
     "2A58 3458 3538 3658 3758 3858 3958 3A58 4558 4658 "
     "4958 4A58 5658 5758 5958 5A58 6758 6858 6958 6A58 "
     "7858 7958 7A58 8958 8A58",
     "58"},
    {"4817080728255868",
     "0956 0A56 1526 1638 1838 1916 1A16 2326 2926 2A26 "
     "3426 3526 3678 3726 3926 3A26 4526 4678 4926 4A26 "
     "5678 5726 5926 5A26 6738 6978 6A78 7838 7926 7A26 "
     "8938 8A38",
     "26 38"},
    {"48170807282558682638",
     "0923 0A23 1523 1623 1823 1923 1A23 2923 2A23 3423 "
     "3523 3623 3723 3923 3A23 4523 4623 4923 4A23 5623 "
     "5723 5923 5A23 6723 6923 6A23 7823 7923 7A23 8923 "
     "8A23",
     "23"},
    {"48170807282558683878",
     "0956 0A56 1526 1626 1856 1916 1A16 2326 2926 2A26 "
     "3426 3526 3626 3726 3926 3A26 4526 4618 4926 4A26 "
     "5618 5726 5926 5A26 6718 6926 6A26 7926 7A26 8956 "
     "8A56",
     "26"},
    {"481708072825586826382329",
     "152A47 162A47 182A56 192A47 1A2A47 342A9A 352A9A 362A9A 372A9A 392A9A "
     "3A2A9A 452A9A 462A9A 492A9A 4A2A9A 562A9A 572A9A 592A9A 5A2A9A 672A9A "
     "692A9A 6A2A9A 782A56 792A9A 7A2A9A",
     "09 0A 2A 89 8A"},
    {"481708072825586838782629",
     "15189A 16189A 19169A 1A169A 232A47 348947 358947 368947 378947 39359A "
     "3A359A 45189A 468A9A 49899A 4A899A 56899A 57899A 59899A 5A899A 67899A "
     "69899A 6A899A 79899A 7A899A",
     "09 0A 18 2A 89 8A"},
    {"481708072825586826380A092329",
     "158947 168947 188947 198947 1A8947 2A8947 342A9A 352A9A 362A9A 372A9A "
     "392A9A 3A2A9A 452A9A 462A9A 492A9A 4A2A9A 562A9A 572A9A 592A9A 5A2A9A "
     "672A9A 692A9A 6A2A9A 788947 792A9A 7A2A9A 8A8947",
     "89"},
    {"481708072825586826381A192329",
     "0A0947 150947 160947 188947 2A0947 342A9A 352A9A 362A9A 372A9A 392A9A "
     "3A2A9A 452A9A 462A9A 492A9A 4A2A9A 562A9A 572A9A 592A9A 5A2A9A 672A9A "
     "692A9A 6A2A9A 788947 792A9A 7A2A9A 8A8947",
     "09 89"},
    {"481708072825586826382329898A",
     "0A5647 152A47 162A47 182A47 192A47 1A2A47 342A9A 352A9A 362A9A 372A9A "
     "392A9A 3A2A9A 452A9A 462A9A 492A9A 4A2A9A 562A9A 572A9A 592A9A 5A2A9A "
     "672A9A 692A9A 6A2A9A 782A47 792A9A 7A2A9A",
     "09 2A"},
    {"481708072825586838782629898A",
     "15189A 16189A 19159A 1A159A 232A47 342A47 351814 361814 372A47 39369A "
     "3A359A 45189A 46189A 49189A 4A189A 56189A 57189A 59189A 5A189A 67189A "
     "69189A 6A189A 79189A 7A189A",
     "09 0A 18 2A"},
    {"48170807282558682638090A1A192329",
     "152A47 162A47 188947 342A9A 352A9A 362A9A 372A9A 392A9A 3A2A9A 452A9A "
     "462A9A 492A9A 4A2A9A 562A9A 572A9A 592A9A 5A2A9A 672A9A 692A9A 6A2A9A "
     "788947 792A9A 7A2A9A 8A8947",
     "2A 89"},
    {"48170807282558683878090A1A192629",
     "15189A 16189A 188947 238947 2A8947 348947 358947 368947 378947 39359A "
     "3A359A 45899A 46899A 49899A 4A899A 56899A 57899A 59899A 5A899A 67899A "
     "69899A 6A899A 79899A 7A899A 8A8947",
     "89"},
    {"48170807282558683878090A1A192629898A",
     "15189A 16189A 232A47 342A47 352A47 362A47 372A47 39359A 3A359A 45189A "
     "46189A 49189A 4A189A 56189A 57189A 59189A 5A189A 67189A 69189A 6A189A "
     "79189A 7A189A",
     "18 2A"},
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
  string root = "139A27144724";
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
  root += "4817080728255868";
  auto strong = [&](string line) {
    Board x = start213(root + line);
    if (!cap213(project(x, 0, 2, true))) {
      fprintf(stderr, "Failed at %s\n", line.c_str());
      abort();
    }
    ++full;
  };
  for (string line :
       {"2638090A191A232A", "3878090A262A", "3878191A262A", "3878090A191A2623"})
    strong(line);
  auto finish = [&](string stem, string endings) {
    istringstream words(endings);
    string w;
    while (words >> w)
      strong(stem + w);
  };
  finish("26382329", "0956 0A45 2A45 8A45");
  finish("26380A092329", "8945");
  finish("26381A192329", "0945 8945");
  finish("2638090A1A192329", "2A45 8956");
  finish("26382329898A", "0945 2A56");
  finish("38782629", "0945 0A09 1849 2A09 8A89");
  finish("38782629898A", "090A 0A45 1809 2A45");
  finish("3878090A1A192629898A", "182A 2A45");
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, flexible, full, before + seen.size(), trials, fixedResponses);
}

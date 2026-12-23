#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <sstream>
#include <string>

int digit(char c) {
  assert(('0' <= c && c <= '9') || c == 'A');
  return c == 'A' ? 10 : c - '0';
}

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
  if (u != 0 || v != 1)
    assert(upper <= 0);
  else {
    assert(!x.freeMove(u, v));
    for (int i : {u, v})
      assert(x.s[i] + countBits(x.a[i]) <= 4);
  }
  return b;
}

void round317(Board &x, string moves) {
  assert(moves.size() == 4 && moves[0] < moves[1] && moves[2] < moves[3]);
  x.play(digit(moves[0]), digit(moves[1]), 1);
  x.play(digit(moves[2]), digit(moves[3]), -1);
}

bool finish317(const Board &b, bool quick = false) {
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
    if (max(hi, 4) + lo <= 0 || goal(b, 4)) {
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
    auto weight = [&](int v) {
      int d = x.s[v], tight = 0, near = 0;
      for (int j = 0; j < x.n; ++j)
        if ((x.a[v] >> j) & 1) {
          tight += x.s[j] == -2;
          near += x.s[j] == -1;
        }
      if (d >= 5)
        return 500000;
      if (d <= -3)
        return 300000;
      if (d == -2)
        return 100000 + 100 * countBits(x.a[v]);
      if (d == -1)
        return 20000 + 2000 * tight + near;
      if (!d)
        return 8000 + 2000 * tight + near;
      return d * 400;
    };
    for (int j = 0; j < m; ++j)
      bs[j].priority =
          weight(bs[j].i) + (bs[j].i != bs[j].j ? weight(bs[j].j) : 0);
    sort(bs, bs + m);
    bool ok = false;
    for (int pass = 0; pass < 2 && !ok; pass++)
      for (int j = 0; j < (pass ? min(m, 3) : m) && !ok; j++) {
        Board y = x;
        y.play(bs[j].i, bs[j].j, -1);
        ok = finish317(y, pass == 0);
      }
    if (!ok) {
      seen[k] = Unknown;
      return false;
    }
  }
  seen[k] = Passed;
  return true;
}

struct Stage {
  string history, replies, outstanding;
};
const Stage stages[] = {
    {"2345",
     "0914 0A14 1614 1714 1814 1914 1A14 2624 2724 2824 2924 2A24 "
     "3634 3734 3834 3934 3A34 4956 4A56 5946 5A46 6748 6847 6914 "
     "6A14 7846 7914 7A14 8914 8A14 ",
     "14 15 24 25 34 35 46 47 48 56 57 58"},
    {"23451456",
     "0915 0A15 1615 1715 1815 1915 1A15 2415 2557 2657 2715 2815 "
     "2915 2A15 3415 3557 3657 3715 3815 3915 3A15 4615 4715 4815 "
     "4915 4A15 5915 5A15 6715 6815 6915 6A15 7815 7915 7A15 8915 "
     "8A15 ",
     "15 57 58"},
    {"234514561516",
     "0917 0A17 1718 1817 1917 1A17 2425 2526 2657 2718 2817 2917 "
     "2A17 3425 3536 3657 3718 3817 3917 3A17 4717 4818 4917 4A17 "
     "5726 5826 5926 5A26 6946 6A46 7825 7917 7A17 8917 8A17 ",
     "46 67 68"},
    {"2345145615164617",
     "0918 0A18 1857 1918 1A18 2418 2567 2657 2725 2857 2918 2A18 "
     "3418 3567 3657 3735 3857 3918 3A18 4725 4825 4918 4A18 5826 "
     "5925 5A25 6825 6925 6A25 7825 7924 7A24 8924 8A24 ",
     "57 67"},
    {"2345145615166768",
     "0917 0A17 1718 1918 1A18 2418 2518 2658 2718 2825 2918 2A18 "
     "3418 3518 3658 3718 3825 3918 3A18 4717 4818 4917 4A17 5718 "
     "5826 5918 5A18 6918 6A18 7818 7917 7A17 8918 8A18 ",
     "18 46"},
    {"23451456151667681817",
     "0925 0A25 2425 2526 2646 2725 2825 2925 2A25 3425 3536 3646 "
     "3725 3825 3925 3A25 4725 4825 4925 4A25 5726 5826 5926 5A26 "
     "6946 6A46 7825 7925 7A25 8925 8A25 ",
     "19 1A 46"},
    {"234514561516676818174657",
     "0925 0A25 2425 2558 2625 2725 2825 2925 2A25 3425 3558 3625 "
     "3725 3825 3925 3A25 4725 4825 4925 4A25 5958 5A58 6925 6A25 "
     "7825 7925 7A25 8925 8A25 ",
     "19 1A 58"},
    {"234514565716",
     "0915 0A15 1526 1715 1815 1915 1A15 2415 2526 2668 2715 2815 "
     "2915 2A15 3415 3536 3668 3715 3815 3915 3A15 4626 4715 4815 "
     "4915 4A15 5826 5924 5A24 6726 6924 6A24 7815 7915 7A15 8915 "
     "8A15 ",
     "68"},
    {"2345145657166826",
     "0915 0A15 1536 1715 1815 1915 1A15 2415 2536 2715 2815 2915 "
     "2A15 3415 3534 3715 3815 3915 3A15 4615 4715 4815 4915 4A15 "
     "5834 5934 5A34 6715 6915 6A15 7815 7915 7A15 8915 8A15 ",
     "36"},
    {"23451456571668263646",
     "0915 0A15 1534 1715 1815 1915 1A15 2435 2534 2715 2815 2915 "
     "2A15 3435 3534 3734 3834 3934 3A34 4735 4835 4935 4A35 5834 "
     "5934 5A34 7815 7915 7A15 8915 8A15 ",
     "67 69 6A"},
};
Board initial(string moves, string first = "139A") {
  Board x(11);
  for (int i = 0; i < 11; i++)
    x.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 8; i++)
    x.play(0, i, i <= 3 ? 1 : -1);
  x.s[0] = 2;
  x.play(1, 2, 1);
  round317(x, first);
  for (int i = 0; i < int(moves.size()); i += 4)
    round317(x, moves.substr(i, 4));
  return x;
}

int main() {
  int count = 0;
  for (auto s : stages) {
    Board x = initial(s.history);
    bool visited[11][11] = {};
    auto mark = [&](const string &w) {
      int i = digit(w[0]), j = digit(w[1]);
      assert(i < j && x.freeMove(i, j) && !visited[i][j]);
      visited[i][j] = true;
    };
    istringstream ordinary(s.replies), exceptions(s.outstanding);
    string w;
    while (ordinary >> w) {
      mark(w);
      Board y = x;
      round317(y, w);
      assert(w[3] < '9');
      assert(solve(project(y, 9, 10)));
      ++count;
    }
    while (exceptions >> w) {
      assert(w.size() == 2);
      mark(w);
    }
    for (int i = 0; i < 11; i++)
      for (int j = i + 1; j < 11; j++)
        assert(visited[i][j] == x.freeMove(i, j));
    printf("Stage %s exits %d entries %zu calls %lld\n", s.history.c_str(),
           count, seen.size(), trials);
    fflush(stdout);
  }
  auto extra = [](int stage, string move, int u, int v, bool earlier = false) {
    Board y = initial(stages[stage].history);
    if (earlier)
      round317(y, "090A");
    round317(y, move);
    if (!solve(project(y, u, v))) {
      fprintf(stderr, "Failed at %d %s\n", stage, move.c_str());
      abort();
    }
  };
  extra(0, "145A", 7, 8, true);
  extra(0, "4618", 4, 6, true);
  extra(0, "4625", 4, 6);
  extra(3, "5767", 4, 5);
  extra(3, "6757", 4, 6);
  extra(4, "4618", 4, 5);
  extra(5, "191A", 7, 8);
  extra(6, "191A", 4, 7);
  extra(9, "6734", 5, 7);
  extra(9, "696A", 5, 7);
  printf("Additional 10 entries %zu calls %lld fixed replies %lld\n",
         seen.size(), trials, fixedResponses);
  seen.clear();
  Board y = initial(stages[6].history);
  round317(y, "581A");
  assert(finish317(project(y, 0, 1)));
  printf("Strong 1 entries %zu calls %lld fixed replies %lld\n", seen.size(),
         trials, fixedResponses);
}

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
  if (u != 0 || v != 2)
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
    {"2516",
     "0926 0A26 1317 1517 1718 1817 1917 1A17 2326 2426 2726 2826 "
     "2926 2A26 3417 3517 3623 3718 3817 3915 3A15 4517 4623 4718 "
     "4817 4917 4A17 5623 5718 5817 5917 5A17 6723 6823 6923 6A23 "
     "7823 7915 7A15 8915 8A15 ",
     "26"},
    {"25162627",
     "1317 1517 1817 1917 1A17 2428 2928 2A28 3417 3517 3617 3723 "
     "3817 3915 3A15 4517 4617 4723 4817 4917 4A17 5617 5723 5817 "
     "5917 5A17 6723 6817 6917 6A17 7823 7923 7A23 8915 8A15 ",
     "09 0A 17 23 28"},
    {"251626271718",
     "0928 0A28 1328 1528 1928 1A28 2328 2428 2928 2A28 3423 3523 "
     "3623 3723 3823 3923 3A23 4523 4623 4723 4823 4923 4A23 5623 "
     "5723 5823 5923 5A23 6723 6823 6923 6A23 7823 7923 7A23 8923 "
     "8A23 ",
     "28"},
    {"251626272823",
     "1317 1517 1817 1917 1A17 3417 3517 3617 3724 3817 3917 3A17 "
     "4517 4617 4724 4817 4917 4A17 5617 5724 5817 5917 5A17 6724 "
     "6817 6917 6A17 7824 7924 7A24 8917 8A17 ",
     "09 0A 17 24 29 2A"},
    {"251626272328",
     "0967 0A67 1337 1513 1718 1817 1913 1A13 2478 2978 2A78 3413 "
     "3513 3613 3738 3837 3913 3A13 4513 4613 4715 4815 4913 4A13 "
     "5613 5717 5817 5913 5A13 6717 6817 6913 6A13 7915 7A15 8915 "
     "8A15 ",
     "78"},
    {"2516262723287824",
     "1513 1713 1813 1913 1A13 3413 3513 3613 3713 3813 3913 3A13 "
     "4513 4613 4713 4813 4913 4A13 5613 5713 5813 5913 5A13 6713 "
     "6813 6913 6A13 7913 7A13 8913 8A13 ",
     "09 0A 13 29 2A"},
    {"25162627232878241334",
     "0915 0A15 1517 1718 1817 1915 1A15 2915 2A15 3517 3715 3815 "
     "3915 3A15 4515 4615 4715 4815 4915 4A15 5615 5715 5815 5915 "
     "5A15 6715 6815 6915 6A15 7915 7A15 8915 8A15 ",
     "36"},
    {"251626272328782413343635",
     "0915 0A15 1715 1815 1915 1A15 2915 2A15 3715 3815 3915 3A15 "
     "4515 4615 4715 4815 4915 4A15 5615 5715 5815 5915 5A15 6715 "
     "6815 6915 6A15 7915 7A15 8915 8A15 ",
     "15"},
    {"2516262723287824133436351517",
     "0918 0A18 1847 1918 1A18 2918 2A18 3837 3918 3A18 4518 4618 "
     "4718 4818 4918 4A18 5618 5718 5818 5918 5A18 6718 6818 6918 "
     "6A18 7918 7A18 8918 8A18 ",
     "37"},
};
Board initial(string moves, string first = "149A") {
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
  Board x = initial("2516262717182823");
  Board z = initial("1516262717182823");
  string p = "0214356789A";
  for (int i = 0; i < 11; i++) {
    assert(x.s[i] == z.s[digit(p[i])]);
    for (int j = 0; j < 11; j++)
      assert(x.freeMove(i, j) == z.freeMove(digit(p[i]), digit(p[j])));
  }
  auto split = [](Board y, int code) {
    for (int j : {0, 2}) {
      int t = code % 3;
      code /= 3;
      if (t) {
        y.play(j, 9, t == 1 ? 1 : -1);
        y.play(j, 10, t == 1 ? -1 : 1);
      }
    }
    return y;
  };
  for (int c = 0; c < 3; c++) {
    Board b = split(initial("2516262728232429"), c);
    for (int i = 1; i < 11; i++)
      for (int j = i + 1; j < 11; j++) {
        if (!b.freeMove(i, j) || (i == 2 && j == 10))
          continue;
        Board y = b;
        y.play(i, j, 1);
        int u = 9, v = 10;
        if (i == 1 && j >= 9)
          y.play(1, 7, -1);
        else {
          y.play(2, 10, -1);
          if (i == 1) {
            assert(j == 3 || j == 5 || j == 7 || j == 8);
            u = j <= 5 ? 7 : 6;
            v = u + 1;
          }
        }
        assert(solve(project(y, u, v)));
        ++count;
      }
  }
  printf("Ordinary %d entries %zu calls %lld\n", count, seen.size(), trials);
  fflush(stdout);
  seen.clear();
  string answers = "452A290A1845094518";
  for (int c = 0; c < 9; c++) {
    Board y = split(initial(stages[8].history), c);
    round317(y, "37" + answers.substr(2 * c, 2));
    assert(finish317(project(y, 0, 2)));
  }
  for (int c = 0; c < 3; c++) {
    Board y = split(initial("2516262728232429"), c);
    Board r = split(initial("251626272823"), c + 6);
    y.play(2, 10, 1);
    r.play(2, 4, 1);
    for (int j = 0; j < 11; j++)
      assert(y.s[j] == r.s[j] && y.a[j] == r.a[j]);
    if (c == 0)
      y.play(1, 7, -1);
    if (c == 1)
      y.play(3, 7, -1);
    if (c == 2)
      y.play(1, 3, -1);
    assert(finish317(project(y, 0, 2)));
  }
  printf("Strong 12 entries %zu calls %lld fixed replies %lld\n", seen.size(),
         trials, fixedResponses);
}

#define ELEVEN_BOUND
#define ORDER_19_TIES
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <sstream>
#include <string>

int digit(char c) {
  assert(('0' <= c && c <= '9') || c == 'A');
  return c == 'A' ? 10 : c - '0';
}

Board project(const Board &x, int u, int v) {
  assert(x.n == 11 && u != v && !x.freeMove(u, v));
  int p[9], n = 0, upper = x.s[u] + x.s[v];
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
  if ((u == 9 && v == 10) || (u == 4 && v == 5))
    assert(upper <= 0);
  else {
    assert(u == 0 && (v == 1 || v == 2));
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
    {"2415",
     "0925 0A25 1316 1617 1716 1816 1916 1A16 2325 2625 2725 2825 "
     "2925 2A25 3413 3513 3617 3716 3816 3913 3A13 4523 4617 4716 "
     "4816 4913 4A13 5623 5723 5823 5913 5A13 6718 6817 6916 6A16 "
     "7816 7916 7A16 8916 8A16 ",
     "25"},
    {"24152526",
     "0916 0A16 1316 1716 1816 1916 1A16 2327 2728 2827 2927 2A27 "
     "3413 3513 3623 3716 3816 3913 3A13 4523 4623 4716 4816 4913 "
     "4A13 5616 5716 5816 5913 5A13 6723 6823 6916 6A16 7816 7916 "
     "7A16 8916 8A16 ",
     "16"},
    {"241525261617",
     "0927 0A27 1318 1827 1918 1A18 2327 2827 2927 2A27 3413 3518 "
     "3618 3723 3823 3913 3A13 4518 4618 4718 4818 4913 4A13 5618 "
     "5723 5823 5918 5A18 6723 6823 6918 6A18 7823 7918 7A18 8918 "
     "8A18 ",
     "27"},
    {"2415252616172728",
     "0958 0A58 1318 1918 1A18 2358 2958 2A58 3413 3518 3618 3718 "
     "3818 3913 3A13 4518 4618 4718 4818 4913 4A13 5618 5718 5823 "
     "5918 5A18 6718 6823 6918 6A18 7823 7918 7A18 8918 8A18 ",
     "18"},
    {"24152526161727281813",
     "3423 3523 3623 3723 3823 3923 3A23 4523 4623 4723 4823 4923 "
     "4A23 5623 5723 5823 5923 5A23 6723 6823 6923 6A23 7823 7923 "
     "7A23 8923 8A23 ",
     "09 0A 19 1A 23 29 2A"},
};
const string lastBlue =
    "292A292A29292929290A1934093434343434093419343434093434";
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
  for (int t = 0; t < 3; t++) {
    Board y = initial("4517", "139A");
    if (t)
      round317(y, t == 1 ? "090A" : "0A09");
    assert(solve(project(y, 4, 5)));
  }
  printf("Additional 45 exits entries %zu calls %lld\n", seen.size(), trials);
  seen.clear();
  assert(lastBlue.size() == 54);
  int direct = 0, removed = 0;
  for (int c = 0; c < 27; c++) {
    Board x = initial(stages[4].history);
    int h = c;
    for (int i = 0; i <= 2; i++) {
      int t = h % 3;
      h /= 3;
      if (t) {
        x.play(i, 9, t == 1 ? 1 : -1);
        x.play(i, 10, t == 1 ? -1 : 1);
      }
    }
    round317(x, "23" + lastBlue.substr(2 * c, 2));
    if (c != 0 && c != 5 && c != 7) {
      assert(finish317(project(x, 0, 2)));
      ++removed;
      continue;
    }
    for (int i = 0; i < 11; i++)
      for (int j = i + 1; j < 11; j++) {
        if (!x.freeMove(i, j))
          continue;
        Board y = x;
        y.play(i, j, 1);
        if (i >= 3) {
          y.play(2, 10, -1);
          assert(goal(y, 2) || goal(y, 4));
          ++direct;
        } else {
          if (c != 0) {
            assert(i == 2 && j == 10);
            y.play(8, 9, -1);
          } else if (i == 0 && j == 9) {
            y.play(7, 8, -1);
          } else if (i == 1 && j == 9) {
            y.play(5, 6, -1);
          } else {
            assert(j == 10);
            y.play(1, 9, -1);
          }
          assert(finish317(project(y, 0, 1)));
          ++removed;
        }
      }
  }
  printf("Direct %d removed %d entries %zu calls %lld fixed replies %lld\n",
         direct, removed, seen.size(), trials, fixedResponses);
}

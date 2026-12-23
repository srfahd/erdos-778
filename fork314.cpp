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
    {"1516",
     "1718 1817 1917 1A17 2317 2417 2517 2718 2817 2917 2A17 3413 "
     "3513 3613 3713 3813 3913 3A13 4513 4613 4713 4813 4913 4A13 "
     "5613 5713 5813 5913 5A13 6713 6813 6913 6A13 7813 7913 7A13 "
     "8913 8A13 ",
     "09 0A 13 26"},
    {"15161317",
     "0926 0A26 1867 1967 1A67 2367 2418 2518 2618 2718 2818 2918 "
     "2A18 3418 3518 3618 3718 3818 3918 3A18 4518 4618 4718 4818 "
     "4918 4A18 5618 5718 5818 5918 5A18 6918 6A18 7918 7A18 8918 "
     "8A18 ",
     "67 68 78"},
    {"151613176718",
     "2423 2523 2623 2723 2823 2923 2A23 3423 3523 3623 3723 3823 "
     "3923 3A23 4523 4623 4723 4823 4923 4A23 5623 5723 5823 5923 "
     "5A23 6823 6923 6A23 7823 7923 7A23 8923 8A23 ",
     "09 0A 19 1A 23"},
    {"15162627",
     "0917 0A17 1317 1817 1917 1A17 2317 2417 2517 2817 2917 2A17 "
     "3413 3513 3613 3713 3813 3913 3A13 4513 4613 4713 4813 4913 "
     "4A13 5613 5713 5813 5913 5A13 6713 6813 6913 6A13 7813 7913 "
     "7A13 8913 8A13 ",
     "17"},
    {"151626271718",
     "2328 2428 2528 2928 2A28 3413 3513 3613 3713 3813 3913 3A13 "
     "4513 4613 4713 4813 4913 4A13 5613 5713 5813 5913 5A13 6713 "
     "6813 6913 6A13 7813 7913 7A13 8913 8A13 ",
     "09 0A 13 19 1A 28"},
    {"1516262717182823",
     "3413 3513 3613 3713 3813 3913 3A13 4513 4613 4713 4813 4913 "
     "4A13 5613 5713 5813 5913 5A13 6713 6813 6913 6A13 7813 7913 "
     "7A13 8913 8A13 ",
     "09 0A 13 19 1A 24 25 29 2A"},
    {"1516262717181319891A",
     "2423 2523 2823 2923 2A23 3423 3523 3623 3723 3823 3923 3A23 "
     "4523 4623 4723 4823 4923 4A23 5623 5723 5823 5923 5A23 6723 "
     "6823 6923 6A23 7823 7923 7A23 8A23 ",
     "09 0A 23"},
    {"15162627171813198A1A",
     "2423 2523 2823 2923 2A23 3423 3523 3623 3723 3823 3923 3A23 "
     "4523 4623 4723 4823 4923 4A23 5623 5723 5823 5923 5A23 6723 "
     "6823 6923 6A23 7823 7923 7A23 8923 ",
     "09 0A 23"},
};
const string withdrawEarly[] = {
    "2358 2478 2578 2878 2967 2A67 3478 3578 3658 3758 3867 3967 "
    "3A67 459A 469A 479A 4867 499A 4A9A 569A 579A 5867 599A 5A9A "
    "6767 6868 699A 6A9A 7878 799A 7A9A ",
    "2358 248A 258A 2878 2967 2A67 348A 358A 368A 378A 3867 3967 "
    "3A78 459A 469A 479A 4867 499A 4A9A 569A 579A 5867 599A 5A9A "
    "678A 6868 699A 6A9A 7878 799A 7A9A 898A 8A8A ",
};
const string early = "1919190A2328092823";
const string late = "1919194A244A494924191A190A24364A3534191919493434093424";
bool both(const Board &b, bool quick = false) {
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
    if (hi + lo <= 0 || goal(b, 2) || goal(b, 4)) {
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
      if (d >= 3)
        return 40000;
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
        ok = both(y, pass == 0);
      }
    if (!ok) {
      seen[k] = Unknown;
      return false;
    }
  }
  seen[k] = Passed;
  return true;
}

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
  auto split = [](Board x, int code) {
    for (int i = 0; i <= 2; i++) {
      int t = code % 3;
      code /= 3;
      if (t) {
        x.play(i, 9, t == 1 ? 1 : -1);
        x.play(i, 10, t == 1 ? -1 : 1);
      }
    }
    return x;
  };
  for (int t : {6, 7})
    for (int c = 0; c < 3; c++) {
      Board y = split(initial(stages[t].history), c);
      round317(y, "2324");
      assert(solve(project(y, 8, c == 2 || (c == 0 && t == 7) ? 10 : 9)));
      ++count;
    }
  for (int n : {0, 1}) {
    Board x = split(initial("1516262717181319"), 2 * n);
    istringstream input(withdrawEarly[n]);
    string word;
    bool covered[11][11] = {};
    while (input >> word) {
      int i = digit(word[0]), j = digit(word[1]);
      int u = digit(word[2]), v = digit(word[3]);
      assert(i < j && u < v && u > 0 && !covered[i][j]);
      covered[i][j] = true;
      Board y = x;
      round317(y, word.substr(0, 2) + "1A");
      assert(solve(project(y, u, v)));
      ++count;
    }
    for (int i = 0; i < 11; i++)
      for (int j = i + 1; j < 11; j++) {
        bool extra =
            (i == 1 && j == 10) || (n == 0 && (i == 0 || i == 8) && j >= 9);
        assert(x.freeMove(i, j) == (covered[i][j] || extra));
        assert(!covered[i][j] || !extra);
      }
  }
  for (int t : {24, 25}) {
    Board x =
        initial(t == 24 ? "15162627171828232425" : "15162627171828232524");
    Board y = initial("24152526161727281813");
    string p = t == 24 ? "0213456789A" : "0213546789A";
    for (int i = 0; i <= 10; i++) {
      assert(x.s[i] == y.s[digit(p[i])]);
      for (int j = 0; j < 11; j++)
        assert(x.freeMove(i, j) == y.freeMove(digit(p[i]), digit(p[j])));
    }
  }
  printf("Ordinary %d entries %zu calls %lld\n", count, seen.size(), trials);
  fflush(stdout);
  seen.clear();
  int total = 0;
  auto strong = [&](Board x, string w) {
    round317(x, w);
    assert(finish317(project(x, 0, 1)));
    ++total;
  };
  for (int c = 0; c < 9; c++) {
    Board x = split(initial(stages[2].history), c);
    string answer = c == 1 || c == 3 ? "8A" : c == 2 || c == 6 ? "89" : "68";
    strong(x, "23" + answer);
  }
  for (int t : {4, 5}) {
    string data = t == 4 ? early : late;
    assert(data.size() == (t == 4 ? 18 : 54));
    for (int c = 0; c < int(data.size()) / 2; c++) {
      if (c <= 2 || c == 9 || c == 11 || c == 18 || c == 19)
        continue;
      strong(split(initial(stages[t].history), c),
             "13" + data.substr(2 * c, 2));
    }
  }
  for (int c : {0, 2}) {
    Board x = split(initial("1516262717181319"), c);
    if (!c) {
      strong(x, "0928");
      strong(x, "0A09");
    }
    strong(x, c == 0 ? "1A09" : "1A23");
  }
  for (int c : {0, 2, 11, 18}) {
    Board x = split(initial("15162627171828231319"), c);
    for (int i = 0; i < 11; i++)
      for (int j = i + 1; j < 11; j++) {
        if (!x.freeMove(i, j))
          continue;
        Board y = x;
        y.play(i, j, 1);
        if (i >= 3) {
          y.play(1, 10, -1);
          assert(goal(y, 2) || goal(y, 4));
          continue;
        }
        int u = 8, v = 9;
        if (c == 0 && (i == 0 || i == 2) && j == 9) {
          y.play(1, 10, -1);
          assert(both(y));
          continue;
        }
        if (c == 2 && !(i == 2 && j == 9))
          u = 2, v = 9;
        if (c == 18 && !(i == 0 && j == 9))
          u = 0, v = 9;
        y.play(u, v, -1);
        assert(finish317(project(y, 0, 1)));
        ++total;
      }
  }
  printf("Strong %d entries %zu calls %lld fixed replies %lld\n", total,
         seen.size(), trials, fixedResponses);
}

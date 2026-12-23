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
  if (u == 9 && v == 10)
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
    {"",
     "1617 1716 1816 1A13 2316 2416 2617 2716 2816 3413 3513 3613 "
     "3713 3813 391A 3A1A 4513 4613 4713 4813 491A 4A1A 5613 5713 "
     "5813 591A 5A1A 6713 6813 691A 6A1A 7813 791A 7A1A 891A 8A1A ",
     "09 0A 13 25 29 2A"},
    {"2526",
     "1316 1716 1816 1A16 2316 2416 2716 2816 3413 3513 3613 3713 "
     "3813 391A 3A1A 4513 4613 4713 4813 491A 4A1A 5613 5713 5813 "
     "591A 5A1A 6713 6813 691A 6A1A 7813 791A 7A1A 891A 8A1A ",
     "09 0A 16 29 2A"},
    {"25261617",
     "1A18 2318 2418 2827 3413 3513 3613 3713 3813 391A 3A1A 4513 "
     "4613 4713 4813 491A 4A1A 5613 5713 5813 591A 5A1A 6713 6813 "
     "691A 6A1A 7813 791A 7A1A 891A 8A1A ",
     "09 0A 13 18 27 29 2A"},
    {"252616171318",
     "1A35 2324 241A 2728 2827 291A 2A1A 341A 351A 361A 3723 3823 "
     "391A 3A1A 451A 461A 471A 481A 491A 4A1A 561A 571A 581A 591A "
     "5A1A 671A 681A 691A 6A1A 791A 7A1A 891A 8A1A ",
     "09 0A 78"},
    {"252616171813",
     "2327 2427 2827 341A 351A 361A 371A 381A 391A 3A1A 451A 461A "
     "471A 481A 491A 4A1A 561A 571A 581A 591A 5A1A 671A 681A 691A "
     "6A1A 781A 791A 7A1A 891A 8A1A ",
     "09 0A 1A 27 29 2A"},
    {"252616172728",
     "1318 1A18 2318 2418 3413 3513 3613 3713 3813 391A 3A1A 4513 "
     "4613 4713 4813 491A 4A1A 5613 5713 5813 591A 5A1A 6713 6813 "
     "691A 6A1A 7813 791A 7A1A 891A 8A1A ",
     "09 0A 18 29 2A"},
    {"2526161727281813",
     "341A 351A 361A 371A 381A 391A 3A1A 451A 461A 471A 481A 491A "
     "4A1A 561A 571A 581A 591A 5A1A 671A 681A 691A 6A1A 781A 791A "
     "7A1A 891A 8A1A ",
     "09 0A 1A 23 24 29 2A"},
    {"25261617272818132324",
     "341A 351A 361A 371A 381A 391A 3A1A 451A 461A 471A 481A 491A "
     "4A1A 561A 571A 581A 591A 5A1A 671A 681A 691A 6A1A 781A 791A "
     "7A1A 891A 8A1A ",
     "09 0A 1A 29 2A"},
    {"25261617272818132423",
     "341A 351A 361A 371A 381A 391A 3A1A 451A 461A 471A 481A 491A "
     "4A1A 561A 571A 581A 591A 5A1A 671A 681A 691A 6A1A 781A 791A "
     "7A1A 891A 8A1A ",
     "09 0A 1A 29 2A"},
};
const string blue[] = {
    "273737372727372727372727272737273737372727273737273727",
    "364735482335353523572A450A234A454A49494523454A49094923",
    "454545363645344534452A450A3445454545454529454545094534",
    "363535353535353534372A360A3435353535343529353434093434",
};
Board initial(string moves, string base = "1415") {
  Board x(11);
  for (int i = 0; i < 11; i++)
    x.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 8; i++)
    x.play(0, i, i <= 3 ? 1 : -1);
  x.s[0] = 2;
  x.play(1, 2, 1);
  round317(x, "199A");
  round317(x, base);
  for (int i = 0; i < int(moves.size()); i += 4)
    round317(x, moves.substr(i, 4));
  return x;
}

int main() {
  auto same = [](Board x, Board y, string p) {
    for (int i = 0; i < 11; i++) {
      int a = digit(p[i]);
      assert(x.s[i] == y.s[a]);
      for (int j = 0; j < 11; j++)
        if (j != i)
          assert(x.freeMove(i, j) == y.freeMove(a, digit(p[j])));
    }
  };
  same(initial("1516", "1314"), initial("1316"), "0123546789A");
  same(initial("2425151617186835", "1314"), initial("2526161713187836"),
       "0123567489A");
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
      assert(w[3] < '9' || w.substr(2) == "1A");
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
  seen.clear();
  int rows[] = {0, 2, 3};
  for (int i = 0; i < 4; i++) {
    int index[] = {4, 6, 7, 8};
    Board x = initial(stages[index[i]].history);
    assert(blue[i].size() == 54);
    for (int code = 0; code < 27; code++) {
      Board y = x;
      int h = code;
      for (int j : rows) {
        int state = h % 3;
        h /= 3;
        if (state) {
          y.play(j, 9, state == 1 ? 1 : -1);
          y.play(j, 10, state == 1 ? -1 : 1);
        }
      }
      round317(y, string("1A") + blue[i].substr(2 * code, 2));
      if (!finish317(project(y, 0, i >= 2 ? 2 : 1))) {
        fprintf(stderr, "Failed %d %d\n", i, code);
        abort();
      }
    }
    printf("Group %d entries %zu calls %lld fixed replies %lld\n", i,
           seen.size(), trials, fixedResponses);
    fflush(stdout);
  }
}

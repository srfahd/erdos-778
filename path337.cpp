#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <sstream>
#include <string>

// Case 337, starting with 39/9A. A means 10.
const string path[] = {"1315", "3536", "1617", "3738", "1814", "343A", "2324"};
const string ignored[] = {"012", "0125", "01", "01", "01", "01", "01"};
const string exits[] = {
    "1413 1513 1613 1713 1813 2423 2523 2623 2723 2823 3435 3534 3634 "
    "3734 3834 3A14 4513 4613 4713 4813 5613 5713 5813 6713 6813 7813",
    "1416 1614 1714 1814 2334 2416 2523 2614 2714 2814 3435 3634 3734 "
    "3834 3A34 4523 4617 4716 4816 5623 5723 5823 6714 6814 7814",
    "1416 1714 1814 2334 2416 2516 2623 2716 2816 3437 3734 3834 3A34 "
    "4514 4617 4714 4814 5623 5714 5814 6714 6814 7814",
    "1418 1814 2334 2418 2514 2614 2723 2814 3437 3834 3A34 4518 4618 "
    "4718 4814 5614 5723 5814 6723 6814 7814",
    "1418 2334 2418 2518 2618 2718 2823 3458 3A34 4518 4618 4718 4818 "
    "5618 5718 5823 6718 6823 7823",
    "2334 2423 2523 2623 2723 2823 3A34 4523 4623 4723 4823 5623 "
    "5723 5823 6723 6823 7823",
    "2423 2523 2623 2723 2823 4523 4623 4723 4823 5623 5723 5823 6723 6823 "
    "7823"};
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
    assert(u == 0 && v == 1 && x.s[3] == 4 && !x.a[3]);
    for (int i : {u, v})
      assert(x.s[i] + countBits(x.a[i]) <= 4);
  }
  return b;
}

void round337(Board &x, string moves) {
  assert(moves.size() == 4 && moves[0] < moves[1] && moves[2] < moves[3]);
  x.play(digit(moves[0]), digit(moves[1]), 1);
  x.play(digit(moves[2]), digit(moves[3]), -1);
}

bool finish337(const Board &b, bool quick = false) {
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
  // Optional rejection only. If Red can establish a floor of -2
  // with 3 already fixed at four we need a different blue move.
  for (int i = 0; i < n; i++) {
    Board x = b;
    x.play(rs[i].i, rs[i].j, 1);
    bool eligible = true;
    for (int j = 0; j < x.n; ++j) {
      x.s[j] += 2;
      if (x.s[j] < 0)
        eligible = false;
    }
    if (eligible && x.fixed()) {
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
        ok = finish337(y, pass == 0);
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
  Board x(11);
  for (int i = 0; i < 11; i++)
    x.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 8; i++)
    x.play(0, i, i <= 3 ? 1 : -1);
  x.s[0] = 2;
  x.play(1, 2, 1);
  round337(x, "399A");

  for (int k = 0; k < 7; k++) {
    bool covered[11][11] = {};
    auto mark = [&](int i, int j) {
      assert(i < j && !covered[i][j] && x.freeMove(i, j));
      covered[i][j] = true;
    };
    int total = 0;
    auto check = [&](Board y) {
      assert(solve(project(y, 9, 10)));
      ++total;
    };
    mark(digit(path[k][0]), digit(path[k][1]));
    if (k == 0)
      mark(2, 3); // swap 1,2
    for (int i : {0, 1, 2, 4, 5, 6, 7, 8})
      for (int j : {9, 10}) {
        mark(i, j);
        if (ignored[k].find(char('0' + i)) != string::npos)
          continue;
        Board y = x;
        y.play(i, j, 1);
        if (k < 6)
          y.play(3, 10, -1);
        else
          y.play(2, 3, -1);
        check(y);
      }
    istringstream words(exits[k]);
    string item;
    while (words >> item) {
      Board y = x;
      round337(y, item);
      mark(digit(item[0]), digit(item[1]));
      check(y);
    }
    for (int i = 0; i < 11; i++)
      for (int j = i + 1; j < 11; j++)
        assert(covered[i][j] == x.freeMove(i, j));
    round337(x, path[k]);
    printf("Stage %d exits %d entries %zu calls %lld\n", k, total, seen.size(),
           trials);
    fflush(stdout);
  }

  seen.clear();
  for (int code = 0; code < 81; code++) {
    Board y = x;
    int a = code;
    for (int i : {0, 1, 2, 5}) {
      int state = a % 3;
      a /= 3;
      if (state) {
        y.play(i, 9, state == 1 ? 1 : -1);
        y.play(i, 10, state == 1 ? -1 : 1);
      }
    }
    assert(finish337(project(y, 0, 1)));
  }
  printf("81 endings. Entries %zu calls %lld fixed replies %lld\n", seen.size(),
         trials, fixedResponses);
}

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
    assert(u == 0 && v == 2);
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
  // Optional rejection only. If Red can establish a floor of -2
  // the surviving minimum cannot be forced down to -4.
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

const string path[] = {"2425", "1516", "2627", "1718", "2823"};
const string special[] = {"",
                          "1315 1415 1615 1715 1815 1A13 2315 2615 2715 2815",
                          "1317 1417 1718 1817 1A13 2317 2718 2817",
                          "1317 1417 1817 1A13 2317 2817",
                          "1358 1458 1A13 2328",
                          "",
                          "",
                          "",
                          "",
                          ""};

int exits[10], finals, blueTrials;
void ordinary(Board x, int k) {
  bool covered[11][11] = {};
  auto mark = [&](int i, int j) {
    assert(i < j && x.freeMove(i, j) && !covered[i][j]);
    covered[i][j] = true;
  };
  auto check = [&](Board y) {
    assert(solve(project(y, 9, 10)));
    ++exits[k];
  };
  if (k == 0) {
    mark(1, 3); // open
    for (int j = 4; j <= 8; j++)
      mark(1, j); // open
    mark(1, 10);  // open
    mark(2, 3);   // path337
    for (int j = 5; j <= 8; j++)
      mark(2, j); // same as 24
  }
  if (k < 5)
    mark(digit(path[k][0]), digit(path[k][1]));
  else {
    if (x.freeMove(1, 3))
      mark(1, 3);
    if (x.freeMove(1, 4))
      mark(1, 4);
    if (x.freeMove(1, 10))
      mark(1, 10);
  }
  for (int i : {0, 2, 3, 4, 5, 6, 7, 8})
    for (int j : {9, 10}) {
      mark(i, j);
      if (i == 0 || i == 2 || (k == 0 && i == 3) || k >= 8)
        continue;
      Board y = x;
      y.play(i, j, 1);
      y.play(1, 10, -1);
      check(y);
    }
  for (int i = 3; i <= 8; i++)
    for (int j = i + 1; j <= 8; j++) {
      mark(i, j);
      Board y = x;
      y.play(i, j, 1);
      y.play(1, k == 6 || k == 7 ? 10 : k == 9 ? 4 : 3, -1);
      check(y);
    }
  string item;
  istringstream words(special[k]);
  while (words >> item) {
    mark(digit(item[0]), digit(item[1]));
    Board y = x;
    round317(y, item);
    check(y);
  }
  for (int i = 0; i < 11; i++)
    for (int j = i + 1; j < 11; j++)
      assert(x.freeMove(i, j) == covered[i][j]);
  printf("Stage %d exits %d entries %zu calls %lld\n", k, exits[k], seen.size(),
         trials);
  fflush(stdout);
}
bool exceptional(Board x) {
  return !x.freeMove(3, 9) && (x.freeMove(0, 9) != x.freeMove(2, 9)) &&
         abs(x.s[9]) == 2;
}

void last(Board y, int a, int b) {
  y.play(a, b, 1);
  ++finals;
  for (int i = 0; i <= 10; i++)
    for (int j = i + 1; j <= 10; j++)
      if (y.freeMove(i, j)) {
        Board x = y;
        x.play(i, j, -1);
        ++blueTrials;
        if (finish317(project(x, 0, 2)))
          return;
      }
  fprintf(stderr, "Unverified red %d %d\n", a, b);
  abort();
}

int main() {
  Board x(11);
  for (int i = 0; i < 11; i++)
    x.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 8; i++)
    x.play(0, i, i <= 3 ? 1 : -1);
  x.s[0] = 2;
  x.play(1, 2, 1);
  round317(x, "199A");
  for (int k = 0; k < 5; k++) {
    ordinary(x, k);
    round317(x, path[k]);
  }
  ordinary(x, 5);
  for (int k = 6; k < 10; k++) {
    Board y = x;
    round317(y, k == 6 ? "1314" : k == 7 ? "1413" : k == 8 ? "1A14" : "1A13");
    ordinary(y, k);
  }
  seen.clear();
  for (int code = 0; code < 27; code++) {
    Board y = x;
    int a = code;
    for (int i : {0, 2, 3}) {
      int state = a % 3;
      a /= 3;
      if (state) {
        y.play(i, 9, state == 1 ? 1 : -1);
        y.play(i, 10, state == 1 ? -1 : 1);
      }
    }
    for (string pair : {"1314", "1413"}) {
      Board z = y;
      round317(z, pair);
      last(z, 1, 10);
    }
    bool ex = exceptional(y);
    round317(y, ex ? "1A13" : "1A14");
    last(y, 1, ex ? 4 : 3);
    for (int i : {0, 2, 3, 4, 5, 6, 7, 8})
      for (int j : {9, 10})
        if (y.freeMove(i, j)) {
          if (!ex && i <= 3) {
            Board z = y;
            z.play(i, j, 1);
            z.play(i, 19 - j, -1);
            if (!exceptional(z))
              continue;
          }
          last(y, i, j);
        }
    printf("Code %d, finals %d replies %d entries %zu calls %lld\n", code,
           finals, blueTrials, seen.size(), trials);
    fflush(stdout);
  }
  printf("Fixed replies %lld\n", fixedResponses);
}

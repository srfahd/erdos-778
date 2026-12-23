#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <sstream>
#include <string>

int label(char c) {
  assert(('0' <= c && c <= '9') || c == 'A');
  return c == 'A' ? 10 : c - '0';
}
bool close256(const Board &x) {
  Option replies[Board::maxMoves];
  int m = choices(x, replies, true);
  for (int j = 0; j < m; ++j) {
    Board y = x;
    y.play(replies[j].i, replies[j].j, -1);
    if (goal(y, 4))
      return true;
  }
  return false;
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
  assert(upper <= 0);
  return b;
}

long long nodes = 0;
Board after256(string history) {
  Board b(11);
  for (int i = 0; i < 11; ++i)
    b.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 6; ++i)
    b.play(0, i, i <= 2 ? 1 : -1);
  b.s[0] = 2;
  b.play(1, 2, 1);
  b.play(9, 10, 1);
  b.play(5, 6, -1);
  assert(history.size() % 4 == 0);
  for (int i = 0; i < history.size(); i += 2)
    b.play(label(history[i]), label(history[i + 1]), i % 4 == 0 ? 1 : -1);
  return b;
}
int priority256(const Board &b, int i) {
  int d = b.s[i], tight = 0, lows = 0;
  for (int j = 0; j < 11; ++j)
    if (b.freeMove(i, j)) {
      tight += b.s[j] == -2;
      lows += b.s[j] == -1;
    }
  if (d >= 5)
    return 500000;
  if (d <= -3)
    return 300000;
  if (d == -2)
    return 100000 + 100 * countBits(b.a[i]);
  if (d == -1)
    return 20000 + tight * 2000 + lows;
  if (d == 0)
    return 8000 + tight * 2000 + lows;
  return d * 400;
}
unordered_map<Key, bool, Hash> memo;
constexpr int limit256 = 2;
bool bound256(const Board &b) {
  ++nodes;
  Key k = b.key(true);
  auto it = memo.find(k);
  if (it != memo.end())
    return it->second;
  int lo = 30, hi = -30;
  for (int i = 0; i < 11; i++) {
    int u = b.s[i] + countBits(b.a[i]);
    lo = min(lo, u);
    hi = max(hi, u);
    if (b.s[i] > 4)
      return false;
  }
  if (max(4, hi) + lo <= 0 || goal(b, 4))
    return memo[k] = true;

  for (int u = 0; u < 11; ++u) {
    int avail = 4 - b.s[u];
    for (int v = 0; v < 11; ++v)
      if (b.s[v] == 4 && b.freeMove(u, v))
        --avail;
    if (avail < 0)
      return memo[k] = false;
  }
  Option red[66], blue[66];
  int n = choices(b, red, false);
  if (!n)
    return false;
  for (int i = 0; i < n; ++i) {
    Board x = b;
    x.play(red[i].i, red[i].j, 1);
    if (close256(x))
      continue;
    int m = 0;
    for (int j = 0; j < 11; ++j)
      for (int l = 0; l < j; ++l)
        if (x.freeMove(j, l)) {
          bool ok = true;
          for (int h = 0; h < 11; ++h)
            if (h != j && h != l && x.s[h] > 4)
              ok = false;
          if (ok)
            blue[m++] = {priority256(x, j) + priority256(x, l), j, l};
        }
    sort(blue, blue + m);
    bool found = false;
    for (int j = 0; j < min(limit256, m) && !found; ++j) {
      Board y = x;
      y.play(blue[j].i, blue[j].j, -1);
      found = bound256(y);
    }
    if (!found)
      return memo[k] = false;
  }
  return memo[k] = true;
}
int main() {
  assert(solve(project(after256("3426"), 3, 4)));
  assert(solve(project(after256("35463626"), 3, 5)));
  printf("withdrawn %zu %lld %lld\n", seen.size(), trials, fixedResponses);
  fflush(stdout);
  int direct = 0, later = 0, adaptive = 0, dependent = 0, open = 0;
  for (string s : {"0735", "0935", "1345", "1536", "1735", "1935", "3546",
                   "3745", "3945", "5736", "5936", "7835", "7935"}) {
    Board x = after256(s);
    for (int i = 0; i < 11; ++i)
      for (int j = i + 1; j < 11; ++j)
        if (x.freeMove(i, j)) {
          Board y = x;
          y.play(i, j, 1);
          if ((s == "1536" || s == "5736" || s == "5936" || s == "3546") &&
              (i == 6 || j == 6)) {
            if (s == "3546") {
              ++dependent;
              continue;
            }
            if (i == 4) {
              y.play(3, 5, -1);
              if (s != "5736") {
                assert(bound256(y));
                ++adaptive;
              } else {
                for (int p = 0; p < 11; ++p)
                  for (int q = p + 1; q < 11; ++q)
                    if (y.freeMove(p, q)) {
                      Board z = y;
                      z.play(p, q, 1);
                      if (p == 3 && q == 8) {
                        ++open;
                        continue;
                      }
                      if (p != 3 && q != 3) {
                        assert(close256(z));
                        ++later;
                      } else {
                        z.play(3, 8, -1);
                        assert(bound256(z));
                        ++adaptive;
                      }
                    }
              }
            } else {
              y.play(4, 6, -1);
              for (int p = 0; p < 11; ++p)
                for (int q = p + 1; q < 11; ++q)
                  if (y.freeMove(p, q)) {
                    Board z = y;
                    z.play(p, q, 1);
                    assert(close256(z));
                    ++later;
                  }
            }
          } else {
            assert(close256(y));
            ++direct;
          }
        }
    if (s == "7935")
      assert(direct == 544 && later == 791 && adaptive == 8 && dependent == 7 &&
             open == 1);
    printf("%s %d %d %d %d %d %lld %lld\n", s.c_str(), direct, later, adaptive,
           dependent, open, nodes, fixedResponses);
    fflush(stdout);
  }
}

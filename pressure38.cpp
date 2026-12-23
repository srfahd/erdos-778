#define ELEVEN_BOUND
#define main unused_reader
#include "replay15.cpp"
#undef main
#include <array>
#include <set>

using Scores = array<int, 8>;
const int high[] = {0, 1, 2, 4, 7, 8, 9, 10};
const int low[] = {3, 5, 6};
set<Scores> profiles, good;
unordered_map<Key, bool, Hash> responses8;
unordered_map<int, bool> pressure;
int code[11][11];

Board root38() {
  Board b(11);
  for (int i = 0; i < 11; ++i)
    b.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 6; ++i)
    b.play(0, i, i <= 2 ? 1 : -1);
  b.s[0] = 2;
  b.play(1, 2, 1);
  b.play(9, 10, 1);
  b.play(5, 6, -1);
  b.play(5, 7, 1);
  b.play(3, 6, -1);
  b.play(4, 6, 1);
  b.play(3, 5, -1);
  b.play(3, 8, 1);
  return b;
}

Scores scores(const Board &b) {
  Scores s;
  for (int i = 0; i < 8; ++i)
    s[i] = b.s[high[i]];
  for (int i : {1, 4, 6})
    if (s[i] > s[i + 1])
      swap(s[i], s[i + 1]);
  return s;
}

// Bob next. Alice needs all scores at least 2-t and one at least t.
bool goal38(const Board &b) {
  for (int t : {4, 6, 8})
    for (int i = 0; i < 8; ++i)
      if (b.s[i] >= t) {
        Board a = b;
        for (int j = 0; j < 8; ++j)
          a.s[j] += t - 2;
        a.s[i] -= 2 * t - 2;
        if (a.fixed())
          return true;
      }
  return false;
}

struct Option38 {
  int priority, i, j;
  bool operator<(const Option38 &x) const {
    if (priority != x.priority)
      return priority > x.priority;
    if (i != x.i)
      return i < x.i;
    return j < x.j;
  }
};

bool red(const Board &b, int depth = 0) {
  Key k = b.key(true);
  auto it = responses8.find(k);
  if (it != responses8.end())
    return it->second;
  int choices = 0;
  for (int i = 0; i < 8; ++i)
    for (int j = 0; j < i; ++j)
      if (b.freeMove(i, j)) {
        ++choices;
        Board u = b;
        u.play(i, j, -1);
        auto rank = [&](int v) {
          int x = u.s[v];
          return x <= -3   ? 500
                 : x >= 3  ? 200
                 : x == -2 ? 140
                 : x >= 2  ? 100
                           : 10;
        };
        Option38 options[28];
        int n = 0;
        for (int a = 0; a < 8; ++a)
          for (int c = 0; c < a; ++c)
            if (u.freeMove(a, c))
              options[n++] = {rank(a) + rank(c), a, c};
        sort(options, options + n);
        bool hit = false;
        for (int p = 0; p < n && !hit; ++p) {
          Board v = u;
          v.play(options[p].i, options[p].j, 1);
          hit = goal38(v);
        }
        if (depth < 3)
          for (int p = 0; p < min(10, n) && !hit; ++p) {
            Board v = u;
            v.play(options[p].i, options[p].j, 1);
            hit = red(v, depth + 1);
          }
        if (!hit)
          return responses8[k] = false;
      }
  assert(choices == 23 - 2 * depth);
  return responses8[k] = true;
}

void generate(const Board &b, int k = 0) {
  if (k == 3) {
    for (int i : low)
      assert(!b.a[i] && b.s[i] == -2);
    Scores s = scores(b);
    if (!profiles.insert(s).second)
      return;
    Board a(8);
    for (int i = 0; i < 8; ++i) {
      a.s[i] = s[i];
      for (int j = 0; j < i; ++j)
        if (b.freeMove(high[i], high[j]))
          a.flip(i, j);
    }
    for (int i = 0; i < 8; ++i)
      assert(!a.single(i));
    if (red(a))
      good.insert(s);
    return;
  }
  int i = low[k], f = b.a[i];
  assert(countBits(f) == 6);
  for (int r = f; r; r = (r - 1) & f)
    if (countBits(r) == 3) {
      Board c = b;
      for (int j : high)
        if ((f >> j) & 1)
          c.play(i, j, (r >> j) & 1 ? 1 : -1);
      generate(c, k + 1);
    }
}

bool force(const Board &b, int key = 0) {
  auto it = pressure.find(key);
  if (it != pressure.end())
    return it->second;
  bool done = true;
  for (int i : low)
    for (int j : high)
      if (b.freeMove(i, j)) {
        done = false;
        bool hit = false;
        for (int v : high)
          if (v != j && b.freeMove(i, v)) {
            Board c = b;
            c.play(i, j, -1);
            c.play(i, v, 1);
            if (force(c, key + code[i][j] + 2 * code[i][v])) {
              hit = true;
              break;
            }
          }
        if (!hit)
          return pressure[key] = false;
      }
  return pressure[key] = !done || good.count(scores(b));
}

int main() {
  Board b = root38();
  int power = 1;
  for (int i : low)
    for (int j : high)
      if (b.freeMove(i, j)) {
        code[i][j] = power;
        power *= 3;
      }
  assert(power == 387420489);
  generate(b);
  assert(force(b));
  printf("%zu profiles %zu certified %zu open %zu low %lld fixed\n",
         profiles.size(), good.size(), responses8.size(), pressure.size(),
         fixedResponses);
}

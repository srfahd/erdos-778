#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#ifdef NDEBUG
#error Assertions required
#endif
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
using namespace std;

namespace exact {
using Scores = array<int, 7>;
using Key = unsigned long long;

// A repeated index indicates one single.
pair<int, int> edges[20];
static Key memo[1u << 24];
static unsigned long long visits = 0;

bool win(int free, const Scores &s) {
  Key k = free;
  for (int d : s) {
    assert(-16 <= d && d < 16);
    k = (k << 5) | (d + 16);
  }
  auto &slot = memo[(k * 0x9e3779b97f4a7c15ull) >> 40];
  if (slot && slot / 2 == k)
    return (slot & 1);
  auto save = [&](bool ok) {
    slot = 2 * k + ok;
    return ok;
  };
  ++visits;
  if (!free)
    return save(*min_element(s.begin(), s.end()) +
                    *max_element(s.begin(), s.end()) <=
                0);
  bool red = __builtin_popcount(free) % 2 == 0;
  int d = red ? 1 : -1;
  int w[7];
  for (int i = 0; i < 7; ++i)
    w[i] = s[i] < -2 ? 100 : s[i] > 2 ? 50 : abs(s[i]) * 10 + d * s[i];
  pair<int, int> order[20];
  int n = 0;
  for (int m = free; m; m &= m - 1) {
    int i = __builtin_ctz(m);
    auto [a, b] = edges[i];
    order[n++] = {w[a] + (a == b ? 0 : w[b]), i};
  }
  sort(order, order + n);
  while (n > 0) {
    int i = order[--n].second;
    auto [a, b] = edges[i];
    Scores h = s;
    h[a] += d;
    if (b != a)
      h[b] += d;
    bool child = win(free ^ (1 << i), h);
    if (red && !child)
      return save(false);
    if (!red && child)
      return save(true);
  }
  return save(red);
}

void check(const Board &x, string reply, string removed, Scores expected,
           int count) {
  memset(memo, 0, sizeof(memo));
  visits = 0;
  auto label = [](char c) {
    assert(c >= '0' && c <= '9');
    return c - '0';
  };
  assert(reply.size() == 4 && removed.size() == 4);
  Board b = x;
  b.play(label(reply[0]), label(reply[1]), 1);
  b.play(label(reply[2]), label(reply[3]), -1);
  int a = label(removed[0]), h = label(removed[1]);
  int c = label(removed[2]), d = label(removed[3]);
  assert(!b.freeMove(a, h) && !b.freeMove(c, d));
  int crossings = 0;
  for (int i : {a, h})
    for (int j : {c, d})
      crossings += b.freeMove(i, j);
  assert(crossings == 0 || crossings == 2);
  int v[7], left = 0;
  for (int i = 0; i < 11; ++i) {
    assert(!b.single(i));
    if (i != a && i != h && i != c && i != d) {
      assert(left < 7);
      v[left++] = i;
    }
  }
  assert(left == 7);
  int first = b.s[a] + b.s[h], second = b.s[c] + b.s[d];
  Scores s;
  int n = 0;
  for (int i = 0; i < 7; ++i) {
    int u = v[i];
    s[i] = b.s[u];
    bool link1 = b.freeMove(a, u) != b.freeMove(h, u);
    bool link2 = b.freeMove(c, u) != b.freeMove(d, u);
    first += link1;
    second += link2;
    assert(!link1 || !link2);
    for (int j = i; j < 7; ++j) {
      if (i == j ? !(link1 || link2) : !b.freeMove(u, v[j]))
        continue;
      assert(n < 20);
      edges[n++] = {i, j};
    }
  }
  assert(first == 0 && second == 0);
  assert(s == expected && n == count && n % 2 == 0);
  assert(win((1 << n) - 1, s));
  printf("%s moves %d visits %llu\n", reply.c_str(), n, visits);
}
} // namespace exact

Board start(string s) {
  Board x(11);
  for (int i = 0; i < 11; ++i)
    x.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 6; ++i)
    x.play(0, i, i <= 2 ? 1 : -1);
  x.s[0] = 2;
  x.play(1, 2, 1);
  for (int i = 0; i < int(s.size()); i += 2)
    x.play(s[i] - '0', s[i + 1] - '0', i % 4 ? -1 : 1);
  return x;
}

bool direct(Board y) {
  Option replies[Board::maxMoves];
  int m = choices(y, replies, true);
  for (int i = 0; i < m; ++i) {
    Board z = y;
    z.play(replies[i].i, replies[i].j, -1);
    if (goal(z, 4))
      return true;
  }
  return false;
}

int main() {
  Board x = start("1756151667364613");
  Board z = start("1756151636466714");
  int p[] = {0, 1, 2, 4, 3, 5, 6, 7, 8, 9, 10};
  int done = 0, rest = 0;
  for (int i = 0; i < 11; ++i) {
    assert(x.s[i] == z.s[p[i]] && !x.single(i) && !z.single(p[i]));
    for (int j = 0; j < i; ++j) {
      assert(x.freeMove(i, j) == z.freeMove(p[i], p[j]));
      if (!x.freeMove(i, j))
        continue;
      if (i == 3 || j == 3) {
        ++rest;
        continue;
      }
      Board y = x;
      y.play(i, j, 1);
      assert(direct(y));
      ++done;
    }
  }
  assert(done == 33 && rest == 7);
  printf("Direct %d fixed replies %lld\n", done, fixedResponses);
  fflush(stdout);
  exact::check(x, "2326", "2306", {2, 0, -1, 2, 0, 0, 0}, 20);
  exact::check(x, "3425", "3405", {2, 1, -2, 2, 0, 0, 0}, 18);
  exact::check(x, "3707", "3706", {2, 2, 0, -1, 0, 0, 0}, 20);
  exact::check(x, "3524", "1624", {2, -2, 0, 2, 0, 0, 0}, 18);
  exact::check(x, "3824", "1624", {2, -2, -1, 2, 1, 0, 0}, 18);
}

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

void check(string path, string order, Scores expected, int count) {
  memset(memo, 0, sizeof(memo));
  visits = 0;
  int score[11] = {};
  bool used[11][11] = {};
  auto play = [&](int a, int b, int d) {
    assert(a < b && !used[a][b]);
    used[a][b] = used[b][a] = true;
    score[a] += d;
    score[b] += d;
  };
  for (int i = 1; i <= 6; ++i)
    play(0, i, i <= 2 ? 1 : -1);
  score[0] = 2;
  play(1, 2, 1);
  auto label = [](char c) {
    assert(c == 'A' || ('0' <= c && c <= '9'));
    return c == 'A' ? 10 : c - '0';
  };
  assert(path.size() % 4 == 0 && order.size() == 4);
  for (int i = 0; i < int(path.size()); i += 2)
    play(label(path[i]), label(path[i + 1]), i % 4 ? -1 : 1);

  bool live[11];
  fill(live, live + 11, true);
  bool single[11] = {};
  for (int j = 0; j < 4; j += 2) {
    int a = label(order[j]), b = label(order[j + 1]);
    assert(a != b && live[a] && live[b] && used[a][b]);
    assert(!single[a] && !single[b]);
    live[a] = live[b] = false;
    int upper = score[a] + score[b];
    for (int i = 0; i < 11; ++i)
      if (live[i] && used[a][i] != used[b][i]) {
        ++upper;
        // Two singles at the same survivor are split against one another.
        single[i] = !single[i];
      }
    assert(upper <= 0);
  }
  int v[7], left = 0;
  for (int i = 0; i < 11; ++i)
    if (live[i])
      v[left++] = i;
  assert(left == 7);
  Scores s;
  int n = 0;
  for (int i = 0; i < 7; ++i) {
    s[i] = score[v[i]];
    for (int j = i; j < 7; ++j) {
      if (i == j ? !single[v[i]] : used[v[i]][v[j]])
        continue;
      assert(n < 20);
      edges[n++] = {i, j};
    }
  }
  assert(s == expected && n == count && n % 2 == 0);
  assert(win((1 << n) - 1, s));
  printf("%s moves %d visits %llu\n", path.c_str(), n, visits);
}

int main() {
  check("9A5657364616", "0657", {1, 2, -2, 0, 0, 1, 1}, 20);
  check("9A5635466778", "3578", {2, 2, 2, -2, -2, 1, 1}, 14);
  check("9A5635466878", "3578", {2, 2, 2, -2, -2, 1, 1}, 14);
}

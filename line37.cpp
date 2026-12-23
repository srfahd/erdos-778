#ifdef NDEBUG
#error Assertions required
#endif
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <unordered_map>
#include <utility>
using namespace std;

using Scores = array<int, 7>;
using Key = unsigned long long;

// A repeated index indicates one single.
pair<int, int> edges[18];
unordered_map<Key, bool> memo;

bool win(int free, const Scores &s) {
  Key k = free;
  for (int d : s) {
    assert(-16 <= d && d < 16);
    k = (k << 5) | (d + 16);
  }
  auto it = memo.find(k);
  if (it != memo.end())
    return it->second;
  if (!free)
    return memo[k] = (*min_element(s.begin(), s.end()) +
                          *max_element(s.begin(), s.end()) <=
                      0);
  bool red = __builtin_popcount(free) % 2 == 0;
  int d = red ? 1 : -1;
  int w[7];
  for (int i = 0; i < 7; ++i)
    w[i] = s[i] < -2 ? 100 : s[i] > 2 ? 50 : abs(s[i]) * 10 + d * s[i];
  pair<int, int> order[18];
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
      return memo[k] = false;
    if (!red && child)
      return memo[k] = true;
  }
  return memo[k] = red;
}

int main() {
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
  string path = "9A565736463538493716";
  auto label = [](char c) {
    assert(c == 'A' || ('0' <= c && c <= '9'));
    return c == 'A' ? 10 : c - '0';
  };
  for (int i = 0; i < int(path.size()); i += 2)
    play(label(path[i]), label(path[i + 1]), i % 4 ? -1 : 1);

  assert(used[0][6] && score[0] + score[6] == -1);
  for (int i = 1; i <= 10; ++i)
    if (i != 6)
      assert((used[0][i] != used[6][i]) == (i == 2));
  assert(!used[2][6]);
  assert(used[5][7] && score[5] + score[7] == 0);

  int v[] = {1, 2, 3, 4, 8, 9, 10};
  Scores s;
  int n = 0;
  for (int i = 0; i < 7; ++i) {
    assert(used[5][v[i]] == used[7][v[i]]);
    s[i] = score[v[i]];
    for (int j = i; j < 7; ++j) {
      if (i == j ? v[i] != 2 : used[v[i]][v[j]])
        continue;
      assert(n < 18);
      edges[n++] = {i, j};
    }
  }
  assert(n == 18 && win((1 << 18) - 1, s));
  printf("Entries %zu\n", memo.size());
}

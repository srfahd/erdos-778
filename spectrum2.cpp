#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <unordered_map>
using namespace std;
using U = uint64_t;
struct Game {
  int n, m;
  array<int, 8> sign{}, free_row{};
  int src[28], dst[28], edge[8]{};
  unordered_map<U, bool> cache;
  Game(int N) : n(N), m(0) {
    for (int b = 1; b < n; b++)
      for (int a = 0; a < b; a++) {
        src[m] = a;
        dst[m] = b;
        edge[a] |= 1 << m;
        edge[b] |= 1 << m;
        m++;
        free_row[a] |= 1 << b;
        free_row[b] |= 1 << a;
      }
  }
  bool target(int red) {
    int d[8];
    for (int i = 0; i < n; ++i)
      d[i] = 2 * __builtin_popcount(edge[i] & red) + 1 - n;
    sort(d, d + n);
    if (d[0] + d[n - 1] > 0)
      return false;
    int extras = 0;
    for (int i = 0; i < n / 2; ++i) {
      int z = d[i] + d[n - 1 - i];
      if (z == 2)
        ++extras;
      else if (z)
        return false;
    }
    return extras == (m & 1) && (!(n & 1) || d[n / 2] == 0);
  }
  U sortkey() {
    array<pair<U, int>, 8> order;
    for (int i = 0; i < n; ++i) {
      U keyvalue = ((sign[i] + 8) * 8 + __builtin_popcount(free_row[i]));
      keyvalue <<= 48;
      int neighbors = free_row[i];
      while (neighbors) {
        int j = __builtin_ctz(neighbors);
        neighbors -= 1 << j;
        keyvalue += U(1) << (3 * (sign[j] + 8));
      }
      order[i] = {keyvalue, i};
    }
    sort(order.begin(), order.begin() + n);
    U key = 0;
    for (int a = 0; a < n; ++a)
      key = key * 16 + sign[order[a].second] + 8;
    for (int a = 0; a < n; ++a)
      for (int b = a + 1; b < n; ++b)
        key = key * 2 + ((free_row[order[a].second] >> order[b].second) & 1);
    return key;
  }
  bool solve(int rest, int red) {
    if (!rest)
      return target(red);
    U key = sortkey();
    auto it = cache.find(key);
    if (it != cache.end())
      return it->second;
    int col = (__builtin_popcount(rest) % 2 == m % 2) ? 1 : -1;
    bool legal = col == 1;
    for (int f = rest; f; f &= f - 1) {
      int q = __builtin_ctz(f), a = src[q], b = dst[q];
      free_row[a] ^= 1 << b;
      free_row[b] ^= 1 << a;
      sign[a] += col;
      sign[b] += col;
      bool r = solve(rest ^ (1 << q), red + (col == 1 ? (1 << q) : 0));
      sign[a] -= col;
      sign[b] -= col;
      free_row[a] ^= 1 << b;
      free_row[b] ^= 1 << a;
      if (legal != r) {
        legal = r;
        break;
      }
    }
    cache[key] = legal;
    return legal;
  }
};
int main() {
  for (int n = 4; n <= 8; n++) {
    Game g(n);
    bool x = g.solve((1 << g.m) - 1, 0);
    printf("%d %d %zu\n", n, x, g.cache.size());
    fflush(stdout);
  }
}

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <ctime>
using namespace std;
#ifndef ORDER
#define ORDER 8
#endif
constexpr int n = ORDER, total = n * (n - 1) / 2;
static_assert(n >= 4 && n <= 8);
using mask = uint32_t;
using wide = uint64_t;
struct Edge {
  int u, v;
};
Edge edges[total];
mask star[n];
int indexof[n][n], d[n];
const int W = 24;
// The sorted labels need not be canonical. Equal keys imply isomorphism.
wide table[1 << W]; // key fits in 60 bits
long long calls, misses;
bool good() {
  int s[n];
  copy(d, d + n, s);
  sort(s, s + n);
  if (s[0] + s[n - 1] > 0)
    return false;
#ifdef TAIL
  constexpr int small = 1 + n % 2;
  for (int i = 0; i < n; ++i)
    if (s[n - 1 - i] > small && s[i] + s[n - 1 - i] > 0)
      return false;
  return true;
#elif ORDER == 7 || ORDER == 6
  for (int i = 0; i < n; ++i)
    for (int j = i + 1; j < n; ++j)
      if (s[i] + s[j] == 2) {
        int l = 0, r = n - 1;
        bool ok = true;
        while (l <= r) {
          if (l == i || l == j) {
            ++l;
            continue;
          }
          if (r == i || r == j) {
            --r;
            continue;
          }
          if (s[l] + s[r] != 0) {
            ok = false;
            break;
          }
          ++l;
          --r;
        }
        if (ok)
          return true;
      }
  return false;
#else
  for (int i = 0; i < n; ++i)
    if (s[i] + s[n - 1 - i])
      return false;
  return true;
#endif
}
wide key(mask a) {
  unsigned b[n] = {}, s[n] = {}, p[n];
  for (int i = 0; i < n; ++i) {
    b[i] = (1u << (d[i] + n + 7)) + __builtin_popcount(star[i] & a);
    s[i] = b[i] << 7;
  }
  for (mask f = a; f; f &= f - 1) {
    auto [u, v] = edges[__builtin_ctz(f)];
    s[u] += b[v];
    s[v] += b[u];
  }
  for (int i = 0; i < n; ++i) {
    int j = i;
    while (j && s[p[j - 1]] > s[i]) {
      p[j] = p[j - 1];
      --j;
    }
    p[j] = i;
  }
  wide k = 0;
  for (int i = 0; i < n; ++i) {
    int u = p[i];
    k = (k << 4) | (d[u] + n);
    for (int j = 0; j < i; ++j)
      k = (k << 1) | ((a >> indexof[u][p[j]]) & 1);
  }
  return k;
}
bool bob(mask a, int t) {
  if (!a)
    return good();
  if (++calls % 10000000 == 0)
    fprintf(stderr, "%lld %lld %.2f sec\n", calls, misses,
            double(clock()) / CLOCKS_PER_SEC);
  wide k = key(a);
  unsigned ix = ((k ^ (k >> 27)) * 0x9E3779B185EBCA87ULL) >> (64 - W);
  wide &entry = table[ix];
  if ((entry >> 1) == k)
    return entry & 1;
  ++misses;
  bool turn = (t % 2 == 1);
  int sign = turn ? -1 : 1;
  bool value = !turn;
  for (mask f = a; f; f &= f - 1) {
    int i = __builtin_ctz(f);
    auto [u, v] = edges[i];
    d[u] += sign;
    d[v] += sign;
    bool out = bob(a ^ (mask(1) << i), t + 1);
    d[u] -= sign;
    d[v] -= sign;
    if (out == turn) {
      value = turn;
      break;
    }
  }
  entry = 2 * k + value;
  return value;
}
int main() {
  int i = 0;
  for (int u = 0; u < n; ++u)
    for (int v = u + 1; v < n; ++v) {
      edges[i] = {u, v};
      star[u] |= mask(1) << i;
      star[v] |= mask(1) << i;
      indexof[u][v] = indexof[v][u] = i++;
    }
  bool win = bob((mask(1) << total) - 1, 0);
  printf("order %d bob %d calls %lld misses %lld %.2f sec\n", n, win, calls,
         misses, double(clock()) / CLOCKS_PER_SEC);
}

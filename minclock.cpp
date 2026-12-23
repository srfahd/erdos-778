// Delay a score of minus three at a completed blue-red round.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <tuple>
#include <unordered_map>
using namespace std;
using K = __uint128_t;
struct Hash {
  size_t operator()(K x) const {
    return uint64_t(x) * 0x383388a7cd7e919dULL ^
           uint64_t(x >> 64) * 0xa9d171aaa5f82eb3ULL;
  }
};
unordered_map<K, bool, Hash> memo;
long long visits, tests;
struct Move {
  int i, j, w;
};
struct B {
  int d[7] = {-1, -1, -1, -1, -1, 0, 0};
  int a[7] = {126, 125, 123, 119, 111, 95, 63};
  int out[7] = {5, 5, 5, 5, 5, 4, 6};
  int away = 10;
  K key(int r) const {
    int p[7];
    for (int i = 0; i < 7; i++)
      p[i] = i;
    auto rank = [&](int i) {
      return d[i] * 100 + out[i] * 10 + __builtin_popcount(a[i]);
    };
    sort(p, p + 7, [&](int x, int y) {
      return rank(x) < rank(y) || (rank(x) == rank(y) && x < y);
    });
    K v = 16 * r + away;
    for (int t = 0; t < 7; t++) {
      int i = p[t];
      assert(-2 <= d[i] && d[i] <= 12 && out[i] >= 0 && out[i] <= 6);
      v = v * 16 + d[i] + 2;
      v = v * 8 + out[i];
      for (int q = 0; q < t; q++)
        v = v * 2 + (a[i] >> p[q] & 1);
    }
    return v;
  }
  void take(int i, int j, int c) {
    if (i < 0) {
      assert(away);
      --away;
      return;
    }
    d[i] += c;
    if (i == j) {
      assert(out[i]);
      --out[i];
      return;
    }
    assert((a[i] >> j & 1) && (a[j] >> i & 1));
    d[j] += c;
    a[i] ^= 1 << j;
    a[j] ^= 1 << i;
  }
  int moves(Move outm[], bool red) const {
    int n = 0, need = 0;
    for (int i = 0; i < 7; i++)
      if (d[i] < -2)
        need |= 1 << i;
    assert(!need || red);
    for (int j = 0; j < 7; j++) {
      int left = need & ~(1 << j);
      if (!left && out[j])
        outm[n++] = {j, j, d[j] + 2};
      for (int i = 0; i < j; i++)
        if ((a[j] >> i & 1) && !(left & ~(1 << i)))
          outm[n++] = {i, j, d[i] + d[j]};
    }
    if (!need && away)
      outm[n++] = {-1, -1, 30};
    sort(outm, outm + n, [](Move a, Move b) {
      return tie(a.w, a.i, a.j) < tie(b.w, b.i, b.j);
    });
    return n;
  }
};
bool delay(const B &h, int rounds) {
  ++visits;
  if (!rounds)
    return true;
  K key = h.key(rounds);
  auto hit = memo.find(key);
  if (hit != memo.end())
    return hit->second;
  Move bm[30], rm[30];
  int n = h.moves(bm, false);
  for (int i = 0; i < n; i++) {
    B b = h;
    b.take(bm[i].i, bm[i].j, -1);
    int m = b.moves(rm, true);
    bool ok = false;
    for (int j = 0; j < m; j++) {
      B r = b;
      r.take(rm[j].i, rm[j].j, 1);
      if (delay(r, rounds - 1)) {
        ok = true;
        break;
      }
    }
    if (!ok)
      return memo[key] = false;
    ++tests;
  }
  return memo[key] = true;
}
#ifdef NDEBUG
#error Keep assertions enabled
#endif
int main() {
  for (int arg : {501, 605, 606, 656}) {
    int e = arg % 100, r = arg / 100;
    B b;
    int count = b.away;
    for (int t = 0; t < 7; t++) {
      assert(b.a[t] == (127 ^ (1 << t)));
      count += b.out[t] + t;
    }
    assert(count == 66);
    b.take(e / 10, e % 10, -1);
    Move rm[30];
    int n = b.moves(rm, true);
    bool ok = false;
    for (int j = 0; j < n; j++) {
      B h = b;
      h.take(rm[j].i, rm[j].j, 1);
      if (delay(h, r - 1)) {
        ok = true;
        break;
      }
    }
    assert(ok);
    printf("%d %d %zu %lld %lld\n", arg, ok, memo.size(), tests, visits);
    fflush(stdout);
  }
}

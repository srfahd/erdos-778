// Independent minimax checks of deficiency.md. Compile with assertions enabled.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <unordered_map>
#include <vector>
using namespace std;
using K = unsigned long long;
const int N = 6;
int n, ne, X[15], Y[15], E[N][N], M[N], T[1 << N];
int sumSlots[K(1) << N];
K G(int e) { return 1ULL << e; }
K L(int i) { return 1ULL << (15 + i * 4); }
K B(int i) { return 1ULL << (39 + i * 4); }
int singles(K k, int i) { return (k / L(i)) & 15; }
int need(K k, int i) { return (k / B(i)) & 15; }
int degree(K k, int i) { return __builtin_popcount(k & M[i]); }
K dec(K k, int i) { return ((k / B(i)) & 15) ? B(i) : 0; }
int gen(K k, K *moves) {
  int z = 0;
  int bits = k & ((1 << ne) - 1);
  while (bits) {
    int j = __builtin_ctz(bits);
    moves[z++] = G(j);
    bits &= bits - 1;
  }
  for (int i = 0; i < n; ++i)
    if (singles(k, i))
      moves[z++] = L(i);
  return z;
}
K reduceBlue(K k, K m) {
  int e = __builtin_ctzll(m);
  if (e >= 15)
    return k - m - dec(k, (e - 15) / 4);
  return k - m - dec(k, X[e]) - dec(k, Y[e]);
}
unordered_map<K, bool> cacheA, cacheB;
bool winner(K k);
bool resp(K k) {
  if (k < (1ULL << 39))
    return true;
  auto a = cacheB.find(k);
  if (a != cacheB.end())
    return a->second;
  K moves[24];
  int count = gen(k, moves);
  for (int i = 0; i < count; ++i)
    if (winner(reduceBlue(k, moves[i])))
      return cacheB[k] = true;
  return cacheB[k] = false;
}
bool winner(K k) {
  if (k < (1ULL << 39))
    return true;
  auto a = cacheA.find(k);
  if (a != cacheA.end())
    return a->second;
  for (int i = 0; i < n; ++i)
    if (need(k, i) > degree(k, i) + singles(k, i))
      return false;
  K moves[24];
  int count = gen(k, moves);
  for (int i = 0; i < count; ++i)
    if (!resp(k - moves[i]))
      return cacheA[k] = false;
  return cacheA[k] = true;
}
long long cases = 0, z0 = 0, z1tr = 0, z1cy = 0, neg = 0, reductions = 0,
          dom = 0;
void verify(K k) {
  ++cases;
  int s[N];
  bool negative = false;
  for (int i = 0; i < n; i++) {
    s[i] = degree(k, i) + singles(k, i) - 2 * need(k, i);
    if (s[i] < 0)
      negative = true;
  }
  int d = 0, S = 0;
  for (int t = 1; t < (1 << n); ++t) {
    sumSlots[t] = sumSlots[t & (t - 1)] + s[__builtin_ctz(t)];
    int q = __builtin_popcount(k & T[t]) - sumSlots[t];
    if (q > d)
      d = q, S = t;
    else if (q == d)
      S &= t;
  }
  assert(__builtin_popcount(k & T[S]) - sumSlots[S] == d);
  bool bob = winner(k);
  if (negative) {
    ++neg;
    assert(!bob);
  } else if (!d) {
    ++z0;
    assert(bob);
  } else if (d == 1) {
    bool cyclic = __builtin_popcount(k & T[S]) >= __builtin_popcount(S);
    if (cyclic)
      ++z1cy;
    else
      ++z1tr;
    assert(cyclic == bob);
  }
  if (S != 0 && S != (1 << n) - 1) {
    ++reductions;
    K ks = k & T[S];
    for (int i = 0; i < n; ++i)
      if (S & (1 << i))
        ks += B(i) * need(k, i) +
              L(i) * (degree(k, i) - degree(ks, i) + singles(k, i));
    assert(bob == winner(ks));
  }
  for (int i = 0; i < n; ++i)
    if (singles(k, i)) {
      int es = k & M[i];
      while (es) {
        int e = __builtin_ctz(es);
        ++dom;
        assert(!resp(k - G(e)) || resp(k - L(i)));
        es &= es - 1;
      }
    }
}
void run(K k, int maxL, int i = 0) {
  if (i == n)
    return verify(k);
  for (int l = 0; l <= maxL; ++l) {
    int top = (degree(k, i) + l + 1) / 2;
    for (int b = 0; b <= top; ++b)
      run(k + l * L(i) + b * B(i), maxL, i + 1);
  }
}
void execute(int m, int maxL) {
  n = m;
  ne = 0;
  fill(M, M + n, 0);
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < i; ++j) {
      X[ne] = i;
      Y[ne] = j;
      M[i] |= 1 << ne;
      M[j] |= 1 << ne;
      E[i][j] = E[j][i] = ne++;
    }
  for (int t = 0; t < (1 << n); ++t) {
    T[t] = 0;
    for (int e = 0; e < ne; ++e)
      if (t & (1 << X[e]))
        if (t & (1 << Y[e]))
          T[t] |= 1 << e;
  }
  int tot = 0;
  vector<bool> seen(1 << ne);
  for (int g = 0; g < (1 << ne); ++g)
    if (!seen[g]) {
      ++tot;
      int p[N];
      for (int i = 0; i < n; ++i)
        p[i] = i;
      do {
        int h = 0;
        for (int e = 0; e < ne; ++e)
          if (g & (1 << e))
            h |= 1 << E[p[X[e]]][p[Y[e]]];
        seen[h] = true;
      } while (next_permutation(p, p + n));
      run(g, maxL);
      if (cacheB.size() > 1000000 || cacheA.size() > 1000000) {
        cacheA.clear();
        cacheB.clear();
      }
    }
  printf("n %d sing 0..%d graphs %d tests %lld d0 %lld tree %lld cyc %lld neg "
         "%lld prop %lld dom %lld\n",
         n, maxL, tot, cases, z0, z1tr, z1cy, neg, reductions, dom);
  fflush(stdout);
  cacheA.clear();
  cacheB.clear();
  cases = z0 = z1tr = z1cy = neg = reductions = dom = 0;
}
int main() {
  for (int m = 1; m <= 5; ++m)
    execute(m, m == 5 ? 1 : 2);
}

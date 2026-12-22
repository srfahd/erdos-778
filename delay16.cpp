// Necessary conditions for committing by round ten in T.
#define main unused_joint_generator
#include "make_joint.cpp"
#undef main
#include <cassert>
#include <unordered_map>
#ifndef PACKED16
// Encoded red choices for the second traversal. The number of moves
// determines the depth of a state.
unordered_map<Key, ll, Hash> advice;
#endif
struct Entry {
  ll a, b;
};
#ifdef PACKED16
#ifndef TRIANGLE_PREFIX
#error Build lowerT.cpp for the packed traversal
#endif
// Keep the full sorted key and the red edge in one cache entry.
// A miss in the reader regenerates the move.
#ifdef DEEP16
constexpr int w = 24;
#else
constexpr int w = 27;
#endif
Entry *cache = new Entry[1u << w]();
#else
constexpr int w = 24;
Entry cache[1 << w];
#endif
unsigned long calls, reds;
int limit;

struct Mv {
  int i, j, w;
  bool operator<(const Mv &x) const { return w > x.w; }
};
#ifdef DEEP16
constexpr int scoreShift = 3;
#else
constexpr int scoreShift = 2;
#endif
struct G {
  int s[10] = {2, 2};
  m g[10];
  void play(int i, int j, int z) {
    g[i] ^= 1u << j;
    g[j] ^= 1u << i;
    s[i] += z;
    s[j] += z;
  }

  // Alice takes a unique crossing at a third vertex scoring three.
  // Bob must cover the pair and cannot simultaneously cover that vertex.
  bool canMerge(int i, int j) const {
    m single = g[i] ^ g[j];
    for (int k = 0; k < 10; k++)
      if ((single >> k & 1) && s[k] >= 3)
        return false;
    return true;
  }
  bool possible() const {
    // Threshold one. All vertices except a possible pair must
    // be at most one now, with no free edge between outside ones.
    m hi = 0, ones = 0;
    for (int i = 0; i < 10; i++) {
      hi |= (s[i] >= 2) << i;
      ones |= (s[i] == 1) << i;
    }
    if (__builtin_popcount(hi) <= 1) {
      bool edge = false;
      EACH(k, ones) if (g[k] & ones) {
        edge = true;
        break;
      }
      if (!edge && !hi)
        return true;
      if (!edge && hi) {
        int i = __builtin_ctz(hi);
        for (int j = 0; j < 10; j++)
          if (s[j] <= -2 && s[i] + s[j] + int(g[i] >> j & 1) <= 0)
            return true;
      }
      if (!hi && edge) {
        EACH(i, ones) {
          bool edge2 = false;
          EACH(k, ones & ~(1u << i)) if (g[k] & ones & ~(1u << i)) {
            edge2 = true;
            break;
          }
          if (edge2)
            continue;
          for (int j = 0; j < 10; j++)
            if (s[j] <= -1 && s[i] + s[j] + int(g[i] >> j & 1) <= 0)
              return true;
        }
      }
    }

#ifdef DEEP16
    // Also try to disprove an immediate commitment if the minimum
    // reaches -3. Grant success to Bob for any lower minimum, or for
    // a pair with sum strictly below -4.
    if (*min_element(s, s + 10) < -3)
      return true;
    for (int i = 0; i < 10; ++i)
      if (s[i] <= -2) {
        Q q;
        q.act = 1023;
        for (int k = 0; k < 10; ++k) {
          q.g[k] = g[k];
          q.D[k] = (pc(g[k]) + s[k] - 3) / 2;
        }
        if (s[i] == -3) {
          C x = q;
          x.D[i] += 3;
          if (x.staticCheck())
            return true;
        }
        for (int j = 0; j < 10; j++)
          if (i != j && s[i] + s[j] <= -4) {
            if (s[i] + s[j] < -4)
              return true;
            if (!(g[i] >> j & 1) && q.merge(i, j).staticCheck())
              return true;
          }
      }
#else
    for (int i = 0; i < 10; i++)
      if (s[i] <= -2) {
        if (s[i] <= -3)
          return true;
        for (int j = 0; j < i; j++)
          if (s[j] == -2 && !(g[i] >> j & 1) && canMerge(i, j))
            return true;
      }
#endif
    return false;
  }
  int moves(Mv *a, bool blue) {
    int weights[10], n = 0;
    m must = 0;
    for (int i = 0; i < 10; i++) {
      int d = s[i], f = __builtin_popcount(g[i]);
      if (d > 3)
        must |= 1u << i;
      if (blue)
        weights[i] = d < 0    ? 15000 - d * 8000 - f
                     : d == 3 ? 14000 - f
                     : d == 2 ? 3300 + f
                     : d == 0 ? 4400 + f
                              : 1200 + f;
      else
#ifdef DEEP16
        weights[i] = d < 0    ? 3000 - d * 7500 + f
                     : d == 3 ? 47000 + f
                     : d == 2 ? 14500 + f
#else
        weights[i] = d < 0    ? 10500 - d * 3000 + f
                     : d == 3 ? 14000 + f
                     : d == 2 ? 8500 + f
#endif
                     : d == 0 ? 2400 + f
                              : 4000 + f;
    }
    for (int i = 0; i < 10; i++)
      EACH(j, g[i] & ((1u << i) - 1))
    if (!(must & ~((1u << i) | (1u << j))))
      a[n++] = {i, int(j), weights[i] + weights[j]};
    sort(a, a + n);
    return n;
  }
  // At the first four try to force a five and floor -3
  // with the fixed demand solver, with colors exchanged.
  bool high(int h) const {

    C x;
    x.act = 1023;
    for (int j = 0; j < 10; j++) {
      x.g[j] = g[j];
      x.D[j] = (__builtin_popcount(g[j]) - s[j] - 3) / 2;
    }
    x.D[h] += 4;
    EACH(j, g[h]) {
      C y = x;
      y.move(h, j, 1);
      if (y.win())
        return true;
    }
    return false;
  }

  // Check all replies that leave a score above three. At the deadline
  // a four and a floor of minus three already exclude any commitment.
  bool escapes(int depth) const {
    if (depth + 1 == limit)
      return false;
    bool danger = false;
    for (int i = 0; i < 10; i++)
      if (s[i] > 3)
        danger = true;
    if (!danger)
      return false;
    for (int a = 0; a < 10; a++)
      for (m t = g[a] & ((1u << a) - 1); t; t &= t - 1) {
        int b = __builtin_ctz(t);
        G q = *this;
        q.play(a, b, -1);
        int h = 0;
        for (int i = 1; i < 10; i++)
          if (q.s[i] > q.s[h])
            h = i;
        if (q.s[h] > 3 && !q.high(h))
          return true;
      }
    return false;
  }
  bool solve(int depth = 0) {
    ++calls;
#ifdef PROBE16
    if (calls % 50000000 == 0)
      fprintf(stderr, "calls %lu reds %lu\n", calls, reds);
#endif
    if (possible())
      return true;
    if (depth == limit)
      return false;
    int p[10], r[10];
    ll h[10], z[10];
    for (int i = 0; i < 10; i++) {
      p[i] = i;
      h[i] = 1 + __builtin_popcount(g[i]) * 4099 + (s[i] + 3) * 257;
    }
    for (int i = 0; i < 10; i++) {
      z[i] = h[i] * 177701u;
      EACH(j, g[i]) z[i] += h[j] * h[j];
    }
    sort(p, p + 10,
         [&](int i, int j) { return z[i] < z[j] || (z[i] == z[j] && i < j); });
    ll a = 1, b = 0;
    for (int i = 0; i < 10; i++) {
      a = 8 * a + (s[p[i]] + scoreShift);
      r[p[i]] = i;
    }
    for (int i = 1; i < 10; i++) {
      m e = 0;
      EACH(j, g[p[i]]) e |= 1u << r[j];
      b = (b << i) | (e & ((1u << i) - 1));
    }
    Entry &t = cache[((a * 0x9E3779B97F4A7C15ULL ^ b * 0x3C79AC492BA7B653ULL) *
                      0xD6E8FEB86659FD93ULL) >>
                     (64 - w)];
#ifdef PACKED16
    if ((t.a >> 7) == a && (t.b >> 1) == b)
#else
    if (t.a == a && (t.b >> 1) == b)
#endif
      return t.b & 1;
    Mv x[45], y[45];
    int n = moves(x, false);
    for (int i = 0; i < n; ++i) {
      ++reds;
      G h = *this;
      h.play(x[i].i, x[i].j, 1);
#ifdef DEEP16
      if (*min_element(h.s, h.s + 10) < -2)
        continue;
#endif
      int k = h.moves(y, true);
      bool ok = false;
      for (int l = 0; l < k; l++) {
        G q = h;
        q.play(y[l].i, y[l].j, -1);
        if (q.possible()) {
          ok = true;
          break;
        }
      }
      if (!ok && depth + 1 < limit)
        for (int l = 0; l < k; l++) {
          G q = h;
          q.play(y[l].i, y[l].j, -1);
          if (q.solve(depth + 1)) {
            ok = true;
            break;
          }
        }
      if (!ok && !h.escapes(depth)) {
#ifdef PACKED16
        t = {(a << 7) + 10 * r[x[i].i] + r[x[i].j], b << 1};
#else
#ifndef PROBE16
        ll order = 0;
        for (int z = 9; z >= 0; --z)
          order = 10 * order + p[z];
        advice[{a, b}] = 100 * order + 10 * x[i].i + x[i].j;
#endif
        t = {a, b << 1};
#endif
        return false;
      }
    }
#ifdef PACKED16
    t = {a << 7, 2 * b + 1};
#else
    t = {a, 2 * b + 1};
#endif
    return true;
  }
};

// Include the standalone slack computation under separate names.
#ifdef ALTERNATE16
#define main unused_replay_main
#define Key SlackKey
#define Hash SlackHash
#include "replay15.cpp"
#undef Hash
#undef Key
#undef main
#endif
#include "walk16.h"
#ifndef TRIANGLE_PREFIX
int main() {
  G h;
  for (int i = 0; i < 10; i++)
    h.g[i] = i < 3 ? 1016 : 1023 ^ (1u << i);
#ifdef PROBE16
  static_assert(PROBE16 > 0 && PROBE16 <= 21, "invalid deadline");
  // Experimental search only. Do not retain red choices or report a proof.
  limit = PROBE16;
  bool candidate = h.solve();
  printf("Probe only, round %d, relaxed result %d, calls %lu, red moves %lu\n",
         limit, candidate, calls, reds);
  return 0;
#else
  limit = 10;
  bool ok = h.solve();
  printf("deadline %d possible %d calls %lu reds %lu advice %zu\n", limit, ok,
         calls, reds, advice.size());
  fflush(stdout);
  if (ok)
    return 1;
  Tree x;
  x.score[0] = x.score[1] = 2;
  for (int i = 1; i < 10; i++)
    for (int j = 0; j < i; j++)
      x.free[i][j] = x.free[j][i] = i >= 3;
  x.check(0);
  printf("verified %zu states and %llu blue edges, %llu early breaches\n",
         seen.size(), blue, breaches);
  return 0;
#endif
}
#endif

// Feasibility screens only. A positive result needs a separate demand proof.
// Use the three command lines in RESEARCH.md for the experimental variants.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
using namespace std;
using m = unsigned;
using ll = unsigned long long;
constexpr int W = 11;
constexpr int width = 24;
struct Memo {
  ll key;
  ll key2;
  int get(ll a, ll b) { return key == a && (key2 >> 1) == b ? key2 & 1 : -1; }
  void set(ll a, ll b, int v) {
    key = a;
    key2 = (b << 1) | v;
  }
};
static Memo table[1u << width];
inline ll hashkey(ll a, ll b) {
  return ((a * 0x9E3779B97F4A7C15ULL) ^ (b * 0x3C79AC492BA7B653ULL)) *
         0xD6E8FEB86659FD93ULL;
}

inline int pc(m x) { return __builtin_popcount(x); }
inline int id(m x) { return __builtin_ctz(x); }
#define EACH(i, g)                                                             \
  for (m t##i = (g), i; t##i && (i = id(t##i), 1); t##i &= t##i - 1)
struct Move {
  int w, i, j;
  bool operator<(const Move &b) const { return w > b.w; }
};
struct C {
  int D[W] = {};
  m g[W] = {};
  int st[W] = {};
  m act = 0;
  void move(int i, int j, int blue) {
    if (i == j)
      --st[i];
    else {
      g[i] ^= 1u << j;
      g[j] ^= 1u << i;
      D[j] -= blue;
    }
    D[i] -= blue;
  }
  int slack(int i) { return pc(g[i]) + st[i] - 2 * D[i]; }
  bool staticCheck() {
    m zeros = 0;
    EACH(i, act) {
      int d = slack(i);
      if (d < 0)
        return false;
      if (d == 0)
        zeros |= 1u << i;
    }
    if (!zeros)
      return true;
    m tight = 0;
    EACH(i, act & ~zeros) {
      int t = slack(i) - pc(g[i] & zeros);
      if (t < 0)
        return false;
      if (t == 0) {
        EACH(j, tight & g[i]) if (!(g[j] & g[i] & zeros)) return false;
        tight |= 1u << i;
      }
    }
    EACH(i, zeros) if (g[i] & zeros) return false;
    return true;
  }
};
int extra, ceilingScore, eligibility, LIMIT;
ll calls, nodes, maxCalls;
struct Q : C {
  m mask = 0;
  C merge(int i, int j) {
    C h = *this;
    // Merge i and j, conceding any internal edge to red.
    h.act ^= 1u << j;
    h.D[i] += D[j] + extra;
    h.st[i] += st[j];
    m duplicate = g[i] & g[j];
    h.g[i] = (g[i] ^ g[j]) & h.act & ~(1u << i);
    EACH(t, g[j] & ~(1u << i)) {
      h.g[t] ^= (1u << j) | (1u << i);
      if (duplicate >> t & 1) {
        --h.D[i];
        --h.D[t];
      }
    }
    return h;
  }
  // Heuristic exclusions. A rejection is not a losing-position proof.
  int reduce() {
    m del = 0, zero = 0;
    EACH(i, act) {
      int s = slack(i);
      if (s < 0)
        return -1;
      if (!s) {
        if (g[i] & zero)
          return -1;
        zero |= 1u << i;
      }
      if ((mask >> i) & 1) {
        if (D[i] + eligibility > pc(g[i]) + st[i])
          mask ^= 1u << i;
        else if (st[i] >= 2 * (D[i] + eligibility))
          return i + 1;
      }
      if (!(mask >> i & 1) && st[i] >= 2 * D[i])
        del |= 1u << i;
    }
    while (del) {
      int i = id(del);
      act ^= 1u << i;
      del &= del - 1;
      EACH(j, g[i]) {
        g[j] ^= 1u << i;
        ++st[j];
        if ((mask >> j) & 1) {
          if (st[j] >= 2 * (D[j] + eligibility))
            return j + 1;
        } else if (st[j] >= 2 * D[j])
          del |= 1u << j;
      }
    }
    EACH(i, act) {
      D[i] -= st[i] / 2;
      st[i] %= 2;
    }
    return !mask ? -1 : 0;
  }
  void key2(ll &a, ll &b) {
    int p[W], r[W], k = 0;
    ll h[W], z[W];
    EACH(i, act) {
      p[k++] = i;
      h[i] = 1 + pc(g[i]) * 4099 + (D[i] + 3) * 257 + st[i] * 17 +
             (mask >> i & 1) * 13761;
    }
    EACH(i, act) {
      z[i] = h[i] * 177701u;
      EACH(j, g[i]) z[i] += h[j] * h[j];
    }
    sort(p, p + k,
         [&](int i, int j) { return z[i] < z[j] || (z[i] == z[j] && i < j); });
    a = 1;
    b = 0;
    for (int i = 0; i < k; ++i) {
      int x = p[i];
      r[x] = i;
      a = (a << 5) | (4 * (D[x] + 3) + 2 * st[x] + (mask >> x & 1));
    }
    for (int i = 1; i < k; ++i) {
      int t = 0;
      EACH(j, g[p[i]]) t |= 1 << r[j];
      b = (b << i) | (t & ((1u << i) - 1));
    }
  }
  int qmoves(Move *choices, bool blue) {
    int w[W], total = 0;
    m must = 0;
    EACH(i, act) {
      int d = slack(i), f = pc(g[i]) + st[i];
      if (d < 0)
        must |= 1u << i;
      int v = ceilingScore - d;
      if (blue) {
        if (v > ceilingScore)
          w[i] = v * 10000;
        else if (v <= -2 && (mask >> i & 1))
          w[i] = 5000 - 100 * v - f;
        else if (v < 0 && (mask >> i & 1))
          w[i] = 2200 + f;
        else if (v == 3)
          w[i] = 1400 - f;
        else if (v == 0 && (mask >> i & 1))
          w[i] = 1400 + f;
        else
          w[i] = 120 + v * 250 + f;
      } else {
        if (v >= 3)
          w[i] = v * 600;
        else if (v <= -2 && (mask >> i & 1))
          w[i] = 4000 + f;
        else if (v == 2)
          w[i] = 1450 + f;
        else
          w[i] = abs(v) * 500 - v * 50 + f;
      }
    }
    EACH(i, act) {
      EACH(j, g[i] & ((1u << i) - 1))
      if (!(must & ~((1u << i) | (1u << j))))
        choices[total++] = {w[i] + w[j], int(i), int(j)};
      if (!g[i] && st[i] && !(must & ~(1u << i)))
        choices[total++] = {w[i], int(i), int(i)};
    }
    sort(choices, choices + total);
    return total;
  }
  bool solve(int depth = 0, bool fast = false) {
    if (++calls > maxCalls) {
      fprintf(stderr, "Stopped after %llu calls without finishing\n", maxCalls);
      exit(3);
    }
    if (reduce())
      return false;
    ll a, b;
    key2(a, b);
    auto &ref = table[hashkey(a, b) >> (64 - width)];
    int v = ref.get(a, b);
    if (v != -1)
      return v;
    m ix = 0;
    EACH(i, mask) if (slack(i) > ceilingScore) ix |= 1u << i;
    EACH(i, ix)
    EACH(j, ix & ((1u << i) - 1))
    if (slack(i) + slack(j) >= 2 * extra + 2 * int(g[i] >> j & 1)) {

      if (merge(i, j).staticCheck()) {
        ref.set(a, b, 1);
        return true;
      }
    }

    if (!fast) {
      ++nodes;
    }
    if (fast)
      return false;
    if (depth == LIMIT || pc(mask) == 1) {
      ref.set(a, b, 0);
      return false;
    }
    if (!staticCheck()) {
      ref.set(a, b, 0);
      return false;
    }
    int sum = 0;
    EACH(i, mask) {
      if (slack(i) + LIMIT - depth >= extra)
        ++sum;
    }
    if (!sum) {
      ref.set(a, b, 0);
      return false;
    }
    Move reds[60];
    int q = qmoves(reds, false);
    for (int l = 0; l < q; ++l) {
      Q u = *this;
      u.move(reds[l].i, reds[l].j, 0);
      bool yes = false;
      Move blues[60];
      int p = u.qmoves(blues, true);
      for (int step = 0; step < 2 && !yes; ++step)
        for (int k = 0; k < p; ++k) {
          Q h = u;
          h.move(blues[k].i, blues[k].j, 1);
          int instant =
              h.slack(blues[k].i) >= extra || h.slack(blues[k].j) >= extra;
          if (!step && !instant)
            continue;
          if (step && depth + 1 >= LIMIT && !instant)
            continue;
          if (h.solve(depth + 1, !step)) {
            yes = true;
            break;
          }
        }
      if (!yes) {
        ref.set(a, b, 0);
        return false;
      }
    }
    ref.set(a, b, 1);
    return true;
  }
};

// Arguments: joint demand increment (5, 6, 7), deadline and call budget.
// 5 tests a marked ten-vertex game with only six eligible vertices.
// 6 tests an unmarked ten-vertex game with a stronger joint bound.
// 7 tests the marked eleven-vertex game with threshold four.
int main(int argc, char **argv) {
  if (argc != 4)
    return 2;
  extra = atoi(argv[1]);
  LIMIT = atoi(argv[2]);
  maxCalls = strtoull(argv[3], nullptr, 10);
  if (extra < 5 || extra > 7 || LIMIT < 1 || LIMIT > 22 || !maxCalls)
    return 2;
  int n = extra == 7 ? 11 : 10;
  ceilingScore = n == 11 ? 4 : 3;
  eligibility = extra == 5 ? 3 : 4;
  Q h;
  h.act = (1u << n) - 1;
  h.mask = extra == 5 ? 63 : h.act;
  for (int i = 0; i < n; ++i) {
    h.g[i] = h.act ^ (1u << i);
    h.D[i] = 3 + (extra != 6 && i == 0);
  }
  bool result = h.solve();
  printf("extra %d deadline %d screen %d calls %llu nodes %llu\n", extra, LIMIT,
         result, calls, nodes);
}

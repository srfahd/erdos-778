// Exploratory P11 search. Failure has no implication for unrestricted play.
// See limits15.md for the restrictions on the strategy class.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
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
static Memo table[1u << width], cap[1u << 24];
inline ll hashkey(ll a, ll b) {
  return ((a * 0x9E3779B97F4A7C15ULL) ^ (b * 0x3C79AC492BA7B653ULL)) *
         0xD6E8FEB86659FD93ULL;
}
ll cc = 0, cn = 0;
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
  // Orient edges and reverse augmenting paths to locate the
  // inclusion-minimal set of maximum deficiency.
  int hall() {
    m arc[W] = {}, available = 0;
    int spare[W];
    int e = 0;
    EACH(i, act) {
      int d = slack(i);
      if (d < 0)
        return -1;
      spare[i] = d;
      EACH(j, g[i] & ((1u << i) - 1)) {
        if (spare[i] > spare[j]) {
          arc[i] |= 1u << j;
          --spare[i];
        } else {
          arc[j] |= 1u << i;
          --spare[j];
        }
      }
    }
    m fixed = 0;
    EACH(i, act) if (spare[i] > 0) available |= 1u << i;
    EACH(i, act) while (spare[i] < 0) {
      m reach = 1u << i, queue = reach;
      int pred[W];
      while (queue && !(reach & available)) {
        int j = id(queue);
        queue &= queue - 1;
        m t = arc[j] & ~reach;
        EACH(k, t) pred[k] = j;
        reach |= t;
        queue |= t;
      }
      if (!(reach & available)) {
        fixed |= reach;
        e -= spare[i];
        spare[i] = 0;
        break;
      }
      int j = id(reach & available);
      if (--spare[j] == 0)
        available ^= 1u << j;
      ++spare[i];
      while (j != int(i)) {
        int k = pred[j];
        arc[j] ^= 1u << k;
        arc[k] ^= 1u << j;
        j = k;
      }
    }
    if (!fixed)
      return 1;
    int total = 0;
    m z = 0;
    EACH(i, fixed) {
      int d = slack(i), n = pc(g[i] & fixed);
      total += n;
      if (d == 0) {
        if (g[i] & z)
          return -1;
        z |= 1u << i;
      }
    }
    if (e == 1)
      return total / 2 >= pc(fixed) ? 1 : -1;
    if (fixed != act) {
      EACH(i, fixed) {
        int count = st[i] + pc(g[i] & ~fixed);
        D[i] -= count / 2;
        st[i] = count & 1;
        g[i] &= fixed;
      }
      act = fixed;
    }
    return 0;
  }
  int simplify() {
    m del = 0, zero = 0;
    EACH(i, act) {
      if (st[i] >= 2 * D[i])
        del |= 1u << i;
      else {
        int s = slack(i);
        if (s < 0)
          return -1;
        if (!s) {
          if (g[i] & zero)
            return -1;
          zero |= 1u << i;
        }
      }
    }
    while (del) {
      int i = id(del);
      act ^= 1u << i;
      del &= del - 1;
      EACH(j, g[i]) {
        g[j] ^= 1u << i;
        if (++st[j] >= 2 * D[j])
          del |= 1u << j;
      }
    }
    EACH(i, act) {
      D[i] -= st[i] / 2;
      st[i] %= 2;
    }
    return !act;
  }
  void key(ll &a, ll &b) {
    int p[W], r[W], k = 0;
    ll h[W], z[W];
    EACH(i, act) {
      p[k++] = i;
      h[i] = 1 + pc(g[i]) * 4099 + D[i] * 257 + st[i] * 17;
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
      if (D[x] < 1 || D[x] > 7 || st[x] > 1)
        abort();
      a = (a << 4) | (2 * D[x] + st[x]);
    }
    for (int i = 1; i < k; ++i) {
      int t = 0;
      EACH(j, g[p[i]]) t |= 1 << r[j];
      b = (b << i) | (t & ((1u << i) - 1));
    }
  }
  int moves(Move *choices, bool blue) {
    int w[W], total = 0;
    m must = 0;
    EACH(i, act) {
      int d = slack(i);
      if (d < 0)
        must |= 1u << i;
      w[i] = 10000 / (2 + d) + (blue ? -150 : 150) * D[i] + pc(g[i]);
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
  bool win() {
    ++cc;
    int x = simplify();
    if (x)
      return x == 1;
    ll a, b;
    key(a, b);
    auto &ref = cap[hashkey(a, b) >> (64 - 24)];
    int v = ref.get(a, b);
    if (v != -1)
      return v;
    ++cn;
    int hv = hall();
    if (hv) {
      ref.set(a, b, hv > 0);
      return hv > 0;
    }

    Move reds[60];
    int q = moves(reds, false);
    for (int l = 0; l < q; ++l) {
      C u = *this;
      u.move(reds[l].i, reds[l].j, 0);
      bool yes = false;
      Move blues[60];
      int p = u.moves(blues, true);
      for (int k = 0; k < p; ++k) {
        C h = u;
        h.move(blues[k].i, blues[k].j, 1);
        if (h.win()) {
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

int LIMIT = 10;
ll calls = 0, nodes = 0, stops = 0;
// D stores remaining blue demand at threshold 4 until a target is selected.
struct Q : C {
  m mask = 0;
  C merge(int i, int j, int t) {
    C h = *this;
    // Merge i and j, conceding any internal edge to red.
    h.act ^= 1u << j;
    if (t == 2) {
      EACH(k, act)++ h.D[k];
    }
    h.D[i] += h.D[j] + 2 * t - 1;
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
      a = (a << 5) | (D[x] + 9);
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
      int v = 4 - d;
      if (blue) {
        if (v >= 5)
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
        else if (v >= 2)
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

  // Try a single witness or a pair for the supplied threshold.
  bool goal(int t) {
    m low = 0, high = 0;
    EACH(i, act) {
      int d = 4 - slack(i);
      if (d > t)
        high |= 1u << i;

      if (d <= -t + 1)
        low |= 1u << i;
    }
    if (!low || pc(high) > 1)
      return false;
    EACH(i, low) {
      if (!high && slack(i) >= 4 + t) {
        C h = *this;
        if (t == 2) {
          EACH(k, act)++ h.D[k];
        }
        h.D[i] += t;
        if (h.staticCheck() && h.win())
          return true;
      }
      EACH(j, act & ~(1u << i)) {
        if (high && !(high >> j & 1))
          continue;
        if (slack(i) + slack(j) < 6 + 2 * t + 2 * int(g[i] >> j & 1))
          continue;
        C h = merge(i, j, t);
        if (h.staticCheck() && h.win())
          return true;
      }
    }
    return false;
  }
  // Only search positions that keep current scores below or at four.
  bool solve(int depth = 0, bool fast = false) {
    if (++calls % 10000000 == 0)
      fprintf(stderr, "calls %llu nodes %llu ok %llu cc %llu cn %llu t %.2lf\n",
              calls, nodes, stops, cc, cn, double(clock()) / CLOCKS_PER_SEC);
    ll a, b;
    key2(a, b);
    auto &ref = table[hashkey(a, b) >> (64 - width)];
    int v = ref.get(a, b);
    if (v != -1)
      return v;
    bool danger = false;
    EACH(i, act) if (slack(i) < 0) danger = true;
    if (danger)
      return false;
    if (goal(4) || goal(2)) {
      ref.set(a, b, 1);
      ++stops;
      return true;
    }
    if (fast || depth == LIMIT)
      return false;
    ++nodes;
    if (!staticCheck()) {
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
      for (int step = 0; step < 2 && !yes; step++) {
        if (step == 1 && depth + 1 == LIMIT)
          break;
        for (int k = 0; k < p; ++k) {
          Q h = u;
          h.move(blues[k].i, blues[k].j, 1);
          if (h.solve(depth + 1, step == 0)) {
            yes = true;
            break;
          }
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
int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  LIMIT = atoi(argv[1]);
  if (LIMIT < 1 || LIMIT > 27)
    return 2;
  Q h;
  h.act = h.mask = (1u << W) - 1;
  for (int i = 0; i < W; ++i) {
    h.g[i] = h.act ^ (1u << i);
    h.D[i] = 3 + (i == 0);
  }

  bool res = h.solve();
  fprintf(
      stderr,
      "limit %d found %d calls %llu nodes %llu stops %llu cc %llu cn %llu t "
      "%.2lf\n",
      LIMIT, res, calls, nodes, stops, cc, cn,
      double(clock()) / CLOCKS_PER_SEC);
}

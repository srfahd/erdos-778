// Interrupted star strategies and degree bounds for order fifteen.
// Compile with GCC or Clang using C++17. See strategy15.md.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
using namespace std;
using m = unsigned;
using ll = unsigned long long;
constexpr int W = 9;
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
  int hall() {
    int d[1 << W] = {}, s[W];
    EACH(i, act) {
      s[i] = slack(i);
      if (s[i] < 0)
        return -1;
    }
    m fixed = 0;
    for (m t = (-act) & act; t; t = (t - act) & act) {
      int i = id(t);
      m rest = t & (t - 1);
      d[t] = d[rest] + pc(g[i] & rest) - s[i];
      if (d[t] > d[fixed])
        fixed = t;
    }
    if (!fixed)
      return 1;
    int e = d[fixed];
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
      if (d < 0 && !blue)
        abort();
      if (d < 0)
        must |= 1u << i;
      w[i] = 10000 / (2 + d) + (blue ? -150 : 150) * D[i] + pc(g[i]);
    }
    EACH(i, act) {
      EACH(j, g[i] & ((1u << i) - 1))
      if (!(must & ~((1u << i) | (1u << j))))
        choices[total++] = {w[i] + w[j], int(i), int(j)};
      if (st[i] && !(must & ~(1u << i)))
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
    if (!q)
      return false;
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

int LIMIT = 7;
bool fallback = false;
// Set only when an exterior pair already guarantees a score at most -2.
// Like fallback, this must remain constant while reusing the open table.
bool pair_credit = false;
ll calls = 0, nodes = 0, stops = 0, drops = 0;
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
  void key2(ll &a, ll &b, int depth) {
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
    if (depth < 0 || depth > 16)
      abort();
    a = 32 + depth;
    b = 0;
    for (int i = 0; i < k; ++i) {
      int x = p[i];
      r[x] = i;
      if (D[x] < -9 || D[x] > 10 || st[x] < 0 || st[x] > 1)
        abort();
      a = (a << 6) | (2 * (D[x] + 9) + st[x]);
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
      if (d < 0 && !blue)
        abort();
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
      if (st[i] && !(must & ~(1u << i)))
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
        int space = slack(i) + slack(j) - 6 - 2 * t;
        bool internal = (g[i] >> j) & 1;
        if (space < internal)
          continue;
        C h = merge(i, j, t);
        if (space >= 2 * internal && (h.staticCheck() && C(h).win()))
          return true;
        if (!internal)
          continue;

        // Reserve ij with a crossing edge. Undo a previous reservation
        // when there were two crossing edges to that neighbor.
        m unique = (g[i] ^ g[j]) & ~((1u << i) | (1u << j));
        m doubles = (g[i] & g[j]);
        EACH(k, unique) {
          C v = h;
          v.g[i] ^= 1u << k;
          v.g[k] ^= 1u << i;
          --v.D[i];
          if ((v.staticCheck() && v.win())) {
            return true;
          }
        }
        EACH(k, doubles) {
          C v = h;
          v.g[i] ^= 1u << k;
          v.g[k] ^= 1u << i;
          ++v.D[k];
          if ((v.staticCheck() && v.win())) {
            return true;
          }
        }
      }
    }
    return false;
  }
  bool cap_one() {
    EACH(i, act) {
      C x = *this;
      EACH(j, act) if (i != j) ++x.D[j];
      if (x.win())
        return true;
    }
    return false;
  }
  // Only search positions that keep current scores below or at four.
  bool solve(int depth = 0, bool fast = false) {
    if (++calls % 10000000 == 0)
      fprintf(stderr, "calls %llu nodes %llu ok %llu cc %llu cn %llu t %.2lf\n",
              calls, nodes, stops, cc, cn, double(clock()) / CLOCKS_PER_SEC);
    ll a, b;
    key2(a, b, depth);
    auto &ref = table[hashkey(a, b) >> (64 - width)];
    int v = ref.get(a, b);
    if (v != -1)
      return v;

    // The full scores cannot exceed their values if all free moves turn red.
    int hi = -100, lo = 100;
    EACH(i, act) {
      int u = 4 - slack(i) + pc(g[i]) + st[i];
      hi = max(hi, u);
      lo = min(lo, u);
    }
    if (!act || (!fallback && hi + lo <= 0)) {
      ref.set(a, b, 1);
      ++stops;
      return true;
    }
    bool danger = false;
    EACH(i, act) if (slack(i) < 0) danger = true;
    if (danger)
      return false;
    if (pair_credit) {
      C x = *this;
      EACH(j, act) ++x.D[j];
      if (x.staticCheck() && x.win()) {
        ref.set(a, b, 1);
        return true;
      }
    }
    if (fallback ? cap_one() : (goal(4) || goal(2))) {
      ref.set(a, b, 1);
      ++stops;
      return true;
    }

    // Remove a pair after controlling its full sum. Surviving coordinates
    // receive a single for each neighbor incident to exactly one member.
    if (!fast && !fallback) {
      EACH(i, act) EACH(j, act & ((1u << i) - 1)) {
        m leave = act ^ (1u << i) ^ (1u << j);
        m single = (g[i] ^ g[j]) & leave;
        int cost = 2 * (g[i] >> j & 1) + pc(single) + ((st[i] + st[j]) & 1);
        int excess = 8 - slack(i) - slack(j) + cost;
        if (excess > 0 || excess < -2)
          continue;
        Q h = *this;
        h.act = leave;
        EACH(k, leave) {
          h.g[k] &= leave;
          if ((g[i] & g[j]) >> k & 1)
            --h.D[k];
          if (single >> k & 1) {
            if (h.st[k])
              --h.D[k];
            h.st[k] ^= 1;
          }
        }
        if (h.solve(depth)) {
          ref.set(a, b, 1);
          ++drops;
          return true;
        }
      }
    }
    // Once there are five vertices or fewer, allow further adaptive rounds.
    if (fast || (depth >= LIMIT && pc(act) > 6))
      return false;
    ++nodes;
    if (!fallback && !staticCheck()) {
      ref.set(a, b, 0);
      return false;
    }
    Move reds[60];
    int q = qmoves(reds, false);
    if (!q)
      return false;
    for (int l = 0; l < q; ++l) {
      Q u = *this;
      u.move(reds[l].i, reds[l].j, 0);
      bool yes = false;
      Move blues[60];
      int p = u.qmoves(blues, true);
      for (int step = 0; step < 2 && !yes; step++) {
        if (step == 1 && depth + 1 >= LIMIT && pc(act) > 6)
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


struct Case {
  int k;
  const char *red, *blue, *drop;
  bool limited = false;
};

// a is the mark. The first 2k leaves alternate A (b,d,...) and B (c,e,...).
bool check(Case root) {
  int d[11] = {2};
  m g[11];
  for (int i = 0; i < 11; ++i)
    g[i] = 2047u ^ (1u << i);
  auto move = [&](int i, int j, int color) {
    if (!(g[i] >> j & 1))
      abort();
    g[i] ^= 1u << j;
    g[j] ^= 1u << i;
    d[i] += color;
    d[j] += color;
  };
  for (int i = 1; i <= 2 * root.k; ++i)
    move(0, i, i & 1 ? 1 : -1);
  move(root.red[0] - 'a', root.red[1] - 'a', 1);
  move(root.blue[0] - 'a', root.blue[1] - 'a', -1);
  int u = root.drop[0] - 'a', v = root.drop[1] - 'a';
  m f = 2047u ^ (1u << u) ^ (1u << v);
  int bound = d[u] + d[v] + pc((g[u] ^ g[v]) & f) + 2 * ((g[u] >> v) & 1);
  if (u == v || bound > (fallback ? -2 : 0))
    abort();
  Q h;
  h.act = h.mask = 511;
  int p[11], c = 0;
  EACH(i, f) p[i] = c++;
  EACH(i, f) {
    int a = p[i];
    h.st[a] = ((g[u] ^ g[v]) >> i) & 1;
    EACH(j, g[i] & f) h.g[a] |= 1u << p[j];
    int num = pc(h.g[a]) + h.st[a] + d[i] - 4;
    if (num % 2)
      abort();
    h.D[a] = num / 2;
  }
  bool ok = h.solve();
  printf("k%d %s %s drop %s %s calls %llu fixed %llu drops %llu\n",
         root.k, root.red, root.blue, root.drop, ok ? "YES" : "NO",
         calls, cc, drops);
  fflush(stdout);
  return ok;
}

bool capcheck() {
  C h;
  h.act = 511;
  for (int i = 0; i < 9; ++i) {
    h.g[i] = h.act ^ (1u << i);
    h.D[i] = 3;
  }
  C first = h, second = h;
  first.move(0, 1, 0);
  second.D[0] = 4;
  C third = h;
  third.D[0] = 5;
  third.move(0, 1, 1);
  third.move(0, 2, 1);
  if (!first.win() || !second.win() || !third.win())
    return false;
  printf("Three nine-vertex demand games OK\n");
  // Alice responds in red in each of the four additional games.
  for (int k = 2; k <= 5; ++k) {
    C v;
    v.act = 511;
    for (int i = 1; i < 9; ++i) {
      v.g[i] = v.act ^ (1u << i);
      if (i < 2 * k - 2)
        v.g[i] ^= 1;
      v.D[i] = i < k - 1 ? 2 : 3;
    }
    v.g[0] = v.act ^ ((1u << (2 * k - 2)) - 1);
    v.D[0] = 6 - k;
    v.move(0, 2 * k - 2, 1);
    if (!v.win())
      return false;
  }
  printf("Early removal of two red neighbors, k=2,3,4,5 OK\n");
  return true;
}

const Case cases[] = {
    {0,"bc","ad","ad"},
    {1,"bd","bc","ac"}, {1,"cd","ad","cd"}, {1,"de","bc","ac"},
    {2,"ce","bd","bd"}, {2,"cf","af","cf"}, {2,"fg","bd","bd"},
    {3,"hi","df","df"}, {3,"ch","df","df"}, {3,"bc","df","df"},
    {3,"bh","df","df"}, {3,"ce","df","df"},
    {4,"bd","fh","fh"}, {4,"bc","fh","fh"}, {4,"ce","fh","fh"},
    {4,"bj","fh","fh"}, {4,"cj","fh","fh"}, {4,"jk","fh","fh"},
    {1,"bc","de","de",true}, {2,"bc","de","de",true},
    {2,"bf","cd","cd",true}, {2,"bd","ce","ce",true},
    {3,"bd","ce","ce",true}
};

int main(int argc, char **argv) {
  if (argc != 2 || !argv[1][0] || argv[1][1])
    return 2;
  char mode = argv[1][0];
  if (mode == 'c')
    return !capcheck();
  // A separate run for each negative deadline test. The cache for open
  // positions is valid only for a fixed choice of objective and deadline.
  if (mode == 'z') {
    fallback = true;
    LIMIT = 3;
    return !check({2,"bd","ce","ce",true});
  }
  if (mode == 'x' || mode == 'y') {
    fallback = true;
    LIMIT = mode == 'x' ? 2 : 3;
    int k = LIMIT;
    bool res = check({k,"bd","ce","ce",true});
    printf("k%d, commitment by round %d %s\n", k, LIMIT,
           res ? "unexpectedly possible" : "excluded");
    return res ? 1 : 0;
  }
  fallback = mode == 'f';
  int k = mode - '0';
  if (!fallback && (k < 0 || k > 4))
    return 2;
  LIMIT = fallback ? 4 : (k == 2 ? 8 : 7);
  for (Case r : cases)
    if (r.limited == fallback && (fallback || k == r.k) && !check(r))
      return 1;
  return 0;
}

// Check Alice’s star strategy in limits15.md. Red is the demand player.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
using namespace std;
using m = unsigned;
using ll = unsigned long long;
constexpr int W = 11;
constexpr int width = 22;
struct Memo {
  ll key;
  ll key2;
  int get(ll a, ll b) { return key == a && (key2 >> 1) == b ? key2 & 1 : -1; }
  void set(ll a, ll b, int v) {
    key = a;
    key2 = (b << 1) | v;
  }
};
static Memo table[1u << width], cap[1u << 22];
inline ll hashkey(ll a, ll b) {
  return ((a * 0x9E3779B97F4A7C15ULL) ^ (b * 0x3C79AC492BA7B653ULL)) *
         0xD6E8FEB86659FD93ULL;
}
ll calls = 0, nodes = 0, cc = 0, cn = 0, cw = 0, cp = 0;
inline int pc(m x) { return __builtin_popcount(x); }
inline int id(m x) { return __builtin_ctz(x); }
#define EACH(i, g)                                                             \
  for (m t##i = (g), i; t##i && (i = id(t##i), 1); t##i &= t##i - 1)
struct Move {
  int w, i, j;
  bool operator<(const Move &b) const { return w > b.w; }
};
struct C {
  // D is the remaining red demand. The score is slack(i)-4 in the open phase.
  int D[W] = {};
  m g[W] = {};
  int st[W] = {};
  m act = 0;
  void move(int i, int j, int red) {
    if (i == j)
      --st[i];
    else {
      g[i] ^= 1u << j;
      g[j] ^= 1u << i;
      D[j] -= red;
    }
    D[i] -= red;
  }
  int slack(int i) { return pc(g[i]) + st[i] - 2 * D[i]; }
  // Optional screen of prospective red moves, used only to reject.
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
  // Deficiency reduction with colors interchanged, now Blue starts.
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
    sort(p, p + k, [&](int i, int j) { return z[i] < z[j]; });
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
  // Check graph moves and every residual single, including nonisolated singles.
  int moves(Move *choices, bool red) {
    int w[W], total = 0;
    m must = 0;
    EACH(i, act) {
      int d = slack(i);
      if (d < 0)
        must |= 1u << i;
      w[i] = 10000 / (2 + d) + (red ? -150 : 150) * D[i] + pc(g[i]);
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
    auto &ref = cap[hashkey(a, b) >> (64 - width)];
    int v = ref.get(a, b);
    if (v != -1)
      return v;
    ++cn;
    int hv = hall();
    if (hv) {
      ref.set(a, b, hv > 0);
      return hv > 0;
    }

    Move attacks[60];
    int q = moves(attacks, false);
    if (!q)
      abort();
    for (int l = 0; l < q; ++l) {
      C u = *this;
      u.move(attacks[l].i, attacks[l].j, 0);
      bool yes = false;
      Move replies[60];
      int p = u.moves(replies, true);
      for (int k = 0; k < p; ++k) {
        C h = u;
        h.move(replies[k].i, replies[k].j, 1);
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

struct Q : C {
  // Raise a red target from three to seven when a score of four becomes
  // attainable.
  bool ready() {
    EACH(i, act) if (slack(i) >= 8) {
      C h = *this;
      h.D[i] += 4;
      if (h.win())
        return true;
    }
    return false;
  }
  // Every blue reply is generated. Red choices may be restricted.
  int gen(Move *choices, bool red) {
    int w[W], total = 0;
    m must = 0;
    EACH(i, act) {
      int d = slack(i) - 4;
      if (red && d < -4)
        must |= 1u << i;
      w[i] = d * 100 + pc(g[i]);
      if (d <= -3)
        w[i] = 550 - 200 * d + pc(g[i]);
    }
    EACH(i, act)
    EACH(j, g[i] & ((1u << i) - 1))
    if (!(must & ~((1u << i) | (1u << j))))
        choices[total++] = {w[i] + w[j], int(i), int(j)};
    sort(choices, choices + total);
    return total;
  }
  void key2(ll &a, ll &b) {
    int p[W], r[W], k = 0;
    ll h[W], z[W];
    EACH(i, act) {
      p[k++] = i;
      h[i] = 1 + pc(g[i]) * 4099 + (D[i] + 9) * 257;
    }
    EACH(i, act) {
      z[i] = h[i] * 177701u;
      EACH(j, g[i]) z[i] += h[j] * h[j];
    }
    sort(p, p + k, [&](int i, int j) { return z[i] < z[j]; });
    a = 1;
    b = 0;
    for (int i = 0; i < k; ++i) {
      int x = p[i];
      r[x] = i;
      if (D[x] < -9 || D[x] > 6)
        abort();
      a = (a << 4) | (D[x] + 9);
    }
    for (int i = 1; i < k; ++i) {
      int t = 0;
      EACH(j, g[p[i]]) t |= 1 << r[j];
      b = (b << i) | (t & ((1u << i) - 1));
    }
  }
  // The remaining depth is determined by the number of free graph edges.
  bool search(int left) {
    ++calls;
    ll a, b;
    key2(a, b);
    auto &ref = table[hashkey(a, b) >> (64 - width)];
    int v = ref.get(a, b);
    if (v != -1)
      return v;
    ++nodes;
    Move rs[60];
    int q = gen(rs, true);
    for (int i = 0; i < q; ++i) {
      Q h = *this;
      h.move(rs[i].i, rs[i].j, 1);
      if (!h.staticCheck())
        continue;
      if (h.ready()) {
        ref.set(a, b, 1);
        ++cw;
        return true;
      }
      if (left <= 1)
        continue;
      int t = 0;
      EACH(k, act) if (h.slack(k) >= 9 - left) t++;
      if (!t)
        continue;
      Move bs[60];
      int p = h.gen(bs, false);
      bool ok = p > 0;
      for (int j = 0; j < p && ok; ++j) {
        Q u = h;
        u.move(bs[j].i, bs[j].j, 0);
        ok = u.search(left - 1);
      }
      if (ok) {
        ref.set(a, b, 1);
        return true;
      }
    }
    ref.set(a, b, 0);
    return false;
  }
};

int main() {
  C x;
  x.act = 2047;
  for (int i = 0; i < 11; ++i) {
    x.D[i] = i ? 3 : 6;
    x.g[i] = 2047 ^ (1u << i);
  }
  // In each round relabel the still untouched outer vertices.
  int checks = 0;
  for (int j = 1; j <= 9; j += 2) {
    x.move(0, j, 1);
    for (int i = 1; i <= 10; i++)
      for (int k = 1; k < i; k++) {
        C z = x;
        z.move(i, k, 0);
        bool win = false;
        for (int a = 1; a < 11 && !win; a++)
          if (z.g[a] & 1) {
            C h = z;
            h.move(0, a, 1);
            win = h.win();
          }
        if (!win)
          return 1;
        ++checks;
      }
    x.move(0, j + 1, 0);
  }
  printf("Passed %d off-star responses.\n", checks);
  // After five split pairs, omit 0 and use fresh labels 0 through 9.
  Q y;
  y.act = 1023;
  for (int i = 0; i < 10; ++i) {
    y.D[i] = i < 5 ? 2 : 3;
    y.g[i] = 1023 ^ (1u << i);
  }
  if (!y.search(12))
    return 1;
  printf("Passed split star, %llu adaptive calls and %llu demand calls.\n",
         calls, cc);
}

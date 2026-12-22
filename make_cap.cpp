// Generate a strategy bounding each modified red score at three.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <unordered_set>

#include <string>
using namespace std;
using m = unsigned;
using ll = uint64_t;
constexpr int W = 10;
struct Memo {
  ll key;
  ll key2;
  int get(ll a, ll b) { return key == a && (key2 >> 1) == b ? key2 & 1 : -1; }
  void set(ll a, ll b, int v) {
    key = a;
    key2 = (b << 1) | v;
  }
};
static Memo cap[1u << 25];
inline ll hashkey(ll a, ll b) {
  return ((a * 0x9E3779B97F4A7C15ULL) ^ (b * 0x3C79AC492BA7B653ULL)) *
         0xD6E8FEB86659FD93ULL;
}
struct Key {
  ll a, b;
  bool operator==(const Key &q) const { return a == q.a && b == q.b; }
};
struct Hash {
  size_t operator()(const Key &q) const { return hashkey(q.a, q.b); }
};
static unordered_set<Key, Hash> proved;
static ofstream out;
ll cc = 0, cn = 0, replies = 0;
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
    auto &ref = cap[hashkey(a, b) >> (64 - 25)];
    int v = ref.get(a, b);
    if (v != -1)
      return v;
    ++cn;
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

  // At each new red node, enumerate all red moves by endpoints.
  void emit() {
    int status = simplify();
    if (status < 0)
      throw logic_error("infeasible state");
    if (status > 0)
      return;
    ll a, b;
    key(a, b);
    if (proved.count({a, b}))
      return;
    EACH(i, act) {
      EACH(j, g[i] & ((1u << i) - 1)) answer(i, j);
      if (st[i])
        answer(i, i);
    }
    proved.insert({a, b});
  }
  void answer(int i, int j) {
    C u = *this;
    u.move(i, j, 0);
    Move blues[60];
    int q = u.moves(blues, true);
    for (int k = 0; k < q; ++k) {
      C h = u;
      h.move(blues[k].i, blues[k].j, 1);
      C test = h;
      if (test.win()) {
        // Short code for any maximum-weight reply, tied by label.
        int code = 10 * blues[k].i + blues[k].j;
        if (blues[k].w == blues[0].w) {
          int rank = 0;
          for (int l = 0; l < q && blues[l].w == blues[k].w; ++l)
            rank += 10 * blues[l].i + blues[l].j < code;
          code = 100 + rank;
        }
        out.put(char(code));
        ++replies;
        h.emit();
        return;
      }
    }
    throw logic_error("no reply");
  }
};
int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  C x;
  x.act = (1u << W) - 1;
  for (int i = 0; i < W; ++i) {
    x.g[i] = x.act ^ (1u << i);
    x.D[i] = 3 + (i == 0);
  }
  out.exceptions(ios::badbit | ios::failbit);
  out.open(argv[1], ios::binary);
  x.emit();
  out.close();
  printf("P10 cap 3, %zu states, %llu replies, %llu search calls, %llu search "
         "nodes\n",
         proved.size(), (unsigned long long)replies, (unsigned long long)cc,
         (unsigned long long)cn);
  return 0;
}

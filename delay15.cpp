#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
using namespace std;
using m = unsigned;
using ll = unsigned long long;

constexpr int width = 26;
struct Memo {
  ll key;
  ll key2;
  int get(ll a, ll b) { return key == a && (key2 >> 1) == b ? key2 & 1 : -1; }
  void set(ll a, ll b, int v) {
    key = a;
    key2 = (b << 1) | v;
  }
};
static Memo tab[1u << width];
inline ll hashkey(ll a, ll b) {
  return ((a * 0x9E3779B97F4A7C15ULL) ^ (b * 0x3C79AC492BA7B653ULL)) *
         0xD6E8FEB86659FD93ULL;
}
ll calls = 0, nodes = 0, wins = 0;
inline int pc(m x) { return __builtin_popcount(x); }
inline int id(m x) { return __builtin_ctz(x); }
#define EACH(i, g)                                                             \
  for (m t##i = (g), i; t##i && (i = id(t##i), 1); t##i &= t##i - 1)
struct Move {
  int w, i, j;
  bool operator<(const Move &b) const { return w > b.w; }
};
struct B {
  m act = 2047, g[11] = {};
  int s[11] = {};
  m singles = 0;
  void move(int i, int j, int val) {
    s[i] += val;
    if (i == j)
      singles ^= 1u << i;
    else {
      g[i] ^= 1u << j;
      g[j] ^= 1u << i;
      s[j] += val;
    }
  }
  int moves(Move *out, int player) {
    int w[11], q = 0;
    m must = 0, z = 0;
    EACH(i, act) if (s[i] == 0) z |= 1u << i;
    EACH(i, act) {
      if (s[i] < 0)
        must |= 1u << i;
      int f = pc(g[i]);
      w[i] = 10000 / (2 + s[i]) + pc(g[i] & z) * 137 + (-player) * f * 65;
    }
    EACH(i, act) {
      EACH(j, g[i] & ((1u << i) - 1))
      if (!(must & ~((1u << i) | (1u << j))))
          out[q++] = {w[i] + w[j], int(i), int(j)};
      if (!g[i] && (singles >> i & 1) && !(must & ~(1u << i)))
        out[q++] = {w[i], int(i), int(i)};
    }
    sort(out, out + q);
    return q;
  }
  void key(ll &a, ll &b, int d) {
    ll h[11], z[11];
    int p[11], r[11], k = 0;
    EACH(i, act) {
      p[k++] = i;
      h[i] = 1 + pc(g[i]) * 4099 + s[i] * 257 + (singles >> i & 1) * 17;
    }
    EACH(i, act) {
      z[i] = h[i] * 177701u;
      EACH(j, g[i]) z[i] += h[j] * h[j];
    }
    sort(p, p + k, [&](int i, int j) { return z[i] < z[j]; });
    a = 32 + d;
    b = 0;
    for (int i = 0; i < k; i++) {
      int x = p[i];
      r[x] = i;
      if ((s[x] ^ pc(g[x]) ^ (singles >> x)) & 1)
        abort();
      a = (a << 4) | s[x];
    }
    for (int i = 1; i < k; i++) {
      int t = 0;
      EACH(j, g[p[i]]) t |= 1 << r[j];
      b = (b << i) | (t & ((1u << i) - 1));
    }
  }
  bool win(int d) {
    if (++calls % 10000000 == 0)
      fprintf(stderr, "calls %llu nodes %llu ok %llu t %.2lf\n", calls, nodes,
              wins, double(clock()) / CLOCKS_PER_SEC);
    m z = 0, del = 0;
    EACH(i, act) {
      if (s[i] < 0)
        return false;
      if (!s[i]) {
        if (g[i] & z)
          return false;
        z |= 1u << i;
      }
      if (s[i] >= d || s[i] >= pc(g[i]))
        del |= 1u << i;
    }
    if (d == 1 || (!z && d <= 3))
      return true;
    if (del && d != 2) {
      while (del) {
        int i = id(del);
        del &= del - 1;
        act ^= 1u << i;
        EACH(j, g[i]) {
          g[j] ^= 1u << i;
          singles ^= 1u << j;
          if (s[j] >= pc(g[j]))
            del |= 1u << j;
        }
      }
      if (!act || (!z && d <= 3))
        return true;
    }
    // The test below is sufficient at d=2. At larger d it only rejects
    // candidates.
    z &= act;
    m tight = 0;
    EACH(i, act & ~z) {
      int t = s[i] - pc(g[i] & z);
      if (t < 0)
        return false;
      if (t == 0 && s[i] <= d - 1) {
        EACH(j, tight & g[i])
        if (!(g[j] & g[i] & z) && s[i] + s[j] <= d) return false;
        tight |= 1u << i;
      }
    }
    if (d <= 2)
      return true;
    ll a, b;
    key(a, b, d);
    auto &ref = tab[hashkey(a, b) >> (64 - width)];
    int v = ref.get(a, b);
    if (v != -1)
      return v;
    ++nodes;
    Move attacks[60];
    int q = moves(attacks, -1);
    if (!q)
      abort();
    for (int i = 0; i < q; i++) {
      B u = *this;
      u.move(attacks[i].i, attacks[i].j, -1);
      Move replies[60];
      int p = u.moves(replies, +1);
      bool yes = false;
      for (int j = 0; j < p; j++) {
        B h = u;
        h.move(replies[j].i, replies[j].j, +1);
        if (h.win(d - 1)) {
          yes = true;
          break;
        }
      }
      if (!yes) {
        ref.set(a, b, 0);
        return false;
      }
    }
    ++wins;
    ref.set(a, b, 1);
    return true;
  }
};
int main(int argc, char **argv) {
  if (argc != 2 || atoi(argv[1]) < 1 || atoi(argv[1]) > 27)
    return 2;
  B b;
  for (int i = 0; i < 11; i++) {
    b.g[i] = 2047 ^ (1u << i);
    b.s[i] = i ? 2 : 4;
  }
  b.move(1, 2, +1);
  bool r = b.win(atoi(argv[1]));
  fprintf(stderr, "d %s result %d calls %llu nodes %llu wins %llu t %.3lf\n",
          argv[1], r, calls, nodes, wins, double(clock()) / CLOCKS_PER_SEC);
  return r ? 0 : 1;
}

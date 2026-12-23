// Strategy search for P10. Only replay_joint.cpp is needed for verification.
// A missed strategy or a cache error cannot make that checker accept.
#include <algorithm>
#include <cinttypes>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>
#include <unordered_set>
using namespace std;
using m = unsigned;
using ll = uint64_t;
#ifdef LIMIT12_PROBE
constexpr int W = 12;
#else
constexpr int W = 10;
#endif
constexpr int width = 25;
struct Memo {
  ll key;
  ll key2;
  int get(ll a, ll b) { return key == a && (key2 >> 1) == b ? key2 & 1 : -1; }
  void set(ll a, ll b, int v) {
    key = a;
    key2 = (b << 1) | v;
  }
};
#ifdef JOINT_HEAP_CACHE
// redT includes several more large caches. Keep these 2 GiB out of
// the static data segment so small-code-model builds can link.
#include <memory>
static auto table = make_unique<Memo[]>(1u << width);
static auto cap = make_unique<Memo[]>(1u << 26);
static auto finaltab = make_unique<Memo[]>(1u << width);
#else
static Memo table[1u << width], cap[1u << 26], finaltab[1u << width];
#endif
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
      a = (a << 4) | (2 * D[x] + st[x]);
    }
    for (int i = 1; i < k; ++i) {
      int t = 0;
      EACH(j, g[p[i]]) t |= 1 << r[j];
#ifdef LIMIT12_PROBE
      // At twelve vertices the 66 graph bits spill into the other word.
      // Keep at most 63 in b, since its memo entry also stores the result.
      if (i == 11) {
        a = (a << 3) | (b >> 52);
        b &= (1ull << 52) - 1;
      }
#endif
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
    auto &ref = cap[hashkey(a, b) >> (64 - 26)];
    int v = ref.get(a, b);
    if (v != -1)
      return v;
    ++cn;
#if defined(LIMIT12_PROBE) && defined(DIRECT12)
    int hv = 0;
#else
    int hv = hall();
#endif
    if (hv) {
      ref.set(a, b, hv > 0);
      return hv > 0;
    }

    Move reds[W * (W + 1) / 2 + 5];
    int q = moves(reds, false);
    for (int l = 0; l < q; ++l) {
      C u = *this;
      u.move(reds[l].i, reds[l].j, 0);
      bool yes = false;
      Move blues[W * (W + 1) / 2 + 5];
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

#ifndef LIMIT12_PROBE
constexpr int LIMIT = 10;
// In the first phase try to contract a pair. Search mode zero only
// screens candidates. Positive answers in mode two need fixed proofs.
struct Q : C {
  m mask = 0;
  C merge(int i, int j) {
    C h = *this;
    // Merge i and j, conceding any internal edge to red.
    h.act ^= 1u << j;
    h.D[i] += D[j] + 5;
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
  template <int Dmode> bool pairtest(int i, int j) {
    C h = merge(i, j);
    if (!h.staticCheck())
      return false;
    if constexpr (Dmode == 0)
      return true;
    return h.win();
  }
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
        if (D[i] + 3 > pc(g[i]) + st[i])
          mask ^= 1u << i;
        else if (st[i] >= 2 * (D[i] + 3))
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
          if (st[j] >= 2 * (D[j] + 3))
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
      h[i] = 1 + pc(g[i]) * 4099 + (D[i] + 2) * 257 + st[i] * 17 +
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
      a = (a << 6) | (4 * (D[x] + 2) + 2 * st[x] + (mask >> x & 1));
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
      int v = 3 - d;
      if (blue) {
        if (v >= 4)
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
  template <int Dmode> bool solve(int depth = 0, bool fast = false) {
    if (reduce())
      return false;
    ll a, b;
    key2(a, b);
    auto &ref = (Dmode ? finaltab : table)[hashkey(a, b) >> (64 - width)];
    int v = ref.get(a, b);
    if (v != -1)
      return v;
    if constexpr (Dmode > 0) {
      if (!fast) {
        int feasible = table[hashkey(a, b) >> (64 - width)].get(a, b);
        if (feasible == 0)
          return false;
        if (feasible < 0) {
          Q h = *this;
          if (!h.solve<0>(depth))
            return false;
        }
      }
    }
    m ix = 0;
    EACH(i, mask) if (slack(i) >= 4) ix |= 1u << i;
    EACH(i, ix)
    EACH(j, ix & ((1u << i) - 1)) if (slack(i) + slack(j) >=
                                      10 + 2 * int(g[i] >> j & 1)) {

      if (pairtest<Dmode>(i, j)) {
        ref.set(a, b, 1);
        return true;
      }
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
          int instant = h.slack(blues[k].i) >= 5 || h.slack(blues[k].j) >= 5;
          if (!step && !instant)
            continue;
          if (step && depth + 1 >= LIMIT && !instant)
            continue;
          if (h.solve<Dmode>(depth + 1, !step)) {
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
struct Key {
  ll a, b;
  bool operator==(const Key &q) const { return q.a == a && q.b == b; }
};
struct Hash {
  size_t operator()(const Key &q) const { return hashkey(q.a, q.b); }
};
static unordered_set<Key, Hash> qproved, cproved;
ll nbytes = 0;
FILE *out;
void emit(int b) {
  if (b < 0 || b > 255 || fputc(b, out) == EOF)
    abort();
  if (++nbytes % 10000000 == 0)
    fprintf(stderr, "bytes %" PRIu64 " q %zu c %zu cn %" PRIu64 " t %.3lf\n", nbytes,
            qproved.size(), cproved.size(), cn, clock() / 1e6);
}
void emitc(C h) {
  int result = h.simplify();
  if (!result)
    result = h.hall();
  if (result) {
    if (result < 0)
      abort();
    return;
  }
  ll a, b;
  h.key(a, b);
  if (!cproved.insert({a, b}).second)
    return;
  auto reply = [&](int i, int j) {
    C x = h;
    x.move(i, j, 0);
    Move choices[60];
    int q = x.moves(choices, true);
    for (int k = 0; k < q; ++k) {
      C child = x;
      int y = choices[k].i, z = choices[k].j;
      child.move(y, z, 1);
      C test = child;
      if (test.win()) {
        emit(10 * y + z);
        emitc(child);
        return;
      }
    }
    fprintf(stderr, "No cap reply for %d%d\n", i, j);
    abort();
  };
  EACH(i, h.act) {
    EACH(j, h.g[i] & ((1u << i) - 1)) reply(i, j);
    if (!h.g[i] && h.st[i])
      reply(i, i);
  }
}
void emitq(Q q, int depth) {
  if (q.reduce())
    abort();
  ll a, b;
  q.key2(a, b);
  if (!qproved.insert({a, b}).second)
    return;
  m ix = 0;
  EACH(i, q.mask) if (q.slack(i) >= 4) ix |= 1u << i;
  EACH(i, ix)
  EACH(j, ix & ((1u << i) - 1)) if (q.slack(i) + q.slack(j) >=
                                        10 + 2 * int(q.g[i] >> j & 1) &&
                                    q.pairtest<2>(i, j)) {
    emit(10 * i + j);
    emitc(q.merge(i, j));
    return;
  }
  if (depth >= LIMIT)
    abort();
  emit(255);
  auto reply = [&](int i, int j) {
    Q x = q;
    x.move(i, j, 0);
    Move choices[60];
    int n = x.qmoves(choices, true);
    for (int step = 0; step < 2; ++step)
      for (int k = 0; k < n; ++k) {
        Q child = x;
        int y = choices[k].i, z = choices[k].j;
        child.move(y, z, 1);
        bool instant = child.slack(y) >= 5 || child.slack(z) >= 5;
        if (!step && !instant)
          continue;
        if (step && depth + 1 >= LIMIT && !instant)
          continue;
        Q test = child;
        if (test.solve<2>(depth + 1, !step)) {
          emit(10 * y + z);
          emitq(child, depth + 1);
          return;
        }
      }
    fprintf(stderr, "No Q reply for %d%d\n", i, j);
    abort();
  };
  EACH(i, q.act) {
    EACH(j, q.g[i] & ((1u << i) - 1)) reply(i, j);
    if (!q.g[i] && q.st[i])
      reply(i, i);
  }
}

int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  Q x;
  x.act = x.mask = (1u << W) - 1;
  for (int i = 0; i < W; ++i) {
    x.g[i] = x.act ^ (1u << i);
    x.D[i] = 3 + (i == 0);
  }
  Q test = x;
  if (!test.solve<2>())
    return 1;
  out = fopen(argv[1], "wb");
  if (!out)
    return 2;
  emitq(x, 0);
  if (fclose(out))
    return 2;
  printf("bytes %" PRIu64 ", open %zu, fixed %zu\n", nbytes, qproved.size(),
         cproved.size());
  return 0;
}
#endif // LIMIT12_PROBE

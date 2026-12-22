#include <algorithm>
#ifdef NDEBUG
#error Assertions must be enabled
#endif
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;
// Compressed star game in odd order. z is the set of free spokes.
// w consists of leaves touched by a played edge between leaves.
constexpr int N = 38;
using mask = unsigned long long;
#define EACH(i, z)                                                             \
  for (mask set_##i = (z), i; set_##i && (i = __builtin_ctzll(set_##i), 1);    \
       set_##i &= set_##i - 1)
constexpr mask bit(int i) { return 1ull << i; }
constexpr int pc(mask x) { return __builtin_popcountll(x); }
long long calls, tests;
struct Pos {
  int n = 0, d[N] = {};
  mask a[N] = {}, z = 0, w = 0;
  void add(int i, int j, int c) {
    assert(i >= 0 && i < n && j >= 0 && j < n && i != j && !(a[i] & bit(j)));
    a[i] |= bit(j);
    a[j] |= bit(i);
    d[i] += c;
    d[j] += c;
    w |= bit(i) | bit(j);
  }
  void spoke(int i, int c) {
    assert(z & bit(i));
    d[i] += c;
    z -= bit(i);
  }
  // Include every active vertex and up to cap representatives of each
  // score class outside it. One or two suffice for Alice's possible moves.
  mask ids(int cap) const {
    int cnt[33] = {};
    mask r = w;
    EACH(i, (bit(n) - 1) ^ w) if (cnt[d[i] + 16]++ < cap) r |= bit(i);
    return r;
  }
  // Full labels on the active graph, counts for all other scores.
  // Outside w, a zero score means a fresh leaf except at the terminal
  // withdrawal stage. That stage has its own memo table and no spokes.
  string key(int k) const {
    assert(pc(w) <= 14);
    for (int i = 0; i < n; ++i)
      assert(-8 <= d[i] && d[i] <= 8);
    string t;
    t += char(k);
    int cnt[33] = {}, idx = 0;
    EACH(i, (bit(n) - 1) ^ w) cnt[d[i] + 16]++;
    for (int x : cnt)
      t += char(x);
    EACH(i, w) {
      int r = 0;
      EACH(j, w & (bit(i) - 1)) r = 2 * r + !!(a[i] & bit(j));
      t += char(d[i] + 30 + 60 * !!(z & bit(i)));
      t += char(r & 127);
      if (idx++ >= 7)
        t += char(r >> 7);
    }
    return t;
  }
};
// Solve the signed isomorphism test with or without a moved endpoint.
// target is the occupied graph after the proposed vertex permutation.
struct Map {
  const Pos *s;
  int mark;
  mask target[N], opt[N];
  int x[N], y[N], l;
  bool rec(int k, mask used) {
    if (k == l)
      return true;
    int i = x[k];
    EACH(j, opt[i] & ~used) {
      bool ok = true;
      for (int p = 0; p < k; p++)
        if (!!(s->a[i] & bit(x[p])) != !!(target[j] & bit(y[p]))) {
          ok = false;
          break;
        }
      if (ok) {
        y[k] = j;
        if (rec(k + 1, used | bit(j)))
          return true;
      }
    }
    return false;
  }
  bool iso(int p, int q, mask c) {
    // The degree profiles already agree. Explicitly check the still
    // isolated vertices in the source and image as an extra guard.
    assert(pc(c) == l);
    int counts[33] = {};
    for (int i = 0; i < s->n; i++) {
      if (!s->a[i])
        counts[16 + s->d[i]]++;
      if (!target[i])
        counts[16 + (i == p) + (i == q) - s->d[i] - 2 * (i == mark)]--;
    }
    for (int count : counts)
      if (count)
        return false;

    for (int k = 0; k < l; k++) {
      int i = x[k];
      mask v = 0;
      EACH(j, c)
      if (s->d[i] + s->d[j] + 2 * (int(j) == mark) ==
              (int(j) == p) + (int(j) == q) &&
          pc(s->a[i]) == pc(target[j]))
        v |= bit(j);
      if (!v)
        return false;
      opt[i] = v;
    }
    sort(x, x + l, [&](int i, int j) {
      return 32 * pc(opt[i]) - pc(s->a[i]) < 32 * pc(opt[j]) - pc(s->a[j]);
    });
    return rec(0, 0);
  }
  bool test(const Pos &g, int except = -1) {
    mark = except;
    auto z = [&](int i) { return g.d[i] + 2 * (i == mark); };
    ++tests;
    s = &g;
    l = 0;
    EACH(i, g.w) x[l++] = i;
    // Histogram of (degree,score) minus (degree,negative score).
    // This only filters candidates. iso() checks the full certificate.
    int bal[400] = {}, diff = 0;
    auto key = [](int f, int d) { return f * 24 + 12 + d; };
    auto push = [&](int i, int c) {
      diff -= abs(bal[i]);
      bal[i] += c;
      diff += abs(bal[i]);
    };
    for (int i = 0; i < g.n; i++) {
      target[i] = g.a[i];
      push(key(pc(g.a[i]), g.d[i]), 1);
      push(key(pc(g.a[i]), -z(i)), -1);
    }
    if (diff > 4)
      return false;
    int sum = (mark >= 0);
    for (int i = 0; i < g.n; i++)
      sum += g.d[i];
    if (sum == 0)
      return !diff && iso(-1, -1, g.w);
    assert(sum == 1);
    mask all = g.ids(2);
    if (mark >= 0)
      all |= bit(mark);
    if (diff == 2)
      EACH(i, all) {
        int e = pc(g.a[i]);
        if (bal[key(e, -z(i))] == -1 && bal[key(e, 2 - z(i))] == 1 &&
            iso(i, i, g.w))
          return true;
      }
    EACH(i, g.w) EACH(j, all) {
      int e = pc(g.a[i]);
      if (pc(g.a[j]) != e - 1)
        continue;
      int a = key(e, -z(i)), b = key(e - 1, -z(j)), c = key(e - 1, 1 - z(i)),
          d = key(e, 1 - z(j));
      push(a, 1);
      push(b, 1);
      push(c, -1);
      push(d, -1);
      if (!diff)
        EACH(v, g.a[i] & ~g.a[j] & ~bit(j)) {
          target[v] ^= bit(i) | bit(j);
          target[i] ^= bit(v);
          target[j] ^= bit(v);
          if (iso(i, j, (g.w | bit(j)) ^ (!target[i] ? bit(i) : 0u)))
            return true;
          target[v] ^= bit(i) | bit(j);
          target[i] ^= bit(v);
          target[j] ^= bit(v);
        }
      push(a, -1);
      push(b, -1);
      push(c, 1);
      push(d, 1);
    }
    return false;
  }
};
unordered_map<string, bool> done;

// Retire an occupied pair of sum zero with identical outside rows.
long long expanded;
bool test(const Pos &s, int mark = -1) {
  // At most seven edges in the occupied graph, so at least three
  // free edges remain when there are five or more survivors.
  if (s.n < 5)
    return false;
  if (Map().test(s, mark))
    return true;
  // In the first-player test the comparison may use an auxiliary
  // mark anywhere, or no mark. In the last-spoke test the mark is fixed.
  if (mark < 0)
    EACH(a, s.ids(1)) if (Map().test(s, a)) return true;
  static unordered_map<string, bool> terminal;
  assert(!s.z);
  auto h =
      s.key(0); // Include the marked active rank in the compressed order, or
  // the marked isolated score. Raw labels of inactive leaves are immaterial.
  if (mark < 0)
    h += char(0);
  else if (s.w & bit(mark))
    h += char(1 + pc(s.w & (bit(mark) - 1)));
  else
    h += char(40 + s.d[mark]);
  auto z = terminal.find(h);
  if (z != terminal.end())
    return z->second;
  expanded++;
  auto avail = s.ids(2);
  EACH(i, avail) EACH(j, avail & (bit(i) - 1) & s.a[i]) {
    auto pair = bit(i) | bit(j);
    if (mark == int(i) || mark == int(j))
      continue;
    if (s.d[i] + s.d[j] || (s.a[i] ^ s.a[j]) != pair)
      continue;
    Pos p;
    int t[N];
    for (int a = 0; a < s.n; a++)
      if (!(pair & bit(a))) {
        t[a] = p.n++;
        EACH(b, s.a[a] & (bit(a) - 1) & ~pair) p.add(t[a], t[b], 1);
      }
    for (int a = 0; a < s.n; a++)
      if (!(pair & bit(a)))
        p.d[t[a]] = s.d[a];
    if (test(p, mark < 0 ? -1 : t[mark]))
      return terminal[h] = true;
  }
  return terminal[h] = false;
}

// Saturation thresholds for opposite-sign pairs and fresh leaves.
constexpr int maxdebt = 1;
constexpr int c1 = 2, c2 = 4;
bool red(const Pos &s, int k, int debt);
struct Bucket {
  int p = 0, m = 0, f = 0;
  Bucket(const Pos &s) {
    EACH(i, (bit(s.n) - 1) ^ s.w) {
      if (s.z & bit(i))
        f++;
      else if (s.d[i] == 1)
        p++;
      else {
        assert(s.d[i] == -1);
        m++;
      }
    }
  }
  int pair() const { return min(p, m); }
};
Pos compact(const Pos &s, int delta, int f) {
  Pos p;
  int t[N];
  EACH(i, s.w) {
    t[i] = p.n++;
    if (s.z & bit(i))
      p.z |= bit(t[i]);
    EACH(j, s.a[i] & (bit(i) - 1)) p.add(t[i], t[j], 1);
  }
  EACH(i, s.w) p.d[t[i]] = s.d[i];
  Bucket b(s);
  assert(p.n + b.p + b.m + 2 * delta + f <= N);
  for (int i = 0; i < b.p + delta; i++)
    p.d[p.n++] = 1;
  for (int i = 0; i < b.m + delta; i++)
    p.d[p.n++] = -1;
  for (int i = 0; i < f; i++)
    p.z |= bit(p.n++);
  return p;
}
// Quantify over all possible clipped outcomes of this reply.
// A saturated parent class may have hidden arbitrarily many pairs.
bool child(const Pos &parent, int k0, int d0, const Pos &s, int k, int d) {
  Bucket b(parent), a(s);
  int f = min(a.f, c2 + ((a.f - c2) & 1));
  int m = min(a.pair(), c1);
  int endf = b.f >= c2 ? c2 + ((f - c2) & 1) : f;
  int endm = b.pair() >= c1 ? c1 : m;
  for (int f1 = f; f1 <= endf; f1 += 2)
    for (int m1 = m; m1 <= endm; m1++) {
      Pos t = compact(s, m1 - a.pair(), f1);
      if (t.n < 6 && m1 < c1 && f1 < c2)
        continue;
      // A recurrence to the exact parent type is justified by induction
      // on the number of moves left in the uncompressed real position.
      if (k == k0 && d == d0 && t.key(0) == parent.key(0))
        continue;
      if (!red(t, k, d))
        return false;
    }
  return true;
}
bool blue(const Pos &parent, int k0, int d0, const Pos &s, int k, int debt) {
  // debt counts red interruptions minus blue plays between leaves.
  auto leaf = [&]() {
    if (debt < 0)
      return false;
    mask u = s.ids(2);
    EACH(i, u) EACH(j, u & (bit(i) - 1) & ~s.a[i]) {
      Pos p = s;
      p.add(i, j, -1);
      if (child(parent, k0, d0, p, k, debt - 1))
        return true;
    }
    return false;
  };
  auto spoke = [&]() {
    // Compare Alice moving first after blue takes the last spoke
    // with Bob moving first when that spoke is conceded to red.
    if (!debt && pc(s.z) == 1) {
      Pos p = s;
      p.spoke(__builtin_ctzll(s.z), -1);
      return p.n >= 5 && test(p, __builtin_ctzll(s.z));
    }
    if (int(pc(s.z)) <= debt + 2 || debt > maxdebt)
      return false;
    EACH(j, s.ids(1) & s.z) {
      Pos q = s;
      q.spoke(j, -1);
      if (child(parent, k0, d0, q, k, debt))
        return true;
    }
    return false;
  };
  return k == 0 ? leaf() || spoke() : spoke() || leaf();
}
bool red(const Pos &s, int k, int debt) {
  ++calls;
  assert(s.z && 0 <= k && k <= 3 && -1 <= debt && debt <= 1);
  auto h = s.key(k + 5 * (debt + 1));
  auto v = done.find(h);
  if (v != done.end())
    return v->second;
  EACH(i, s.ids(1) & s.z) {
    Pos p = s;
    p.spoke(i, 1);
    if (!p.z) {
      assert(pc(s.z) == 1);
      if (debt != -1 || !test(p))
        return done[h] = false;
      continue;
    }
    if (!blue(s, k, debt, p, k, debt))
      return done[h] = false;
  }
  if (k) {
    mask u = s.ids(2);
    EACH(i, u) EACH(j, u & (bit(i) - 1) & ~s.a[i]) {
      Pos p = s;
      p.add(i, j, 1);
      if (!blue(s, k, debt, p, k - 1, debt + 1))
        return done[h] = false;
    }
  }
  return done[h] = true;
}
int main() {
  // The first spoke has been answered with another. We allow any
  // positive number of such rounds before the first interruption.
  for (int i = 1; i <= 2; i++)
    for (int j : {2, 4}) {
      if (i == 1 && j == 2)
        continue;
      Pos s;
      s.n = 2 * i + j;
      for (int t = 0; t < i; t++) {
        s.d[t] = 1;
        s.d[t + i] = -1;
      }
      s.z = bit(s.n) - bit(2 * i);
      assert(red(s, 3, 0));
      printf("Verified %d pairs and %d free spokes after clipping\n", i, j);
    }
  printf("%lld calls, %lld symmetry tests, %zu stored positions\n", calls,
         tests, done.size());
}

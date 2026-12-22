#define main proposed_main
#include "split_win.cpp"
#undef main
#include <array>
#include <cassert>
#include "record15.h"
#include <unordered_set>
using U = __uint128_t;
struct H {
  size_t operator()(U k) const {
    return uint64_t(k * 0x876849c7dca98793ULL) ^
           uint64_t(k >> 64) * 0xa643a5339643552bULL;
  }
};
unordered_set<U, H> verified, initial;
long long reps = 0, one = 0, proj = 0, singles = 0, unrolled = 0, halln = 0,
          cand[2][2][9];
using mask_t = unsigned;
int fst(mask_t x) { return __builtin_ctz(x); }
int pop(mask_t x) { return __builtin_popcount(x); }
struct B {
  unsigned g[10] = {};
  int sl[10] = {};
  unsigned alive = 1023, stub = 0;
  void add_edge(int i, int j) {
    assert(i != j);
    g[i] ^= 1 << j;
    g[j] ^= 1 << i;
  }
  void take(int i, int j, int color) {
    if (i == j) {
      assert(stub >> i & 1);
      stub ^= 1 << i;
    } else {
      assert(g[i] >> j & 1);
      add_edge(i, j);
      sl[j] += color;
    }
    sl[i] += color;
  }
  U key() const {
    unsigned v[10] = {};
    long long h[10] = {}, w[10] = {};
    int n = 0;
    for (int i = 0; i < 10; ++i)
      if (alive >> i & 1) {
        v[n++] = i;
        w[i] = 71881 * pop(g[i]) + 17333 * sl[i] + 113 * ((stub >> i) & 1);
      }
    for (int i = 0; i < 10; ++i)
      if (alive >> i & 1) {
        h[i] = w[i] * 67901;
        for (auto f = g[i]; f; f &= f - 1) {
          long long z = w[fst(f)];
          h[i] += z * z;
        }
      }
    sort(v, v + n,
         [&](int i, int j) { return h[i] != h[j] ? h[i] < h[j] : i < j; });
    U k = 1;
    for (int i = 0; i < n; ++i) {
      int u = v[i];
      assert(-15 <= sl[u] && sl[u] < 17);
      k = k * 64 + 2 * (sl[u] + 15) + ((stub >> u) & 1);
      for (int j = 0; j < i; ++j)
        k = k * 2 + ((g[u] >> v[j]) & 1);
    }
    return k;
  }
  struct Match {
    unsigned owns[10] = {};
    int left[10] = {};
    unsigned visit;
    bool add(int i) {
      if (visit >> i & 1)
        return false;
      visit |= 1 << i;
      if (left[i]) {
        --left[i];
        return true;
      }
      for (unsigned f = owns[i]; f; f &= f - 1) {
        int j = fst(f);
        if (add(j)) {
          owns[i] ^= 1 << j;
          owns[j] |= 1 << i;
          return true;
        }
      }
      return false;
    }
  };
  unsigned critical(int &def) const {
    Match a;
    unsigned bad = 0;
    def = 0;
    for (int i = 0; i < 10; ++i)
      a.left[i] = sl[i];
    for (int i = 0; i < 10; ++i)
      for (unsigned f = g[i] & ((1 << i) - 1); f; f &= f - 1) {
        int j = fst(f);
        a.visit = 0;
        if (a.add(i))
          a.owns[i] |= 1 << j;
        else if (a.add(j))
          a.owns[j] |= 1 << i;
        else {
          bad |= (1 << i) | (1 << j);
          ++def;
        }
      }
    unsigned F = bad;
    while (F) {
      int i = fst(F);
      F = (F & (F - 1)) | (a.owns[i] & ~bad);
      bad |= a.owns[i];
    }
    int val = 0;
    for (unsigned f = bad; f; f &= f - 1) {
      int i = fst(f);
      val += pop(g[i] & f) - sl[i];
    }
    assert(val == def);
    return bad;
  }
  void project(unsigned keep) {
    for (int i = 0; i < 10; ++i) {
      if (keep >> i & 1) {
        stub ^= (pop(g[i] & ~keep) % 2) << i;
        g[i] &= keep;
      } else
        g[i] = 0;
    }
    alive = keep;
    stub &= keep;
  }
  struct M {
    int i, j, w;
  };
  int moves(M *out, bool blue) const {
    int n = 0;
    unsigned urgent = 0;
    int w[10];
    for (unsigned f = alive; f; f &= f - 1) {
      int i = fst(f), s = sl[i];
      if (s < 0) {
        assert(blue);
        urgent |= 1 << i;
      }
      w[i] = 1000 / (s + 2) +
             (blue ? -1 : 1) * 12 * (pop(g[i]) + ((stub >> i) & 1) - s);
    }
    for (unsigned f = alive; f; f &= f - 1) {
      int i = fst(f);
      for (unsigned e = g[i] & f; e; e &= e - 1) {
        int j = fst(e);
        if (!(urgent & ~((1 << i) | (1 << j))))
          out[n++] = {i, j, w[i] + w[j]};
      }
      if ((stub >> i & 1) && !(urgent & ~(1 << i)))
        out[n++] = {i, i, w[i]};
    }
    sort(out, out + n, [](const M &i, const M &j) { return i.w > j.w; });
    return n;
  }
  bool win() {
    unsigned z = 0;
    for (unsigned f = alive; f; f &= f - 1) {
      int i = fst(f);
      if (sl[i] < 0)
        return false;
      assert((pop(g[i]) + ((stub >> i) & 1) - sl[i]) % 2 == 0);
      if (!sl[i]) {
        if (g[i] & z)
          return false;
        z |= 1 << i;
      }
    }
    int def;
    unsigned need = critical(def);
    if (!need) {
      ++halln;
      return true;
    }
    if (need != alive) {
      project(need);
      ++proj;
    }
    auto k = key();
    if (verified.count(k))
      return true;
    M r[55];
    int n = moves(r, false);
    assert(n);
    for (int i = 0; i < n; ++i) {
      B a = *this;
      a.take(r[i].i, r[i].j, -1);
      M b[55];
      int count = a.moves(b, true);
      bool ok = false;
      for (int j = 0; j < count && !ok; ++j) {
        B h = a;
        h.take(b[j].i, b[j].j, 1);
        ok = h.win();
      }
      if (!ok)
        return false;
    }
    if (def == 1)
      ++one;
    unrolled += n;
    singles += pop(stub);
    verified.insert(k);
    if (verified.size() % 1000000 == 0)
      fprintf(stderr, "verified %zu fixed\n", verified.size());
    return true;
  }
};
struct Initial {
  int d[10] = {1, 1, 1, 1, 1, -1, -1, -1, -1, -1};
  unsigned graph[10];
  Initial() {
    for (int i = 0; i < 10; ++i)
      graph[i] = 1023 ^ (1 << i);
  }
  void take(int i, int j, int sign) {
    assert(graph[i] >> j & 1);
    graph[i] ^= 1 << j;
    graph[j] ^= 1 << i;
    d[i] += sign;
    d[j] += sign;
  }
  B target(int t, int p, int q = -1) const {
    B h;
    for (int i = 0; i < 10; ++i)
      h.sl[i] = t - d[i];
    if (q < 0)
      h.sl[p] = -t - d[p];
    else {
      h.alive ^= 1 << q;
      h.sl[p] = 2 - 2 * t - d[p] - d[q];
    }
    for (int i = 0; i < 10; ++i)
      for (int j = 0; j < i; ++j)
        if (graph[i] >> j & 1) {
          int a = i == q ? p : i, b = j == q ? p : j;
          if (a == b)
            h.sl[p] -= 2;
          else
            h.add_edge(a, b);
        }
    return h;
  }
  void verify(Q x, int rounds) const {
    B k;
    for (int i = 0; i < 10; ++i) {
      assert(graph[i] == x.g[i]);
      assert(d[i] == 4 - x.slack(i));
      k.g[i] = graph[i];
      k.sl[i] = d[i];
    }
    U key = k.key();
    if (initial.count(key))
      return;
    for (int t : {4, 2}) {
#ifdef ONLY_FOUR
      if (t != 4)
        continue;
#endif
      for (int i = 0; i < 10; ++i)
        if (d[i] <= 1 - t) {
          for (int j = -1; j < 10; ++j)
            if (i != j) {
              if (j < 0 && d[i] > -t)
                continue;
              if (j >= 0 && d[i] + d[j] > 2 - 2 * t)
                continue;
              C f = x;
              if (j < 0) {
                for (int u = 0; u < 10; ++u)
                  f.D[u] += (t == 2);
                f.D[i] += t;
              } else
                f = x.merge(i, j, t);
              if (!f.staticCheck() || !f.win())
                continue;
              B h = target(t, i, j);
              if (!h.win()) {
                fprintf(stderr, "bad target! t %d i %d j %d\n", t, i, j);
                abort();
              }
              target15(t, i, j, -1);
              ++cand[t == 4][j >= 0][rounds];
              initial.insert(key);
              return;
            }
        }
    }
    emit15(254);
    assert(rounds < LIMIT);
    for (int i = 0; i < 10; ++i)
      for (int j = 0; j < i; ++j)
        if (graph[i] >> j & 1) {
          Q r = x;
          r.move(i, j, 0);
          Initial u = *this;
          u.take(i, j, 1);
          Move candidates[55];
          int l = r.qmoves(candidates, true);
          bool found = false;
          for (int pass = 0; pass < 2 && !found; ++pass)
            for (int k = 0; k < l && !found; ++k) {
              int a = candidates[k].i, b = candidates[k].j;
              Q z = r;
              z.move(a, b, 1);
              Q trial = z;
              if (!trial.solve(rounds + 1, !pass))
                continue;
              Initial v = u;
              v.take(a, b, -1);
              emit15(10 * a + b);
              v.verify(z, rounds + 1);
              found = true;
              ++reps;
            }
          assert(found);
        }
    initial.insert(key);
  }
};
#ifndef PRELOAD10
int main() {
  Q x;
  x.act = x.mask = 1023;
  for (int i = 0; i < 10; ++i) {
    x.D[i] = 2 + (i < 5);
    x.g[i] = 1023 ^ (1 << i);
  }
  LIMIT = 5;
  Q y = x;
  assert(y.solve());
  Initial z;
  z.verify(x, 0);
  printf("open %zu reps %lld fixed %zu one %lld replies %lld singles %lld proj "
         "%lld hall %lld\n",
         initial.size(), reps, verified.size(), one, unrolled, singles, proj,
         halln);
  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 2; ++j) {
      printf("t=%d %s", 2 + 2 * i, j ? "pair" : "single");
      for (auto k : cand[i][j])
        printf(" %lld", k);
      puts("");
    }
}

#endif

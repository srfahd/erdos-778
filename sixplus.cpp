// Terminal star with six leaves of each sign and one positive red edge.
#ifdef NDEBUG
#error Keep assertions enabled.
#endif
#include <array>
#include <cassert>
#include <cstring>
#include <unordered_map>
#include <unordered_set>
#ifdef GENERATE
#define main unused_split_main
#include "split_win.cpp"
#undef main
#else
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
#endif

using Pos = __uint128_t;
struct HashPos {
  size_t operator()(Pos a) const {
    return uint64_t(a) * 0x291e9af381e1f19dULL ^
           uint64_t(a >> 64) * 0xa770b7d8406bf73bULL;
  }
};
struct Leaves {
  int d[12] = {-1, -1, -1, -1, -1, -1, 1, 1, 1, 1, 1, 1};
  int used[12] = {};

  bool free(int x, int y) const { return !(used[x] >> y & 1); }
  void take(int x, int y, int c) {
    assert(x != y && free(x, y));
    d[x] += c;
    d[y] += c;
    used[x] |= 1 << y;
    used[y] |= 1 << x;
  }

  Pos key(int p[12]) const {
    long long w[12], z[12];
    for (int i = 0; i < 12; ++i) {
      p[i] = i;
      w[i] = 325 * (i < 6) + d[i] * 15 + __builtin_popcount(used[i]);
    }
    for (int i = 0; i < 12; ++i) {
      z[i] = w[i] * 7773141;
      for (int j = 0; j < 12; ++j)
        if (!free(i, j)) z[i] += w[j] * w[j];
    }
    sort(p, p + 12, [&](int i, int j) {
      return z[i] < z[j] || (z[i] == z[j] && i < j);
    });
    Pos k = 1;
    for (int h = 0; h < 12; ++h) {
      int i = p[h];
      assert(d[i] >= -11 && d[i] <= 4);
      k = k * 32 + (d[i] + 11 + 16 * (i < 6));
      for (int t = 0; t < h; ++t) k = k * 2 + free(i, p[t]);
    }
    return k;
  }

#ifdef GENERATE
  bool attempt(int x, int y) const {
    int id[12], n = 0;
    for (int i = 0; i < 12; ++i)
      if (i != x && i != y) id[i] = n++;
    assert(n == 10);
    C h;
    h.act = 1023;
    for (int i = 0; i < 12; ++i) if (i != x && i != y) {
      for (int j = 0; j < 12; ++j)
        if (j != x && j != y && j != i && free(i, j))
          h.g[id[i]] |= 1u << id[j];
      int slack = 4 - d[i] - (free(i, x) != free(i, y));
      int twice = pc(h.g[id[i]]) - slack;
      assert(twice % 2 == 0);
      h.D[id[i]] = twice / 2;
    }
    return h.win();
  }
#else
  void verify(int x, int y) const {
    int a[10], n = 0, unmatched = 0;
    for (int i = 0; i < 12; ++i) if (i != x && i != y)
      a[n++] = i;
    assert(n == 10);
    Board b(10);
    for (int i = 0; i < 10; ++i) {
      for (int j = 0; j < i; ++j)
        if (free(a[i], a[j])) b.flip(i, j);
      int left = free(x, a[i]) + free(y, a[i]);
      unmatched += (left == 1);
      b.s[i] = 4 - d[a[i]] - (left == 1);
    }
    assert(d[x] + d[y] - 2 + unmatched % 2 <= -6);
    for (int i = 0; i < 10; ++i) assert(!b.single(i));
    assert(b.fixed());
  }
#endif
};

#ifdef GENERATE
struct Action { int x, y; bool withdraw; };
static unordered_map<Pos, Action, HashPos> plan;
struct Trial { int i, j, score; };
static bool search(const Leaves &s, int depth) {
  int lo = 10;
  for (int i = 0; i < 12; ++i) {
    if (s.d[i] > 4) return false;
    lo = min(lo, s.d[i]);
    if (s.d[i] == 4)
      for (int j = 0; j < i; ++j)
        if (s.d[j] == 4 && s.free(i, j)) return false;
  }
  if (lo >= -1 && depth == 5) return false;
  int p[12], inv[12];
  Pos k = s.key(p);
  auto it = plan.find(k);
  if (it != plan.end()) return it->second.x >= 0;
  for (int i = 0; i < 12; ++i) inv[p[i]] = i;
  for (int y = 1; y < 6; ++y)
    for (int x = 0; x < y; ++x)
      if (s.free(x, y) && s.d[x] + s.d[y] <= -4 && s.attempt(x, y)) {
        plan[k] = {inv[x], inv[y], true};
        return true;
      }
  Trial blue[66];
  int n = 0;
  if (depth < 5)
    for (int j = 1; j < 12; ++j)
      for (int i = 0; i < min(j, 6); ++i)
        if (s.free(i, j) && (j < 6 || s.d[j] >= 3))
          blue[n++] = {i, j, s.d[i] + s.d[j] - 5 * (j >= 6 && s.d[j] >= 4)};
  sort(blue, blue + n, [](Trial x, Trial y) { return x.score < y.score; });
  for (int v = 0; v < n; ++v) {
    Leaves b = s;
    b.take(blue[v].i, blue[v].j, -1);
    Trial red[66];
    int l = 0;
    for (int j = 1; j < 12; ++j)
      for (int i = 0; i < j; ++i)
        if (b.free(i, j)) red[l++] = {i, j, b.d[i] + b.d[j]};
    sort(red, red + l, [](Trial x, Trial y) { return x.score > y.score; });
    bool all = true;
    for (int q = 0; q < l; ++q) {
      Leaves r = b;
      r.take(red[q].i, red[q].j, 1);
      if (!search(r, depth + 1)) {
        all = false;
        break;
      }
    }
    if (all) {
      plan[k] = {inv[blue[v].i], inv[blue[v].j], false};
      return true;
    }
  }
  plan[k] = {-1, -1, false};
  return false;
}
#endif

static unordered_set<Pos, HashPos> seen;
static long long redMoves, retirements[6], highMoves;
static const char digits[] = "0123456789AB";
static void walk(const Leaves &s, int depth) {
  int p[12];
  Pos k = s.key(p);
  if (seen.count(k)) return;
#ifdef GENERATE
  // A relabeling of a repeated parent can change the order of tied
  // vertices in a child. Obtain advice for its new key if needed.
  if (!plan.count(k)) assert(search(s, depth));
  Action reply = plan.at(k);
  assert(reply.x >= 0);
  int x = p[reply.x], y = p[reply.y];
  if (x > y) swap(x, y);
  bool end = reply.withdraw;
  printf("%c%c%c\n", end ? 'F' : 'B', digits[x], digits[y]);
#else
  int op = getchar(), a = getchar(), b = getchar();
  assert((op == 'F' || op == 'B') && getchar() == '\n');
  auto label = [](int c) {
    assert(c > 0 && c <= 127);
    const char *f = strchr(digits, c);
    assert(f);
    return int(f - digits);
  };
  int x = label(a), y = label(b);
  bool end = op == 'F';
#endif
  assert(0 <= x && x < 6 && x < y && y < 12 && s.free(x, y));
  if (end) {
    assert(y < 6 && s.d[x] + s.d[y] <= -4);
#ifndef GENERATE
    s.verify(x, y);
#endif
    ++retirements[depth];
  } else {
    assert(depth < 5 && (y < 6 || s.d[y] >= 3));
    highMoves += y >= 6;
    Leaves u = s;
    u.take(x, y, -1);
    int n = 0;
    for (int j = 1; j < 12; ++j)
      for (int i = 0; i < j; ++i)
        if (u.free(i, j)) {
          Leaves r = u;
          r.take(i, j, 1);
          walk(r, depth + 1);
          ++n;
        }
    assert(n == 64 - 2 * depth);
    redMoves += n;
  }
  seen.insert(k);
}

int main() {
  Leaves b;
  b.take(6, 7, 1);
#ifdef GENERATE
  assert(search(b, 0));
#endif
  walk(b, 0);
#ifndef GENERATE
  assert(getchar() == EOF);
  printf("verified %lld replies %lld misses\n", fixedResponses, fixedMisses);
#endif
  fprintf(stderr, "%zu records %lld red moves %lld high moves\n",
          seen.size(), redMoves, highMoves);
  for (int i = 0; i <= 5; ++i)
    fprintf(stderr, "%d %lld\n", i, retirements[i]);
}

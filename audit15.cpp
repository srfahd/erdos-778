// Alternative P11 reader. Read the uncompressed certificate on stdin.
// Open states carry explicit singles. Fixed targets use the demand solver
// in split_win.cpp, including its deficiency reduction.
#ifdef NDEBUG
#error Assertions required
#endif
#define main searchmain
#include "split_win.cpp"
#undef main
#include <cassert>
#include <set>
#include <unordered_set>
using U = __uint128_t;
struct HashKey {
  size_t operator()(U k) const {
    return size_t(k) * 0x9E3779B97F4A7C15ULL ^
           size_t(k >> 64) * 0xa643a5339643552bULL;
  }
};
unordered_set<U, HashKey> proved;
long long reads = 0, replycount = 0, drops = 0, commits = 0, endallred = 0,
          extra[3] = {}, expanded = 0, total = 0;
long long types[2][2] = {};
int depthmax = 0;
int raw() {
  int b = getchar();
  assert(b >= 0);
  reads++;
  return b;
}
struct Record {
  int k;
  const char *red, *blue, *gone;
};
const Record rows[] = {
    {0, "bc", "ad", "ad"}, {1, "bd", "bc", "ac"}, {1, "cd", "ad", "cd"},
    {1, "de", "bc", "ac"}, {2, "ce", "bd", "bd"}, {2, "cf", "af", "cf"},
    {2, "fg", "bd", "bd"}, {3, "hi", "df", "df"}, {3, "ch", "df", "df"},
    {3, "bc", "df", "df"}, {3, "bh", "df", "df"}, {3, "ce", "df", "df"},
    {4, "bd", "fh", "fh"}, {4, "bc", "fh", "fh"}, {4, "ce", "fh", "fh"},
    {4, "bj", "fh", "fh"}, {4, "cj", "fh", "fh"}, {4, "jk", "fh", "fh"},
    {2, "bd", "af", "ce"}, {3, "bd", "bc", "eg"}, {2, "bf", "af", "ce"},
    {1, "bc", "de", "de"}, {2, "bc", "de", "de"},
};
// Sort each pair of leaf classes independently of the vertex names.
int interruption(int k, int i, int j) {
  assert(1 <= i && i <= 10 && 1 <= j && j <= 10 && i != j);
  auto color = [&](int v) { return v > 2 * k ? 2 : (v - 1) % 2; };
  int x = color(i), y = color(j);
  return 100 * k + 10 * max(x, y) + min(x, y);
}

struct Pos {
  unsigned active = 0, g[11] = {};
  int d[11] = {}, stub[11] = {};
  Pos(int n) {
    active = (1u << n) - 1;
    for (int i = 0; i < n; ++i)
      g[i] = active ^ (1 << i);
  }
  int incidents(int i) const { return pc(g[i]) + stub[i]; }
  bool free(int i, int j) const {
    assert(0 <= i && i < 11 && 0 <= j && j < 11 && (active >> i & 1) &&
           (active >> j & 1));
    return i == j ? stub[i] > 0 : g[i] >> j & 1;
  }
  void play(int i, int j, int c) {
    assert(free(i, j));
    d[i] += c;
    if (i == j)
      --stub[i];
    else {
      d[j] += c;
      g[i] -= 1 << j;
      g[j] -= 1 << i;
    }
  }
  void discard(int i, int j) {
    assert(0 <= i && i < 11 && 0 <= j && j < 11 && i != j);
    bool internal = free(i, j);
    int sum = d[i] + d[j] + 2 * internal + (stub[i] + stub[j]) % 2;
    active ^= (1u << i) | (1u << j);
    EACH(v, active) {
      int n = pc(g[v] & ~active);
      g[v] &= active;
      // Two crossing edges split. One creates a single at the survivor.
      if (n == 1) {
        ++sum;
        stub[v]++;
        stub[v] %= 2;
      }
    }
    assert(sum <= 0);
  }
  // Retain the transcript's vertex order but pack a separate single bit,
  // a six-bit score and the whole triangle, prefixed with the vertex count.
  U key(bool split) const {
    int p[10], n = 0;
    long long w[10], q[10];
    EACH(i, active) {
      assert(i < 10 && stub[i] >= 0 && stub[i] <= 1 &&
             ((d[i] + incidents(i)) % 2 == 0) && -20 <= d[i] && d[i] <= 20);
      p[n++] = i;
      w[i] = split ? 71881 * pc(g[i]) + 17333 * d[i] : 64 * pc(g[i]) + d[i];
    }
    EACH(i, active) {
      q[i] = w[i] * (split ? 67901 : 4096);
      EACH(j, g[i]) q[i] += split ? w[j] * w[j] : w[j];
    }
    sort(p, p + n,
         [&](int i, int j) { return q[i] == q[j] ? i < j : q[i] < q[j]; });
    U x = n;
    for (int a = 0; a < n; a++)
      x = 128 * x + 2 * (d[p[a]] + 20) + stub[p[a]];
    for (int a = 0; a < n; a++)
      for (int b = a + 1; b < n; b++)
        x = 2 * x + ((g[p[b]] >> p[a]) & 1);
    return x;
  }
  void check_target(int p, int q, int k, int t) const {
    assert((t == 2 || t == 4) && p >= 0 && p < 10 && (active >> p & 1));
    assert(k >= -1 && k < 10);
    assert(q == -1 || (q >= 0 && q < 10 && q != p && (active >> q & 1)));
    C result;
    result.act = active;
    EACH(v, active) {
      result.st[v] = stub[v];
      result.D[v] = (incidents(v) + d[v] - t) / 2;
    }
    if (q < 0) {
      assert(k < 0);
      result.D[p] += t;
    } else {
      result.act ^= 1u << q;
      result.st[p] += stub[q];
      result.D[p] += result.D[q] + 2 * t - 1;
    }
    // Pair the internal move with a crossing edge if requested. This
    // supplies at least one joint incidence, without giving k any credit.
    int reserved = -1;
    if (k >= 0) {
      assert(q >= 0 && k != p && k != q && free(p, q));
      int n = int(free(p, k)) + free(q, k);
      assert(n);
      ++extra[n];
      reserved = free(q, k) ? q : p;
      --result.D[p];
    }
    // Relabel the endpoints of every remaining edge. A duplicate supplies
    // one blue incidence at each end. Ignore any unreserved internal edge.
    EACH(i, active) EACH(j, g[i] & ((1u << i) - 1)) {
      int x = i, y = j;
      if ((x == reserved && y == k) || (x == k && y == reserved))
        continue;
      int a = x == q ? p : x, b = y == q ? p : y;
      if (a == b)
        continue;
      if ((result.g[a] >> b) & 1) {
        --result.D[a];
        --result.D[b];
      }
      result.g[a] ^= 1u << b;
      result.g[b] ^= 1u << a;
    }
    ++types[t == 4][q >= 0];
    assert(result.win());
    ++commits;
  }
  void walk(bool split, int depth = 0) const {
    U h = key(split);
    if (split)
      assert(depth <= 5);
    if (proved.count(h))
      return;
    depthmax = max(depthmax, depth);
    int op = raw();
    if (op < 128) {
      int r = raw();
      check_target(op / 11, op % 11 - 1, r % 11 - 1, 2 + r / 11);
    } else if (op == 255) {
      assert(!split);
      int hi = -100, lo = 100;
      EACH(v, active) {
        int m = d[v] + incidents(v);
        hi = max(hi, m);
        lo = min(lo, m);
      }
      assert(hi + lo <= 0);
      ++endallred;
    } else if (op == 254) {
      int n = 0;
      EACH(i, active) {
        unsigned moves = g[i] & ((1u << i) - 1);
        if (stub[i])
          moves |= 1u << i;
        EACH(j, moves) {
          Pos child = *this;
          child.play(i, j, 1);
          ++n;
          int r = raw();
          assert(r / 10 >= r % 10);
          child.play(r / 10, r % 10, -1);
          ++replycount;
          child.walk(split, depth + 1);
        }
      }
      assert(n > 0);
      expanded++;
    } else {
      assert(!split && (op - 128) / 10 < 9 &&
             (op - 128) / 10 > (op - 128) % 10);
      Pos child = *this;
      child.discard((op - 128) / 10, (op - 128) % 10);
      drops++;
      child.walk(split, depth);
    }
    proved.insert(h);
  }
};
int main() {
  set<int> pending;
  for (int k = 0; k < 5; k++)
    for (int i = 1; i <= 10; i++)
      for (int j = i + 1; j <= 10; j++)
        pending.insert(interruption(k, i, j));
  assert(pending.size() == 23);
  Pos ten(10);
  for (int i = 0; i < 10; i++)
    ten.d[i] = i < 5 ? 1 : -1;
  ten.walk(true);
  fprintf(stderr, "split=%zu depth=%d replies=%lld targets=%lld\n",
          proved.size(), depthmax, replycount, commits);
  assert(depthmax <= 5);
  total += proved.size();
  for (int group : {0, 1, 2, 3, 4, 6}) {
    long long baseline = replycount;
    proved.clear();
    depthmax = 0;
    for (int no = 0; no < 23; ++no) {
      auto r = rows[no];
      if (group != (no < 18 ? r.k : 6))
        continue;
      assert(pending.erase(interruption(r.k, r.red[0] - 'a', r.red[1] - 'a')) ==
             1);
      Pos b(11);
      b.d[0] = 2;
      for (int i = 1; i <= 2 * r.k; i++)
        b.play(0, i, i & 1 ? 1 : -1);
      b.play(r.red[0] - 'a', r.red[1] - 'a', 1);
      b.play(r.blue[0] - 'a', r.blue[1] - 'a', -1);
      b.discard(r.gone[0] - 'a', r.gone[1] - 'a');
      Pos nine(9);
      int j = 0, idx[11];
      EACH(i, b.active) idx[i] = j++;
      EACH(i, b.active) {
        nine.d[idx[i]] = b.d[i];
        assert(!b.stub[i]);
        nine.g[idx[i]] = 0;
        EACH(v, b.g[i]) nine.g[idx[i]] |= 1u << idx[v];
      }
      nine.walk(false);
      fprintf(stderr, "group %d k%d %s depth %d states=%zu bytes=%lld\n", group,
              r.k, r.red, depthmax, proved.size(), reads);
    }
    total += proved.size();
    fprintf(stderr, "group %d replies %lld\n", group, replycount - baseline);
  }
  assert(pending.empty());
  assert(getchar() == EOF && !ferror(stdin));
  printf("states=%lld expanded=%lld replies=%lld targets=%lld drops=%lld "
         "redEnd=%lld reserved=%lld/%lld singleT2=%lld pairT2=%lld "
         "singleT4=%lld pairT4=%lld\n",
         total, expanded, replycount, commits, drops, endallred, extra[1],
         extra[2], types[0][0], types[0][1], types[1][0], types[1][1]);
}

// Independent byte reader for the joint certificate: incidence vectors,
// score margins, and exact matching of edges into owner slots.
// Run with sh check_joint.sh audit (requires GCC or Clang with 128-bit
// integers).
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <unordered_set>
#include <vector>
using namespace std;
using K = __uint128_t;
struct Hash {
  size_t operator()(K k) const {
    uint64_t x = (k >> 64) * 0xa0761d6478bd642full + uint64_t(k);
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ull;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebull;
    return x ^ (x >> 31);
  }
};
unordered_set<K, Hash> seen, one;
long long at = 0, op = 0, fi = 0, ha = 0, cy = 0, me = 0, re = 0, dr = 0,
          ign = 0, par = 0, rs = 0, dom = 0;

FILE *stream;
#define C(x)                                                                   \
  do {                                                                         \
    if (!(x)) {                                                                \
      fprintf(stderr, "%s at line %d, byte %lld\n", #x, __LINE__, at);         \
      exit(1);                                                                 \
    }                                                                          \
  } while (0)
int byte_in() {
  int c = getc(stream);
  C(c != EOF);
  ++at;
  if (!(at % 5000000))
    fprintf(stderr, "%lld bytes, %zu regular, %zu one\n", at, seen.size(),
            one.size());
  return c;
}
int low(int x) { return __builtin_ctz(x); }
int high(int x) { return 31 - __builtin_clz(x); }
int count(int x) { return __builtin_popcount(x); }
int decode(int x) {
  int i = x / 10, j = x % 10;
  C(i < 10 && j <= i);
  return (1 << i) | (1 << j);
}
#define EACH(i, m)                                                             \
  for (int left_##i = (m), i; left_##i && ((i = low(left_##i)), true);         \
       left_##i &= left_##i - 1)
struct Position {
  int active = 1023, allowed = 1023;
  int margin[10] = {1, 3, 3, 3, 3, 3, 3, 3, 3, 3};
  int n = 0;
  uint16_t move[45] = {};
  // Projections can create parallel vectors. Cancel pairs with equal supports
  // (one red, one blue), preserving the margin of every active coordinate.
  void project(int keep, int into = -1, int from = -1) {
    active = keep;
    int pos = 0, used[10] = {};
    for (int k = 0; k < n; k++) {
      int edge = move[k];
      if (from >= 0 && (edge >> from & 1)) {
        if (edge >> into & 1) {
          margin[into] -= 2;
          ign++;
          continue;
        }
        edge |= (1 << into);
      }
      edge &= keep;
      if (!edge)
        continue;
      int h = high(edge), l = low(edge);
      if (used[h] >> l & 1) {
        if (h == l)
          rs++;
        else
          par++;
      }
      used[h] ^= 1 << l;
    }
    EACH(i, keep) {
      if (used[i] >> i & 1)
        move[pos++] = 1 << i;
      EACH(j, used[i] ^ (used[i] & (1 << i))) move[pos++] = (1 << i) | (1 << j);
    }
    n = pos;
  }
  void claim(int edge, int sign) {
    int k = 0;
    while (k < n && move[k] != edge)
      k++;
    C(k < n);
    move[k] = move[--n];
    EACH(v, edge) margin[v] += sign;
  }
};
struct Graph {
  int nb[10] = {}, singles = 0;
  Graph(const Position &p) {
    for (int k = 0; k < p.n; k++) {
      int m = p.move[k], i = low(m), j = high(m);
      if (i == j)
        singles |= m;
      else {
        nb[i] |= 1 << j;
        nb[j] |= 1 << i;
      }
    }
  }
  int load(int i) const { return count(nb[i]) + (singles >> i & 1); }
  // Format requires the same relabeling order. Equality uses exact margins,
  // eligibility and all remaining moves, independent of the sort weights.
  K key(const Position &p) const {
    long long val[10], w[10];
    int seq[10], l = 0;
    EACH(i, p.active) {
      int t = load(i) - p.margin[i];
      C(t % 2 == 0);
      val[i] = 1 + 4099 * count(nb[i]) + 257 * (t / 2 + 2 * (p.allowed != 0)) +
               17 * (singles >> i & 1) + 13761 * (p.allowed >> i & 1);
    }
    EACH(i, p.active) {
      long long a = 177701 * val[i];
      EACH(j, nb[i]) a += val[j] * val[j];
      w[i] = a;
      int k = l++;
      while (k && w[seq[k - 1]] > a) {
        seq[k] = seq[k - 1];
        --k;
      }
      seq[k] = i;
    }
    K x = l;
    for (int a = 0; a < l; a++) {
      int i = seq[a];
      C(-10 <= p.margin[i] && p.margin[i] <= 21);
      x = x * 32 + (p.margin[i] + 10);
      x = x * 2 + (p.allowed >> i & 1);
      x = x * 2 + (singles >> i & 1);
      for (int b = 0; b < a; b++)
        x = x * 2 + (nb[i] >> seq[b] & 1);
    }
    return x;
  }
  // Match each edge to one endpoint, adding one edge at a time. If both
  // destinations are full, look for a chain of owner changes to a vacancy.
  // Leave the failed edges unmatched. This gives a primal/dual certificate.
  pair<int, int> hall(const Position &p) const {
    int owned[10] = {}, room[10], vacant = 0, conflict = 0, missed = 0;
    EACH(i, p.active) {
      C(p.margin[i] >= 0);
      room[i] = p.margin[i];
      if (room[i])
        vacant |= 1 << i;
    }
    for (int k = 0; k < p.n; k++) {
      int m = p.move[k];
      if ((m & (m - 1)) == 0)
        continue;
      int u;
      if (m & vacant) {
        u = low(m & vacant);
      } else {
        int marked = m, todo = m, prev[10], v = -1;
        while (todo) {
          int x = low(todo);
          todo ^= 1 << x;
          int more = owned[x] & ~marked;
          if (more & vacant) {
            v = low(more & vacant);
            prev[v] = x;
            break;
          }
          EACH(w, more) prev[w] = x;
          marked |= more;
          todo |= more;
        }
        if (v < 0) {
          ++missed;
          conflict |= m;
          continue;
        }
        if (!--room[v])
          vacant ^= 1 << v;
        while (!(m >> v & 1)) {
          int x = prev[v];
          owned[v] |= 1 << x;
          owned[x] ^= 1 << v;
          v = x;
        }
        u = v;
        room[u]++;
        vacant |= 1 << u;
      }
      owned[u] |= m ^ (1 << u);
      if (!--room[u])
        vacant ^= 1 << u;
    }
    // A maximizing set must contain all missed edges and must be closed
    // under ownership. Check equality of the resulting lower and upper bounds.
    int core = conflict;
    for (int todo = core; todo;) {
      int i = low(todo);
      todo ^= 1 << i;
      todo |= owned[i] & ~core;
      core |= owned[i];
    }
    int twice = 0;
    EACH(i, core) twice += count(nb[i] & core) - 2 * p.margin[i];
    C(twice == 2 * missed);
    return {missed, core};
  }
  bool hasCycle(int x) const {
    // Leaf peeling, independently of any connectedness assumption.
    for (;;) {
      int y = x;
      EACH(i, x) if (count(nb[i] & x) < 2) y ^= 1 << i;
      if (x == y)
        return y != 0;
      x = y;
    }
  }
};
void openPlay(Position);
void fixedPlay(Position);
void branch(const Position &p, const Graph &g) {
  int tried = 0;
  for (int k = 0; k < p.n; k++) {
    int m = p.move[k];
    if (count(m) == 1 && g.nb[low(m)]) {
      ++dom;
      continue;
    }
    ++re;
    ++tried;
    Position q = p;
    q.claim(m, -1);
    q.claim(decode(byte_in()), +1);
    if (q.allowed)
      openPlay(q);
    else
      fixedPlay(q);
  }
  C(tried);
}
void openPlay(Position p) {
  Graph a(p);
  EACH(i, p.allowed) if (p.margin[i] + a.load(i) < 6) p.allowed ^= 1 << i;
  C(p.allowed);
  // Drop every noncandidate able to cover its goal by pairing its own
  // singles. The condition in margins is deg + (#singles mod 2) <= margin.
  int alive = p.active;
  for (;;) {
    int before = alive;
    EACH(i, before & ~p.allowed) {
      int d = count(a.nb[i] & alive);
      if (p.margin[i] >= d + ((a.load(i) - d) & 1)) {
        alive ^= 1 << i;
        ++dr;
      }
    }
    if (alive == before)
      break;
  }
  p.project(alive);
  Graph b(p);
  K z = b.key(p);
  if (seen.count(z))
    return;
  ++op;
  int c = byte_in();
  if (c == 255)
    branch(p, b);
  else {
    int u = decode(c);
    C(count(u) == 2 && (u & p.allowed) == u);
    int target = high(u), source = low(u);
    ++me;
    p.allowed = 0;
    // Unfinished coordinates have current red score 3 - margin.
    // The pair goal is score <= -4, hence subtract 10.
    p.margin[target] += p.margin[source] - 10;
    p.project(p.active ^ (1 << source), target, source);
    fixedPlay(p);
  }
  C(seen.insert(z).second);
}

// For deficiency one, verify all red moves by generating explicit blue
// replies down to d=0. No classification theorem for d=1 is used.
long long options = 0, picked = 0, iterated = 0, singlesProof = 0;
void d1(Position p, int core) {
  p.project(core);
  Graph g(p);
  K z = g.key(p);
  if (one.count(z))
    return;
  for (int r = 0; r < p.n; r++) {
    int m = p.move[r];
    ++options;
    if (count(m) == 1)
      ++singlesProof;
    Position q = p;
    q.claim(m, -1);
    bool ok = false;
    // Try edges hitting the red endpoints first, then all others.
    for (int pass = 0; pass < 2 && !ok; pass++)
      for (int k = 0; k < q.n && !ok; k++) {
        int b = q.move[k];
        if ((!(b & m)) != pass)
          continue;
        Position t = q;
        t.claim(b, +1);
        ++iterated;
        bool bad = false;
        EACH(i, m) if (t.margin[i] < 0) bad = true;
        if (bad)
          continue;
        Graph h(t);
        auto [d, s] = h.hall(t);
        if (!d)
          ok = true;
        else if (d == 1 && h.hasCycle(s)) {
          d1(t, s);
          ok = true;
        }
      }
    C(ok);
    ++picked;
  }
  C(one.insert(z).second);
}

void fixedPlay(Position p) {
  Graph a(p);
  auto [d, s] = a.hall(p);
  if (!d) {
    ++ha;
    return;
  }
  if (d == 1) {
    C(a.hasCycle(s));
    ++cy;
    d1(p, s);
    return;
  }
  p.project(s);
  Graph b(p);
  K z = b.key(p);
  if (seen.count(z))
    return;
  ++fi;
  branch(p, b);
  C(seen.insert(z).second);
}
int main(int argc, char **argv) {
  C(argc == 2);
  stream = fopen(argv[1], "rb");
  C(stream);
  Position p;
  for (int x = 1; x < 1024; x++)
    if (count(x) == 2)
      p.move[p.n++] = x;
  seen.reserve(3500000);
  openPlay(p);
  C(getc(stream) == EOF && !ferror(stream));
  fclose(stream);
  printf("%zu independent d1 positions, %lld replies for %lld red moves incl. "
         "%lld singles, %lld attempts.\n",
         one.size(), picked, options, singlesProof, iterated);
  printf("%lld bytes, %lld replies, %lld open, %lld fixed, %lld hall, %lld "
         "cycle, %lld merged, %lld dropped, %lld ignored, %lld parallel, %lld "
         "reserved, %lld dominated.\n",
         at, re, op, fi, ha, cy, me, dr, ign, par, rs, dom);
  return 0;
}

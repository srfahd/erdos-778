// Check red strategies after the five T prefixes. Search choices are
// sufficient only. A negative result gives no counterclaim for blue.
#define JOINT_HEAP_CACHE
#define TRIANGLE_PREFIX
#define PROBE16 1
#define ALTERNATE16
#include "delay16.cpp"
struct Advice {
  ll code, edges;
};
static Advice adviceT[1u << width];
ll visitedT, edgesT;

struct R : G {
  Key pos(int *p, int *r) const {
    ll h[10], z[10];
    for (int i = 0; i < 10; i++) {
      p[i] = i;
      h[i] = 1 + pc(g[i]) * 4099 + (s[i] + 7) * 257;
    }
    for (int i = 0; i < 10; i++) {
      z[i] = h[i] * 177701u;
      EACH(j, g[i]) z[i] += h[j] * h[j];
    }
    sort(p, p + 10,
         [&](int i, int j) { return z[i] < z[j] || (z[i] == z[j] && i < j); });
    ll a = 1, b = 0;
    for (int i = 0; i < 10; i++) {
      assert(s[p[i]] >= -9 && s[p[i]] <= 9);
      a = 32 * a + s[p[i]] + 10;
      r[p[i]] = i;
    }
    for (int i = 1; i < 10; i++) {
      m e = 0;
      EACH(j, g[p[i]]) e |= 1u << r[j];
      b = (b << i) | (e & ((1u << i) - 1));
    }
    return {a, b};
  }
  bool redFixed(int *goal = nullptr) {
    int mx = *max_element(s, s + 10);
#ifdef EQUAL_RED
    // A joint objective can already work at (t-1,t-1) when the
    // internal edge has gone. Neither endpoint has to reach t yet.
    for (int t = 3; t <= min(mx + 1, 5); t += 2) {
#else
    for (int t = 3; t <= min(mx, 5); t += 2) {
#endif
      Q q;
      q.act = 1023;
      for (int i = 0; i < 10; i++) {
        q.g[i] = g[i];
        q.D[i] = (pc(g[i]) - s[i] + 2 - t) / 2;
      }
      if (!q.staticCheck())
        continue;
      for (int i = 0; i < 10; i++)
#ifdef EQUAL_RED
        if (s[i] >= t - 1) {
#else
        if (s[i] >= t) {
#endif
          C h = q;
          h.D[i] += t - 1;
          if (h.staticCheck() && h.win()) {
            if (goal)
              *goal = 100 * t + 10 * i + i;
            return true;
          }
          for (int j = 0; j < 10; j++)
            if (j != i && s[i] + s[j] >= 2 * t - 2 + 2 * int(g[i] >> j & 1)) {
              C z = q.merge(i, j);
              z.D[i] += 2 * t - 3 - 5;
              if (z.staticCheck() && z.win()) {
                if (goal)
                  *goal = 100 * t + 10 * i + j;
                return true;
              }
            }
        }
    }
    return false;
  }
  int order(Move *ch, bool red) {
    int f[10], n = 0;
    unsigned must = 0, hi = 0;
    for (int i = 0; i < 10; ++i) {
      int d = s[i];
      if (d < -1)
        must |= 1u << i;
      if (d >= 3)
        hi |= 1u << i;
#ifdef EQUAL_RED
      f[i] = d <= -4   ? 99000
             : d <= -2 ? 12000
#else
      f[i] = d <= -2   ? 12000
#endif
             : d == -1 ? 6700
             : d == 3  ? 42000
             : d == 2  ? 9200
             : d == 0  ? 3900
                       : 2800;
      if (!red)
        f[i] = d >= 4   ? 75000
               : d < 0  ? 16000 - d * 8000
               : d == 3 ? 8000
               : d == 0 ? 4400
                        : 2200;
    }
    EACH(i, 1023) EACH(j, g[i] & ((1u << i) - 1)) {
#ifndef OPEN_RED
      unsigned pair = (1u << i) | (1u << j);
#ifdef EQUAL_RED
      if (red && must && !((must | hi) & pair))
#else
      if (red && (must & ~pair) && !(hi & pair))
#endif
        continue;
#endif
      ch[n++] = {f[i] + f[j] + pc(g[i]) + pc(g[j]), int(i), int(j)};
    }
    sort(ch, ch + n);
    return n;
  }
  bool all(int depth) {
    if (redFixed())
      return true;
    if (!depth)
      return false;
    Move list[45];
    int n = order(list, false);
    for (int i = 0; i < n; ++i) {
      R z = *this;
      z.play(list[i].i, list[i].j, -1);
      if (!z.one(depth - 1))
        return false;
    }
    return n > 0;
  }
  bool one(int depth) {
    ++calls;
    int h = max_element(s, s + 10) - s;
    if (s[h] >= 4) {
      if (high(h))
        return true;
      for (int u = 0; u < 10; u++)
        if (u != h && s[u] >= 4 && high(u))
          return true;
    }
#ifdef LOW_RED
#ifdef EQUAL_RED
    int lo = *min_element(s, s + 10);
#ifdef OPEN_RED
    if (lo < -4)
#else
    if (lo < -4 || (lo == -4 && s[h] < 4))
#endif
#else
    if (*min_element(s, s + 10) < -3)
#endif
#else
    if (*min_element(s, s + 10) < -2)
#endif
      return false;
    int p[10], r[10];
    Key k = pos(p, r);
    auto &ref = adviceT[hashkey(k.a, k.b) >> (64 - width)];
    if ((ref.code >> 7) == k.a && ref.edges == k.b)
      return (ref.code & 127) != 0;
    Move list[45];
    int n = order(list, true);
    for (int i = 0; i < n; ++i) {
      R z = *this;
#ifdef FIRST_RED
      if (depth == limit && 10 * list[i].j + list[i].i != FIRST_RED)
        continue;
#endif
      z.play(list[i].i, list[i].j, 1);
      if (z.all(depth)) {

        ref = {(k.a << 7) + 10 * r[list[i].i] + r[list[i].j], k.b};
        return true;
      }
    }
    ref = {k.a << 7, k.b};
    return false;
  }
  // Determine one actual legal red move from the search. No result or
  // state count from the search is used as a proof in the second walk.
  int propose() {
    int h;
    for (h = 0; h < 10; ++h)
      if (s[h] >= 4) {
        EACH(j, g[h]) {
          R x = *this;
          x.play(h, j, 1);
          if (x.redFixed())
            return 10 * h + j;
        }
      }
    int p[10], r[10];
    Key k = pos(p, r);
    auto &ref = adviceT[hashkey(k.a, k.b) >> (64 - width)];
    if ((ref.code >> 7) != k.a || ref.edges != k.b) {
      int n = 0;
      for (int i = 0; i < 10; i++)
        n += pc(g[i]);
      assert(one(n / 4));
    }
    assert((ref.code >> 7) == k.a && ref.edges == k.b);
    int a = ref.code & 127;
    assert(a > 0 && a < 100);
    return 10 * p[a / 10] + p[a % 10];
  }
};
static SlackKey doneR[1u << 24];
static unsigned long long single3, single5, pair3, pair5, intern;
void validate(Board v, int goal) {
  int t = goal / 100, i = goal / 10 % 10, j = goal % 10;
  assert(t == 3 || t == 5);
  for (int x = 0; x < 10; ++x)
    assert((v.s[x] + countBits(v.a[x])) % 2 != 0);
  int d = v.s[i] + v.s[j];
  for (int x = 0; x < 10; ++x)
    v.s[x] += (t == 3 ? 1 : 3);
  if (i == j) {
    ++(t == 3 ? single3 : single5);
    v.s[i] -= (t == 3 ? 4 : 8);
  } else {
    ++(t == 3 ? pair3 : pair5);
    v.s[i] = d - (t == 3 ? 4 : 8);
    if (v.freeMove(i, j)) {
      v.flip(i, j);
      v.s[i] -= 2;
      ++intern;
    }
    for (int k = 0; k < 10; ++k)
      if ((v.a[j] >> k) & 1)
        v.flip(i, k);
    v.forget(j);
  }
  if (solved.size() > 3000000)
    solved.clear();
  assert(v.fixed());
}
void audit(Board v) {
  SlackKey k = v.key(true);
  auto &slot = doneR[SlackHash{}(k) >> (64 - 24)];
  if (slot == k)
    return;
  ++visitedT;
  R h;
  for (int x = 0; x < 10; x++) {
    h.s[x] = v.s[x];
    h.g[x] = v.a[x];
  }
  int m = h.propose(), i = m / 10, j = m % 10;
  assert(i != j);
  v.play(i, j, 1);
  h.play(i, j, 1);
  int goal = -1;
  if (h.redFixed(&goal))
    validate(v, goal);
  else {
    int n = 0;
    for (int x = 0; x < 10; ++x)
      for (int y = x + 1; y < 10; ++y)
        if (v.freeMove(x, y)) {
          Board b = v;
          b.play(x, y, -1);
          ++n;
          audit(b);
        }
    assert(n > 0);
    edgesT += n;
  }
  slot = k;
}
#include <sstream>
const char *path[] = {"34 56 05 06 67 68 69 26 16", "34 56 57 68 69 26 16",
                      "34 56 35 68 06 69 16",       "34 56 35 68 06 69 36",
                      "34 56 35 68 36 69 89 67 06", "34 56 05 06 67 68 69"};
const char *start[] = {"345605066768692616", "34565768692616",
                       "34563568066916",     "34563568066936",
                       "345635683669896706", "34560506676869"};
int main(int argc, char **argv) {
#ifdef FIRST_RED
  // Restrict only the initial proposal in one search. Check its
  // actual value as well, including when a direct target is available.
  assert(argc == 2);
#endif
  if (argc < 2)
    return 2;
  for (int a = 1; a < argc; ++a) {
    R h;
    for (int i = 0; i < 10; i++)
      h.g[i] = i < 3 ? 1016 : 1023 ^ (1u << i);
    int row = string("ABCDEX").find(argv[a][0]);
    assert(row >= 0 && row < 6);
    string s = string(start[row]) + string(argv[a] + 1);
    assert(s.size() <= 80 && s.size() % 4 == 0);
    for (int i = 0; i < s.size(); i += 2) {
      int u = s[i] - '0', v = s[i + 1] - '0';
      assert(0 <= u && u < v && v < 10 && ((h.g[u] >> v) & 1));
      h.play(u, v, i % 4 == 0 ? 1 : -1);
    }
    limit = (42 - s.size() / 2) / 2;
    if (!h.one(limit)) {
      fprintf(stderr, "%s unresolved\n", argv[a]);
      return 1;
    }
    int m = h.propose();
#ifdef FIRST_RED
    assert(10 * min(m / 10, m % 10) + max(m / 10, m % 10) == FIRST_RED);
#endif
    printf("%s red %d%d calls %lu fixed %" PRIu64 " time %.2f\n", argv[a],
           min(m / 10, m % 10), max(m / 10, m % 10), calls, cc, clock() / 1e6);
    fflush(stdout);
    Board v(10);
    v.s[0] = v.s[1] = 2;
    for (int y = 3; y < 10; ++y)
      for (int x = 0; x < y; ++x)
        v.flip(x, y);
    istringstream moves(path[row]);
    string move;
    int sign = 1;
    while (moves >> move) {
      v.play(move[0] - '0', move[1] - '0', sign);
      sign *= -1;
    }
    assert(sign == -1);
    for (int z = 1; argv[a][z]; z += 2) {
      v.play(argv[a][z] - '0', argv[a][z + 1] - '0', sign);
      sign *= -1;
    }
    assert(sign == 1);
    audit(v);
    printf("stops single3 %llu single5 %llu pair3 %llu pair5 %llu intern %llu "
           "slack cache %zu\n",
           single3, single5, pair3, pair5, intern, solved.size());
    printf("%s verified cumulative visits %" PRIu64 " blue %" PRIu64 " time %.2f\n", argv[a],
           visitedT, edgesT, clock() / 1e6);
    fflush(stdout);
  }
}

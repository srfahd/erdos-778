// Branch search and verification for blue, using variable thresholds.
#ifdef BLUE_ADVICE
#include "makeRed.cpp"
#else
#define RED_GENERATOR
#include "makeT.cpp"
#undef RED_GENERATOR
#endif
#define main unused_fixed_reader
#define Key SlackKey
#define Hash SlackHash
#include "replay15.cpp"
#undef main
#undef Key
#undef Hash
#include <sstream>
#ifndef BLUE_ADVICE
unordered_set<Key, Hash> positive;
struct S : T {
  bool narrow() {
    Q strict = *this;
    EACH(i, act)++ strict.D[i];
    if (proof(strict, 0, 0, -1, false, false)) {
      return true;
    }
    int high = -1;
    EACH(i, act) if (slack(i) < 2) {
      if (high >= 0) {
        high = -2;
        break;
      }
      high = i;
    }
    if (high != -2)
      EACH(i, act)
    if ((high == -1 && slack(i) == 2) || int(i) == high)
      EACH(j, act & ~(1u << i))
    if (slack(i) + slack(j) >= 6 + 2 * int(g[i] >> j & 1)) {
      C b = strict.merge(i, j);
      b.D[i] -= 4;
      if (proof(b, i, j, -1, false, false)) {
        return true;
      }
    }
    return goal();
  }
  bool wide() {
    int floor = 3;
    EACH(i, act) floor = min(floor, 3 - slack(i));
    if (floor > -4)
      return false;
    for (int t = 5; t <= 9 && floor <= 1 - t; t += 2) {
      Q rel = *this;
      EACH(i, act) rel.D[i] -= (t - 3) / 2;
      EACH(i, act) if (slack(i) >= t + 2) {
        C single = rel;
        single.D[i] += t;
        if (proof(single, i, i, -1, false, false))
          return true;
        EACH(j, act & ~(1u << i))
        if (slack(i) + slack(j) >= 4 + 2 * t + 2 * int(g[i] >> j & 1)) {
          C pair = rel.merge(i, j);
          pair.D[i] += 2 * t - 6;
          if (proof(pair, i, j, -1, false, false))
            return true;
        }
      }
    }
    return false;
  }
  int choices(Move *list, bool blue) {
    int w[W], n = 0;
    m must = 0;
    EACH(i, act) {
      int d = 3 - slack(i), f = pc(g[i]);
#ifdef FLEX_BLUE
      if (blue && d > 5)
#else
      if (blue && d > 4)
#endif
        must |= 1u << i;
      if (blue)
        w[i] = d < 0    ? 15000 - d * 8000 - f
               : d == 3 ? 14000 - f
               : d == 2 ? 3300 + f
               : d == 0 ? 4400 + f
                        : 1200 + f;
      else
        w[i] = d < 0    ? 10500 - d * 3000 + f
               : d == 3 ? 14000 + f
               : d == 2 ? 8500 + f
               : d == 0 ? 2400 + f
                        : 4000 + f;
    }
    EACH(i, act) EACH(j, g[i] & ((1u << i) - 1)) {
      if (!(must & ~((1u << i) | (1u << j))))
        list[n++] = {w[i] + w[j], int(i), int(j)};
    }
    sort(list, list + n);
    return n;
  }
  bool search(bool quick = false) {
    ++openCalls;
    bool normal = staticCheck();
    if (!normal) {
      if (wide()) {
        positive.insert(position());
        return true;
      }
#ifdef FLEX_BLUE
      // Continue through selected positions with no immediate cap at
      // three. These bounds restrict the search alone.
      int edges = 0, lo = 10, hi = -10;
      EACH(i, act) {
        edges += pc(g[i]);
        lo = min(lo, 3 - slack(i));
        hi = max(hi, 3 - slack(i));
      }
      edges /= 2;
      if (quick || edges < 20 || lo > -3 ||
          (lo > -4 && hi > 3 && edges < 24) || hi > 5)
        return false;
#else
      return false;
#endif
    }
    Key k = position();
    auto &ref = table[hashkey(k.a, k.b) >> (64 - width)];
    int v = ref.get(k.a, k.b);
    if (v != -1)
      return v;
    if (!normal || !narrow()) {
      if (quick)
        return false;
      Move red[45];
      int n = choices(red, false);
      if (!n)
        return false;
      for (int i = 0; i < n; ++i) {
        S h = *this;
        h.move(red[i].i, red[i].j, 0);
        if (h.choose() < 0) {
          ref.set(k.a, k.b, 0);
          return false;
        }
      }
    }
    ref.set(k.a, k.b, 1);
    positive.insert(k);
    return true;
  }
  int choose() {
    Move blue[45];
    int n = choices(blue, true);
    for (int pass = 0; pass < 2; pass++)
      for (int j = 0; j < n; ++j) {
        S y = *this;
        y.move(blue[j].i, blue[j].j, 1);
        if (y.search(!pass))
          return 10 * blue[j].i + blue[j].j;
      }
    return -1;
  }
};
#else
int proposed(Board h) {
  P p;
  p.act = p.mask = 1023;
  for (int x = 0; x < 10; ++x) {
    p.g[x] = h.a[x];
    p.D[x] = (countBits(h.a[x]) + h.s[x] - 3) / 2;
  }
  Key k;
  int order[10];
  p.key2(k.a, k.b, order);
  if (!advice.count(k)) {
    auto v = p.search(1, true);
    if (v.p || !advice.count(k))
      return -1;
  }
  ll code = advice.at(k);
  int i = code / 10 % 10, j = code % 10, back[10];
  code /= 100;
  unsigned labels = 0;
  for (int u = 0; u < 10; ++u) {
    labels |= 1u << (code % 10);
    back[code % 10] = order[u];
    code /= 10;
  }
  assert(labels == 1023 && code == 0);
  return 10 * back[i] + back[j];
}
#endif
long long tested, singles[10], pairsAt[10];
bool stop(Board h) {
  if (solved.size() > 3000000)
    solved.clear();
  for (int t = 1; t <= 9; t += 2) {
    Board base = h;
    for (int i = 0; i < 10; i++)
      base.s[i] = t - h.s[i];
    if (t == 1 && Board(base).fixed()) {
      singles[0]++;
      return true;
    }
    for (int i = 0; i < 10; i++) {
      if (h.s[i] <= -t) {
        Board b = base;
        b.s[i] -= 2 * t;
        if (b.fixed()) {
          singles[t]++;
          return true;
        }
      }
      for (int j = 0; j < i; ++j) {
        int sum = 2 - 2 * t - h.s[i] - h.s[j];
        if (sum < 0)
          continue;
        bool inside = h.freeMove(i, j);
        for (int p = -1; p < (inside ? 10 : 0); p++) {
          Board b = base;
          b.s[i] = sum;
          if (inside) {
            b.flip(i, j);
            b.s[i]--;
            if (p < 0)
              b.s[i]--;
            else {
              if (p == i || p == j || (!b.freeMove(i, p) && !b.freeMove(j, p)))
                continue;
              b.flip(b.freeMove(i, p) ? i : j, p);
              b.s[p]--;
            }
          }
          for (int k = 0; k < 10; k++)
            if ((b.a[j] >> k) & 1)
              b.flip(i, k);
          b.forget(j);
          if (b.fixed()) {
            pairsAt[t]++;
            return true;
          }
        }
      }
    }
  }
  return false;
}
void verifyBlue(Board h) {
  SlackKey key = h.key(true);
  if (done.count(key))
    return;
  if (!stop(h)) {
    int n = 0;
    for (int i = 1; i < 10; i++)
      for (int j = 0; j < i; j++)
        if (h.freeMove(i, j)) {
          ++n;
          ++tested;
          Board b = h;
          b.play(i, j, 1);
#ifdef BLUE_ADVICE
          int mv = proposed(b);
          assert(mv >= 0 && mv / 10 != mv % 10);
          b.play(mv / 10, mv % 10, -1);
          verifyBlue(b);
#else
          S g;
          g.act = g.mask = 1023;
          for (int k = 0; k < 10; ++k) {
            g.g[k] = b.a[k];
            g.D[k] = (countBits(b.a[k]) + b.s[k] - 3) / 2;
          }
          bool ok = false;
          for (int u = 1; u < 10 && !ok; u++)
            for (int v = 0; v < u && !ok; v++)
              if (b.freeMove(u, v)) {
                S z = g;
                z.move(u, v, 1);
                if (positive.count(z.position())) {
                  Board t = b;
                  t.play(u, v, -1);
                  verifyBlue(t);
                  ok = true;
                }
              }
          // Ordering ties may relabel the children of a known state.
          // Ask for fresh advice, still checking the entire subtree.
          if (!ok) {
            int mv = g.choose();
            assert(mv >= 0 && mv / 10 != mv % 10);
            b.play(mv / 10, mv % 10, -1);
            verifyBlue(b);
          }
#endif
        }
    assert(n);
  }
  done.insert(key);
}
int main(int argc, char **argv) {
  assert(argc >= 2);
#ifdef BLUE_ADVICE
  maxCalls = 350;
#else
  maxCalls = 10000;
#endif
  Board h(10);
#if defined(WEDGE10) && defined(DISJOINT10)
#error Choose only one initial game
#elif defined(WEDGE10)
  // Two preplayed red edges 01 and 02.
  h.s[0] = 2;
  h.s[1] = h.s[2] = 1;
  h.flip(1, 2);
#elif defined(DISJOINT10)
  // A mark of two at 0 and red 12.
  h.s[0] = 2;
  h.s[1] = h.s[2] = 1;
  h.flip(0, 1);
  h.flip(0, 2);
#else
  h.s[0] = h.s[1] = 2;
#endif
  for (int i = 3; i < 10; ++i)
    for (int j = 0; j < i; ++j)
      h.flip(i, j);
  // Optionally replace the default Alice-to-move prefix by a quoted
  // sequence of complete rounds in T. The remaining arguments are red edges.
#if defined(WEDGE10) || defined(DISJOINT10)
  string prefix;
#else
  string prefix = "34 56 35 68 36 69 89 67 06 37 16 23";
#endif
  int first = 1;
  if (string(argv[1]) == "--after") {
    assert(argc >= 4);
    prefix = argv[2];
    first = 3;
  }
  istringstream moves(prefix);
  string edge;
  int color = 1;
  while (moves >> edge) {
    assert(edge.size() == 2 && edge[0] != edge[1] &&
           edge.find_first_not_of("0123456789") == string::npos);
    h.play(edge[0] - '0', edge[1] - '0', color);
    color = -color;
  }
  assert(color == 1);
  bool complete = true;
  for (int arg = first; arg < argc; arg++) {
    string red = argv[arg];
#ifndef CHOOSE_REPLY
    assert(red.size() == 2);
#endif
    assert((red.size() == 2 || red.size() == 4) && red[0] != red[1] &&
           red.find_first_not_of("0123456789") == string::npos);
    Board r = h;
    r.play(red[0] - '0', red[1] - '0', 1);
#ifdef BLUE_ADVICE
    assert(red.size() == 2);
    int mv = proposed(r);
#else
    S s;
    s.act = s.mask = 1023;
    for (int k = 0; k < 10; ++k) {
      s.g[k] = r.a[k];
      s.D[k] = (countBits(r.a[k]) + r.s[k] - 3) / 2;
    }
    int mv;
    if (red.size() == 4) {
      // Optionally prescribe the first blue answer along with the red edge.
      int u = red[2] - '0', v = red[3] - '0';
      assert(u != v && r.freeMove(u, v));
      s.move(u, v, 1);
      mv = s.search() ? 10 * u + v : -1;
    } else {
      mv = s.choose();
    }
#endif
#ifdef BLUE_ADVICE
    openCalls = calls;
#endif
    if (mv < 0) {
      complete = false;
      printf("%s unresolved at %llu calls\n", argv[arg], openCalls);
      fflush(stdout);
      continue;
    }
    assert(mv / 10 != mv % 10);
    r.play(mv / 10, mv % 10, -1);
    verifyBlue(r);
#ifdef BLUE_ADVICE
    openCalls = calls;
#endif
    printf("%s blue %d%d verified, cumulative red moves %lld calls %llu\n",
           argv[arg], min(mv / 10, mv % 10), max(mv / 10, mv % 10), tested,
           openCalls);
    printf("cap1 %lld", singles[0]);
    for (int t = 1; t <= 9; t += 2)
      printf(" t%d %lld+%lld", t, singles[t], pairsAt[t]);
    puts("");
    fflush(stdout);
  }
  return complete ? 0 : 1;
}

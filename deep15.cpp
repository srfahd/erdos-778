// The five remaining interruptions. AA and AC use new initial blue moves.
// Search until all free edges have gone, without further removals.
#ifndef AUDIT_BOARD_ONLY
#define main star_cases_main
#include "star_cases.cpp"
#undef main
#endif

struct Deep : Q {
  // Optional rejection screen. Look for an immediate red commitment
  // to a floor of -2 throughout and to a score of four somewhere.
  bool attack() {
    C r = *this;
    EACH(i, act) r.D[i] = pc(g[i]) - D[i] - 3;
    EACH(i, act) if (4 - slack(i) >= 3) {
      EACH(j, g[i]) {
        C x = r;
        x.D[i] += 3;
        x.move(i, j, 1);
        if (x.staticCheck() && x.win())
          return true;
      }
    }
    return false;
  }
  // Opposite extremes have priority over middle scores. In particular
  // Bob often takes an edge from a score of -2 to one of 2 or 3.
  int gen(Move *choices, bool blue) {
    int w[W], total = 0;
    m must = 0;
    EACH(i, act) {
      int v = 4 - slack(i), f = pc(g[i]);
      if (blue && v > 4)
        must |= 1u << i;
      if (blue) {
        if (v >= 5) w[i] = 100000;
        else if (v <= -3) w[i] = 50000 - v * 50 + f;
        else if (v == -2) w[i] = 12000 - f;
        else if (v >= 3) w[i] = 10500 + v * 350 - f;
        else if (v == 2) w[i] = 4000 + f;
        else if (v == -1) w[i] = 2300 + f;
        else if (v == 1) w[i] = 1800 + f;
        else w[i] = 400 + f;
      } else {
        if (v <= -3) w[i] = 50000 - v * 50 + f;
        else if (v <= -2) w[i] = 4800 + f;
        else if (v >= 3) w[i] = 8000 + v * 250 + f;
        else if (v == 2) w[i] = 4600 + f;
        else if (v == -1) w[i] = 2000 + f;
        else if (v == 1) w[i] = 2100 + f;
        else w[i] = 400 + f;
      }
    }
    EACH(i, act) EACH(j, g[i] & ((1u << i) - 1))
      if (!(must & ~((1u << i) | (1u << j))))
        choices[total++] = {w[i] + w[j], int(i), int(j)};
    sort(choices, choices + total);
    return total;
  }
  bool solve(bool quick = false) {
    ++calls;
    ll a, b;
    key2(a, b, 0);
    auto &ref = table[hashkey(a, b) >> (64 - width)];
    int v = ref.get(a, b);
    if (v != -1)
      return v;
    int hi = -100, lo = 100;
    EACH(i, act) {
      int upper = 4 + 2 * D[i];
      hi = max(hi, upper);
      lo = min(lo, upper);
    }
    if (hi + lo <= 0 || goal(4) || goal(2)) {
      ref.set(a, b, 1);
      return true;
    }
    if (quick)
      return false;
    ++nodes;
    if (!staticCheck() || attack()) {
      ref.set(a, b, 0);
      return false;
    }
    Move red[36], blue[36];
    int n = gen(red, false);
    if (!n)
      return false;
    for (int i = 0; i < n; ++i) {
      Deep x = *this;
      x.move(red[i].i, red[i].j, 0);
      int p = x.gen(blue, true);
      bool ok = false;
      for (int step = 0; step < 2 && !ok; ++step)
        for (int j = 0; j < p && !ok; ++j) {
          Deep y = x;
          y.move(blue[j].i, blue[j].j, 1);
          ok = y.solve(step == 0);
        }
      if (!ok) {
        ref.set(a, b, 0);
        return false;
      }
    }
    ref.set(a, b, 1);
    return true;
  }
};

const Case deepCases[] = {{2, "bd", "af", "ce"}, {3, "bd", "bc", "eg"},
                          {2, "bf", "af", "ce"}, {1, "bc", "de", "de"},
                          {2, "bc", "de", "de"}};

// The nine surviving vertices are in alphabetical order.
// In AA and AC the two removed blue neighbors cancel the bonus.
// In AB the mark retains its bonus, giving identical games for k=1,2.
Deep startDeep(Case r) {
  Deep h;
  h.act = h.mask = 511;
  for (int i = 0; i < 9; ++i) {
    h.g[i] = h.act ^ (1u << i);
    h.D[i] = 2;
  }
  h.move(0, 1, 0);
  if (r.red[1] == 'c') {
    ++h.D[0];
    h.move(0, 2, 1);
    h.move(1, 2, 0);
  } else if (r.k == 3) {
    h.move(0, 3, 0);
    h.move(0, 4, 0);
    h.move(0, 2, 1);
    h.move(1, 3, 0);
    h.move(1, 2, 1);
  } else {
    h.move(0, 2, 0);
    h.move(1, r.red[1] == 'd' ? 2 : 3, 0);
    h.move(0, 3, 1);
  }
  return h;
}

#ifndef AUDIT_BOARD_ONLY
int main() {
  for (Case r : deepCases) {
    bool ok = startDeep(r).solve();
    printf("k%d %s %s drop %s %s calls %llu open %llu fixed %llu\n",
           r.k, r.red, r.blue, r.drop, ok ? "YES" : "NO", calls, nodes, cc);
    fflush(stdout);
    if (!ok)
      return 1;
  }
  return 0;
}
#endif

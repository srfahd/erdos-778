// The two marked stars in game T. See twostars.md for the orbit table.
#ifdef NDEBUG
#error Assertions required
#endif
#define main unused_joint_generator
#include "make_joint.cpp"
#undef main
#include <cassert>
#ifdef NDEBUG
#error Assertions required
#endif
constexpr int breadth = 100;
constexpr int threshold = 30000;
static int failureBudget[1u << width];
static int start;
static ll nodes;
struct Stars : Q {
  // Scores are 3 - slack(i). Keep all ten vertices until commitment.
  bool goal() {
    for (int i = 0; i < W; ++i) {
      if (slack(i) < 5)
        continue;
      if (slack(i) >= 6) {
        C u = *this;
        u.D[i] += 3;
        if (u.staticCheck() && u.win())
          return true;
      }
      for (int j = 0; j < W; ++j)
        if (i != j && slack(i) + slack(j) >= 10 + 2 * int(g[i] >> j & 1)) {
          C u = merge(i, j);
          if (u.staticCheck() && u.win())
            return true;
        }
    }
    return false;
  }
  // An optional pruning test. A positive result here only rejects a move.
  bool reject() const {
    C r = *this;
    EACH(i, act) r.D[i] = pc(g[i]) - D[i] - 2;
    EACH(i, act) EACH(j, g[i] & ((1u << i) - 1)) {
      C x = r;
      x.move(i, j, 1);
      if (x.staticCheck() && x.win())
        return true;
    }
    return false;
  }
  // All legal red moves are tested. On a blue turn we only try replies
  // meeting every score above three. This can only lose opportunities.
  int gen(Move *choices, bool blue) {
    int w[W], total = 0;
    m must = 0;
    EACH(i, act) {
      int d = 3 - slack(i), f = pc(g[i]);
      if (blue && d > 3)
        must |= 1u << i;
      if (blue) {
        w[i] = d < 0    ? 15000 - d * 8000 - f
               : d == 3 ? 14000 - f
               : d == 2 ? 3300 + f
               : d == 0 ? 4400 + f
                        : 1200 + f;
      } else {
        w[i] = d < 0    ? 10500 - d * 3000 + f
               : d == 3 ? 14000 + f
               : d == 2 ? 8500 + f
               : d == 0 ? 2400 + f
                        : 4000 + f;
      }
    }
    EACH(i, act) {
      EACH(j, g[i] & ((1u << i) - 1))
      if (!(must & ~((1u << i) | (1u << j))))
        choices[total++] = {w[i] + w[j], int(i), int(j)};
    }
    sort(choices, choices + total);
    return total;
  }
  // Prioritize a commitment now. A skipped reply remains available
  // in the subsequent search.
  bool immediate(Move *blue, int p) {
    m low = 0, vl = 0;
    EACH(i, act) {
      int d = slack(i);
      if (d >= 4)
        low |= 1u << i;
      if (d >= 5)
        vl |= 1u << i;
    }
    if (!low || (!vl && pc(low) == 1))
      return false;
    for (int j = 0; j < p; ++j) {
      m e = (1u << blue[j].i) | (1u << blue[j].j);
      if (!(e & vl) && !((vl & ~e) && (low & e)) && !(pc(vl) >= 2) &&
          pc(e & low) < 2)
        continue;
      Stars y = *this;
      y.move(blue[j].i, blue[j].j, 1);
      if (y.staticCheck() && y.goal())
        return true;
    }
    return false;
  }

  // The key compares the full vector of demands and all 45 free edges.
  void openKey(ll &a, ll &b) {
    int p[10], r[10];
    ll h[10], z[10];
    EACH(i, act) {
      p[i] = i;
      h[i] = 1 + pc(g[i]) * 4099 + (D[i] + 3) * 257 + 13761;
    }
    EACH(i, act) {
      z[i] = h[i] * 177701u;
      EACH(j, g[i]) z[i] += h[j] * h[j];
    }
    sort(p, p + 10,
         [&](int i, int j) { return z[i] < z[j] || (z[i] == z[j] && i < j); });
    a = 1;
    b = 0;
    for (int i = 0; i < 10; ++i) {
      int x = p[i];
      assert(D[x] >= -9 && D[x] <= 3 && st[x] == 0);
      a = (a << 5) | (2 * (D[x] + 9));
      r[x] = i;
    }
    for (int i = 1; i < 10; ++i) {
      m e = 0;
      EACH(j, g[p[i]]) e |= 1u << r[j];
      b = (b << i) | (e & ((1u << i) - 1));
    }
  }
  // The effort limits may reject viable strategies. Acceptance still
  // requires a proven target or one proven reply to every red move.
  bool solve(int depth, ll maxi) {

    ++nodes;
    if (!staticCheck())
      return false;
    m low = 0;
    EACH(i, act) if (slack(i) >= 5) low |= 1u << i;
    ll a, b;
    openKey(a, b);
    unsigned ix = hashkey(a, b) >> (64 - width);
    auto &ref = table[ix];
    int v = ref.get(a, b);
    if (v == 1)
      return true;
    if (v == 0 && failureBudget[ix] >= int(maxi - nodes))
      return false;

    if (low && goal()) {
      ref.set(a, b, 1);
      return true;
    }
    if (nodes >= maxi)
      return false;
    if (depth + start >= 8 && reject()) {
      ref.set(a, b, 0);
      failureBudget[ix] = 2147483647;
      return false;
    }
    Move red[50], blue[50];
    int n = gen(red, false);
    if (!n)
      return false;
    ll root = nodes;
    for (int i = 0; i < n; ++i) {
      Stars x = *this;
      x.move(red[i].i, red[i].j, 0);
      int p = x.gen(blue, true);
      if (x.immediate(blue, p)) {
        continue;
      }
      bool ok = false;
      ll lim = 0;
      for (int step = 0; step < 2 && !ok && nodes < maxi; ++step) {
        if (!step && maxi - nodes < threshold)
          continue;
        lim = step ? maxi - nodes : max<ll>(1, (maxi - nodes) / breadth);
        for (int j = 0; j < p && !ok && nodes < maxi; ++j) {
          Stars y = x;
          y.move(blue[j].i, blue[j].j, 1);
          ok = y.solve(depth + 1, min(maxi, nodes + lim));
        }
      }
      if (!ok) {
        ref.set(a, b, 0);
        failureBudget[ix] = maxi - root;
        return false;
      }
    }
    ref.set(a, b, 1);
    return true;
  }
};

static void check(const char *s) {
  Stars h;
  h.act = 1023;
  for (int i = 0; i < 10; i++) {
    h.g[i] = i < 3 ? 1016 : 1023 ^ (1u << i);
    h.D[i] = i == 2 ? 2 : 3;
  }
  // The ten starting demands are (f_i+d_i-3)/2. They are three
  // except at vertex 2, which starts with seven free edges and score zero.
  int n = 0;
  for (const char *e = s; *e;) {
    if (*e == ' ') {
      ++e;
      continue;
    }
    int i = e[0] - '0', j = e[1] - '0';
    assert(i >= 0 && i < 10 && j >= 0 && j < 10 && (h.g[i] >> j & 1));
    h.move(i, j, n % 2);
    ++n;
    e += 2;
  }
  assert(n % 2 == 0);
  start = n / 2;
  bool won = h.solve(0, nodes + 20000000);
  printf("%s %d nodes %llu fixed %llu time %.2f\n", s, won, nodes, cc,
         clock() / 1e6);
  fflush(stdout);
  assert(won);
}
int main(int argc, char **argv) {
  if (argc == 2 && string(argv[1]) == "shift") {
    // Separate run so cache entries from the other strategy have no effect.
    check("03 04 05 46 06 07");
    return 0;
  }
  if (argc != 1)
    return 2;
  for (auto s : {"03 04 05 06 07 08", "03 04 05 06 14 16", "03 04 05 06 13 16",
                 "03 04 05 06 17 14", "03 04 13 14 05 46", "03 04 15 14 05 46",
                 "03 04 15 14 06 47", "03 04 14 13 05 06 16 15",
                 "03 04 14 13 05 06 15 16", "03 04 14 13 05 06 17 18",
                 "03 04 14 13 05 06 07 08", "03 04 14 13 05 06 25 16",
                 "03 04 14 13 05 06 57 16", "03 04 14 13 05 06 78 16",
                 "03 04 14 13 05 06 27 16", "03 04 14 13 05 06 23 16",
                 "03 04 14 13 05 06 56 23", "03 04 14 13 05 06 26 37",
                 "03 04 14 13 05 06 67 23"})
    check(s);
}

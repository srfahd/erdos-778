// Alice tries to win against the specified star strategy.
// In C::move the credited color is now red. Current score = slack - 2.
#define main star_cases_main
#include "star_cases.cpp"
#undef main
ll cw = 0;
struct Attack : C {
  // Raise a lower score bound from -2 to +4.
  bool ready() {
    EACH(i, act) if (slack(i) >= 6) {
      C h = *this;
      h.D[i] += 3;
      if (h.win())
        return true;
    }
    return false;
  }
  // Every blue reply is generated. Red choices may be restricted.
  int gen(Move *choices, bool red) {
    int w[W], total = 0;
    m must = 0;
    EACH(i, act) {
      int d = slack(i) - 2;
      if (red && d < -2)
        must |= 1u << i;
      w[i] = d * 100 + pc(g[i]);
      if (d <= -1)
        w[i] = 550 - 200 * d + pc(g[i]);
    }
    EACH(i, act)
    EACH(j, g[i] & ((1u << i) - 1)) if (!(must & ~((1u << i) | (1u << j))))
        choices[total++] = {w[i] + w[j], int(i), int(j)};
    EACH(i, act) if (st[i]) abort();
    sort(choices, choices + total);
    return total;
  }
  void key2(ll &a, ll &b) {
    int p[W], r[W], k = 0;
    ll h[W], z[W];
    EACH(i, act) {
      p[k++] = i;
      h[i] = 1 + pc(g[i]) * 4099 + (D[i] + 9) * 257;
    }
    EACH(i, act) {
      z[i] = h[i] * 177701u;
      EACH(j, g[i]) z[i] += h[j] * h[j];
    }
    sort(p, p + k, [&](int i, int j) { return z[i] < z[j]; });
    a = 1;
    b = 0;
    for (int i = 0; i < k; ++i) {
      int x = p[i];
      r[x] = i;
      if (D[x] < -9 || D[x] > 6)
        abort();
      a = (a << 5) | (2 * (D[x] + 9) + st[x]);
    }
    for (int i = 1; i < k; ++i) {
      int t = 0;
      EACH(j, g[p[i]]) t |= 1 << r[j];
      b = (b << i) | (t & ((1u << i) - 1));
    }
  }
  // The remaining depth is determined by the number of free graph edges.
  bool search(int left) {
    if (++calls % 50000000 == 0)
      fprintf(stderr, "open %llu fixed %llu nodes %llu stops %llu\n",
              calls, cc, nodes, cw);
    ll a, b;
    key2(a, b);
    auto &ref = table[hashkey(a, b) >> (64 - width)];
    int v = ref.get(a, b);
    if (v != -1)
      return v;
    ++nodes;
    // Reject if Bob already has a strategy capping the nine at two.
    C z = *this;
    EACH(i, act) z.D[i] = pc(g[i]) - D[i] - 2;
    if (z.staticCheck() && z.win()) {
      ref.set(a, b, 0);
      return false;
    }
    Move rs[60];
    int q = gen(rs, true);
    for (int i = 0; i < q; ++i) {
      Attack h = *this;
      h.move(rs[i].i, rs[i].j, 1);
      if (!h.staticCheck())
        continue;
      if (h.ready()) {
        ref.set(a, b, 1);
        ++cw;
        return true;
      }
      if (left <= 1)
        continue;
      int t = 0;
      EACH(k, act) if (h.slack(k) >= 7 - left) t++;
      if (!t)
        continue;
      Move bs[60];
      int p = h.gen(bs, false);
      bool ok = p > 0;
      for (int j = 0; j < p && ok; ++j) {
        Attack u = h;
        u.move(bs[j].i, bs[j].j, 0);
        ok = u.search(left - 1);
      }
      if (ok) {
        ref.set(a, b, 1);
        return true;
      }
    }
    ref.set(a, b, 0);
    return false;
  }
};

// Alice opens all common pairs and leaves the nine with no singles.
int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  int type = atoi(argv[1]);
  Attack h;
  h.act = 511;
  for (int i = 0; i < 9; ++i) {
    h.g[i] = h.act ^ (1u << i);
    h.D[i] = 3;
  }
  if (type == 2 || type == 3) {
    // AA. The removed blue neighbors cancel the bonus.
    h.move(0, 1, 1);
    h.move(0, 2, 1);
    h.move(1, 2, 1);
    if (type == 3) {
      h.move(0, 3, 1);
      h.move(0, 4, 0);
    }
  } else if (type == 1 || type == 4) {
    // AB at k=1,2 or AC at k=2. The mark keeps its bonus.
    --h.D[0];
    h.move(0, 1, 1);
    h.move(0, 2, 0);
    h.move(1, type == 1 ? 2 : 3, 1);
  } else
    return 2;
  bool ok = h.search(17);
  printf("type %d result %d open %llu fixed %llu\n", type, int(ok), calls, cc);
  return !ok;
}

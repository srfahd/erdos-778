// A single red strategy for each board, even if the blue commitment
// (a or b for AB, a for AC) is not announced to the other player.
// In fact the exception need only be feasible at each red turn. It can
// change between turns. Use separate runs for 1 = AB and 4 = AC.
#define main star_cases_main
#include "star_cases.cpp"
#undef main
ll rejects = 0, stops_red = 0;
struct Conditional : C {
  // D denotes the remaining red demand for a lower bound of -2.
  m possible = 0;
  // Convert the red floor into the blue cap of two before relaxation.
  C cap_board() {
    C h = *this;
    EACH(i, act) h.D[i] = pc(g[i]) - D[i] - 2;
    return h;
  }
  // With Blue about to move, try to secure the red objectives directly.
  bool ready() {
    EACH(i, possible) if (slack(i) >= 6) {
      C h = *this;
      h.D[i] += 3;
      if (h.win())
        return true;
    }
    return false;
  }
  int gen(Move *choices, bool red) {
    int w[W], total = 0;
    m must = 0;
    EACH(i, act) {
      int d = slack(i) - 2;
      if (red && d < -2)
        must |= 1u << i;
      w[i] = d * 100 + pc(g[i]) + ((possible >> i & 1) ? 80 : 0);
      if (d <= -1)
        w[i] = 550 - 200 * d + pc(g[i]);
      if (st[i])
        abort();
    }
    EACH(i, act)
    EACH(j, g[i] & ((1u << i) - 1)) if (!(must & ~((1u << i) | (1u << j))))
      choices[total++] = {w[i] + w[j], int(i), int(j)};
    sort(choices, choices + total);
    return total;
  }
  // Store every red demand, the entire graph and the eligible set.
  void index(ll &a, ll &b) {
    int p[W], r[W];
    ll h[W], z[W];
    EACH(i, act) {
      p[i] = i;
      h[i] = 1 + pc(g[i]) * 4099 + (D[i] + 9) * 257 + ((possible >> i & 1) ? 41 : 0);
    }
    EACH(i, act) {
      z[i] = h[i] * 177701u;
      EACH(j, g[i]) z[i] += h[j] * h[j];
    }
    sort(p, p + W, [&](int i, int j) { return z[i] < z[j]; });
    a = 1;
    b = 0;
    for (int i = 0; i < W; ++i) {
      int x = p[i];
      r[x] = i;
      if (D[x] < -9 || D[x] > 6)
        abort();
      a = (a << 5) | (2 * (D[x] + 9) + (possible >> x & 1));
    }
    for (int i = 1; i < W; ++i) {
      int t = 0;
      EACH(j, g[p[i]]) t |= 1 << r[j];
      b = (b << i) | (t & ((1u << i) - 1));
    }
  }
  bool search(int left) {
    if (++calls % 50000000 == 0)
      fprintf(stderr, "open %llu fixed %llu new %llu excluded %llu red %llu t %.2lf\n",
              calls, cc, nodes, rejects, stops_red, double(clock()) / CLOCKS_PER_SEC);
    ll a, b;
    index(a, b);
    auto &ref = table[hashkey(a, b) >> (64 - width)];
    int v = ref.get(a, b);
    if (v != -1)
      return v;
    ++nodes;
    // Bob must still have at least one feasible exceptional vertex.
    C z = cap_board();
    bool feasible = false;
    EACH(i, possible) {
      C h = z;
      --h.D[i];
      if (h.win()) {
        feasible = true;
        break;
      }
    }
    if (!feasible) {
      ++rejects;
      ref.set(a, b, 1);
      return true;
    }
    // Reject if Bob can cap every vertex at two.
    if (z.staticCheck() && z.win()) {
      ref.set(a, b, 0);
      return false;
    }
    Move rs[36];
    int q = gen(rs, true);
    for (int i = 0; i < q; ++i) {
      Conditional h = *this;
      h.move(rs[i].i, rs[i].j, 1);
      if (!h.staticCheck())
        continue;
      if (h.ready()) {
        ref.set(a, b, 1);
        ++stops_red;
        return true;
      }
      bool reachable = false;
      EACH(k, possible) if (h.slack(k) >= 7 - left) reachable = true;
      if (left <= 1 || !reachable)
        continue;
      Move bs[36];
      int p = h.gen(bs, false);
      bool ok = p > 0;
      for (int j = 0; j < p && ok; ++j) {
        Conditional u = h;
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

int main(int argc, char **argv) {
  if (argc != 2 || !argv[1][0] || argv[1][1] ||
      (argv[1][0] != '1' && argv[1][0] != '4'))
    return 2;
  int type = argv[1][0] - '0';
  Conditional h;
  h.act = 511;
  for (int i = 0; i < 9; ++i) {
    h.g[i] = h.act ^ (1u << i);
    h.D[i] = 3;
  }
  --h.D[0];
  h.move(0, 1, 1);
  h.move(0, 2, 0);
  h.move(1, type == 1 ? 2 : 3, 1);
  h.possible = type == 1 ? 3 : 1;
  EACH(i, h.possible) {
    C z = h.cap_board();
    --z.D[i];
    if (!z.win())
      return 2;
  }
  bool ok = h.search(17);
  printf("type %d result %d open %llu fixed %llu new %llu excluded %llu red %llu\n",
         type, int(ok), calls, cc, nodes, rejects, stops_red);
  return !ok;
}

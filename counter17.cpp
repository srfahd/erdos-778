// Alice tries to win against the specified star strategy.
// In C::move the credited color is now red. Current score = slack - 2.
#define AUDIT_BOARD_ONLY
#include "audit_cases.cpp"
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
      if (red) {
        if (d <= -3)
          w[i] = 99999;
        else if (d <= -2)
          w[i] = 3050 + pc(g[i]);
        else if (d >= 3)
          w[i] = 4500;
        else if (d == 2)
          w[i] = 2200 + pc(g[i]);
        else if (d == 1)
          w[i] = 1500 + pc(g[i]);
      }
    }
    EACH(i, act)
    EACH(j, g[i] & ((1u << i) - 1))
    if (!(must & ~((1u << i) | (1u << j))))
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
  bool search(int left, Move *choice = nullptr) {
    ++calls;
    ll a, b;
    key2(a, b);
    auto &ref = table[hashkey(a, b) >> (64 - width)];
    int v = ref.get(a, b);
    if (!choice && v != -1)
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
    // In the k=2 opening first hit the center with the fresh spoke 05.
    // Its identifiers are 17 remaining rounds and 31 free moves.
    if (left == 17) {
      int f = 0;
      EACH(i, act) f += pc(g[i]);
      if (f == 62) {
        int j = 0;
        while (j < q && (rs[j].i != 5 || rs[j].j != 0))
          ++j;
        assert(j < q);
        swap(rs[j], rs[0]);
        q = 1;
      }
    }
    for (int pass = 0; pass < 2; ++pass)
      for (int i = 0; i < q; ++i) {
        Attack h = *this;
        h.move(rs[i].i, rs[i].j, 1);
        if (!h.staticCheck())
          continue;
        if (pass == 0 && h.ready()) {
          if (choice)
            *choice = rs[i];
          ref.set(a, b, 1);
          ++cw;
          return true;
        }
        if (!pass || left <= 1 || !C(h).win())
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
          if (choice)
            *choice = rs[i];
          ref.set(a, b, 1);
          return true;
        }
      }
    ref.set(a, b, 0);
    return false;
  }
};

ll pReplies = 0, pTargets = 0;
void verify(const Board &b, int left) {
  Code key = b.key();
  if (checked.count(key))
    return;
  Attack p;
  p.act = 511;
  for (int i = 0; i < 9; i++) {
    assert(!b.single(i));
    p.g[i] = b.g[i];
    p.D[i] = (pc(p.g[i]) - b.s[i] - 2) / 2;
  }
  Move red;
  assert(p.search(left, &red));
  assert(0 <= red.i && red.i < 9 && 0 <= red.j && red.j < red.i);
  Board r = b;
  r.take(red.i, red.j, 1);
  for (int i = 0; i < 9; i++) {
    if (r.s[i] < 4)
      continue;
    Board f = r;
    // Use fixed slack for Alice, with Bob now moving first.
    for (int j = 0; j < 9; j++)
      f.s[j] -= i == j ? 4 : -2;
    if (f.win()) {
      ++pTargets;
      checked.insert(key);
      return;
    }
  }
  int n = 0;
  for (int i = 1; i < 9; i++)
    for (int j = 0; j < i; j++)
      if ((r.g[i] >> j) & 1) {
        ++n;
        ++pReplies;
        Board u = r;
        u.take(i, j, -1);
        verify(u, left - 1);
      }
  assert(n && left > 1);
  checked.insert(key);
}

Board position(int plus, int minus, int center) {
  Board b;
  b.s[0] = center - plus + minus;
  for (int i = 0; i < 9; i++)
    b.g[i] = 511u ^ (1u << i);
  for (int i = 1; i <= plus + minus; i++)
    b.take(0, i, i <= plus ? 1 : -1);
  b.take(1, 2, 1);
  assert(b.s[0] == center);
  return b;
}
bool at_center(Board b, int t = 4) {
  for (int i = 0; i < 9; i++)
    b.s[i] -= i ? 2 - t : t;
  return b.win();
}

// Both pair members have negative spokes. Verify every first blue
// choice on the nine, plus the alternative blue internal move.
void negative(int k) {
  Board b = position(k, k - 1, 3);
  // A blue spoke. Use leaf 2k. All fresh leaves are equivalent.
  Board base = b;
  base.take(0, 2 * k, -1);
  verify(base, 17);
  printf("k%d blue spoke states %zu replies %llu targets %llu\n", k,
         checked.size(), pReplies, pTargets);
  fflush(stdout);
  // Every legal first move between leaves, with all labels kept.
  int count = 0;
  for (int i = 1; i < 9; i++)
    for (int j = i + 1; j < 9; j++)
      if (b.g[i] >> j & 1) {
        Board u = b;
        u.take(i, j, -1);
        verify(u, 18);
        ++count;
      }
  assert(count == 27);
  // Bob takes the pair's internal edge first.
  verify(b, 18);
  printf(
      "k%d BB leaf moves %d cumulative states %zu replies %llu targets %llu\n",
      k, count, checked.size(), pReplies, pTargets);
  fflush(stdout);
}
// With k positive and k+1 negative residual spokes, force a
// center of four by opening the first fresh spoke.
void mixed(int k) {
  Board b = position(k, k + 1, 3);
  b.take(0, 2 * k + 2, 1);
  assert(at_center(b));
}
// An untouched positive and a fresh leaf at stage three. If Bob plays
// on two negatives, Alice's next threshold depends on his next move.
void positive_fresh() {
  Board b = position(2, 4, 4);
  int total = 0, six = 0;
  for (int i = 0; i < 9; i++)
    for (int j = i + 1; j < 9; j++)
      if (b.g[i] >> j & 1) {
        Board u = b;
        u.take(i, j, -1);
        ++total;
        if (3 <= i && j <= 6) {
          u.take(0, 7, 1);
          for (int p = 0; p < 9; p++)
            for (int q = p + 1; q < 9; q++)
              if (u.g[p] >> q & 1) {
                Board v = u;
                v.take(p, q, -1);
                if (!p) {
                  assert(q == 8);
                  v.take(i, 8, 1);
                  assert(at_center(v));
                } else {
                  v.take(0, 8, 1);
                  assert(at_center(v, 6));
                  ++six;
                }
              }
        } else {
          bool ok = false;
          for (int p = 0; p < 9 && !ok; p++)
            for (int q = p + 1; q < 9 && !ok; q++)
              if (u.g[p] >> q & 1) {
                Board v = u;
                v.take(p, q, 1);
                ok = at_center(v);
              }
          assert(ok);
        }
      }
  assert(total == 29 && six == 156);
  printf("AF stage three, first moves %d threshold six %d\n", total, six);
}

int main(int argc, char **argv) {
  assert(argc == 2);
  int k = atoi(argv[1]);
  assert(k >= 2 && k <= 4);
  negative(k);
  assert(at_center(position(k, k, 4)));
  if (k < 4)
    mixed(k);
  if (k > 2)
    mixed(k - 1);
  if (k == 3)
    positive_fresh();
  if (k == 4)
    assert(at_center(position(3, 5, 4)));
  printf("k%d fixed positions %zu replies %llu\n", k, memo.size(),
         fixedReplies);
}

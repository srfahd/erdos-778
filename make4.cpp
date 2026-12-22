// Optional discovery search for the fourth-round reply tree.
// Build with -O3 -std=c++17. Concatenate the outputs of the groups
// a, b and c in that order. Strategies may differ across compilers.
#define main star_cases_main
#include "star_cases.cpp"
#undef main
#include <array>
#include <unordered_map>
#include <unordered_set>

using Key = __uint128_t;
struct HashKey {
  size_t operator()(Key v) const { return hashkey(v >> 64, ll(v)); }
};

// A row records the blue edge answering each possible red edge,
// followed by the order of the vertices when the strategy was found.
using Row = std::array<unsigned char, 45>;
std::unordered_map<Key, Row, HashKey> proven;
std::unordered_set<Key, HashKey> emitted;

int indexOf(int i, int j) {
  if (i < j)
    swap(i, j);
  return i * (i - 1) / 2 + j;
}

struct Search : Q {
  // The ordering used in Q::key2, specialized to nine vertices, no singles.
  void label(int *rank) const {
    int p[9];
    ll h[9], z[9];
    for (int i = 0; i < 9; ++i) {
      p[i] = i;
      h[i] = 1 + pc(g[i]) * 4099 + (D[i] + 3) * 257 + 13761;
    }
    for (int i = 0; i < 9; ++i) {
      z[i] = h[i] * 177701u;
      EACH(j, g[i]) z[i] += h[j] * h[j];
    }
    sort(p, p + 9, [&](int i, int j) {
      return z[i] < z[j] || (z[i] == z[j] && i < j);
    });
    for (int i = 0; i < 9; ++i)
      rank[p[i]] = i;
  }

  // Optional rejection filter. Test if Alice can commit to +4 and -2.
  bool redAttack() {
    C c = *this;
    m risk = 0;
    EACH(i, act) {
      int d = 4 - slack(i);
      if (d < -3)
        return false;
      c.D[i] = pc(g[i]) - D[i] - 3;
      if (d >= 3)
        risk |= 1u << i;
    }
    EACH(i, risk)
    EACH(j, g[i]) {
      C h = c;
      h.D[i] += 3;
      h.move(i, j, 1);
      if (h.staticCheck() && h.win())
        return true;
    }
    return false;
  }

  bool find(int depth, bool fast = false) {
    ll a, b;
    key2(a, b, depth);
    auto &ref = table[hashkey(a, b) >> (64 - width)];
    int v = ref.get(a, b);
    if (v != -1)
      return v;
    int high = -100, low = 100;
    bool danger = false;
    EACH(i, act) {
      int upper = 4 + 2 * D[i];
      high = max(high, upper);
      low = min(low, upper);
      if (slack(i) < 0)
        danger = true;
    }
    if (high + low <= 0 || (!danger && (goal(4) || goal(2)))) {
      ref.set(a, b, 1);
      return true;
    }
    if (danger || fast || depth >= 15)
      return false;
    if (!staticCheck() || redAttack()) {
      ref.set(a, b, 0);
      return false;
    }
    Move red[36];
    int q = qmoves(red, false);
    if (!q)
      return false;
    int rank[9];
    label(rank);
    Row row = {};
    for (int l = 0; l < q; ++l) {
      Search u = *this;
      u.move(red[l].i, red[l].j, 0);
      Move blue[36];
      int p = u.qmoves(blue, true);
      bool yes = false;
      for (int step = 0; step < 2 && !yes; ++step) {
        if (step && depth + 1 >= 15)
          break;
        for (int k = 0; k < p; ++k) {
          Search h = u;
          h.move(blue[k].i, blue[k].j, 1);
          if (h.find(depth + 1, step == 0)) {
            row[indexOf(rank[red[l].i], rank[red[l].j])] =
                9 * rank[blue[k].i] + rank[blue[k].j];
            yes = true;
            break;
          }
        }
      }
      if (!yes) {
        ref.set(a, b, 0);
        return false;
      }
    }
    for (int i = 0; i < 9; ++i)
      row[36 + i] = rank[i];
    proven[(Key(a) << 64) | b] = row;
    ref.set(a, b, 1);
    return true;
  }

  void output(int depth) {
    ll a, b;
    key2(a, b, depth);
    Key k = (Key(a) << 64) | b;
    if (!emitted.insert(k).second)
      return;
    auto it = proven.find(k);
    if (it == proven.end()) {
      putchar(0);
      return;
    }
    int rank[9], rev[9], order[9];
    label(rank);
    for (int i = 0; i < 9; ++i)
      rev[rank[i]] = i;
    bool same = true;
    for (int i = 0; i < 9; ++i) {
      order[i] = rev[it->second[36 + i]];
      same &= order[i] == i;
    }
    putchar(same ? 1 : 2);
    if (!same) {
      Search old = *this;
      for (int i = 0; i < 9; ++i) {
        putchar(order[i]);
        D[i] = old.D[order[i]];
        g[i] = 0;
        for (int j = 0; j < 9; ++j)
          if (old.g[order[i]] >> order[j] & 1)
            g[i] |= 1u << j;
      }
      label(rank);
      for (int i = 0; i < 9; ++i)
        rev[rank[i]] = i;
    }
    for (int i = 1; i < 9; ++i)
      for (int j = 0; j < i; ++j)
        if (g[i] >> j & 1) {
          Search y = *this;
          y.move(i, j, 0);
          int c = it->second[indexOf(rank[i], rank[j])];
          int u = rev[c / 9], v = rev[c % 9];
          if (!(y.g[u] >> v & 1))
            abort();
          putchar(u * 9 + v);
          y.move(u, v, 1);
          y.output(depth + 1);
        }
  }
};

int main(int argc, char **argv) {
  if (argc != 2 || !argv[1][0] || argv[1][1] ||
      argv[1][0] < 'a' || argv[1][0] > 'c')
    return 2;
  Search h;
  h.act = h.mask = 511;
  int d[] = {2, 1, 1, 1, 1, -1, -1, 0, 0};
  for (int i = 0; i < 9; ++i) {
    h.g[i] = i == 0 ? 384u : (i <= 6 ? 510u : 511u) ^ (1u << i);
    h.D[i] = (pc(h.g[i]) + d[i] - 4) / 2;
  }
  int branch = 0;
  for (auto line : {"2151", "6285", "8070", "8765", "7165", "7586", "6587"}) {
    char group = branch == 0 ? 'a' : branch < 3 ? 'b' : 'c';
    ++branch;
    if (argv[1][0] != group)
      continue;
    Search p = h;
    for (int k = 0; k < 2; ++k) {
      int i = line[2 * k] - '0', j = line[2 * k + 1] - '0';
      if (!(p.g[i] >> j & 1))
        abort();
      p.move(i, j, k);
    }
    if (!p.find(1))
      return 1;
    p.output(1);
    fprintf(stderr, "%s emitted %zu\n", line, emitted.size());
  }
  return fflush(stdout) == 0 ? 0 : 1;
}

// Search a continuation of T after a prescribed even sequence of edges.
// Usage: makeT certificate additional-rounds fixed-call-budget 23 45 ...
#define main unused_joint_main
#include "make_joint.cpp"
#undef main
// An optional last argument, except=..., lists only first red moves
// after the prescribed prefix. No exception applies on a later turn.
static bool excepted[10][10];
#include <cassert>
#include <unordered_map>

ll attempts, remaining, openCalls, expanded;
int rounds;
ll maxCalls;

// Same positive rules as C::win(). Do not cache failures on timeout.
bool limited(C h) {
  ++attempts;
  if (!remaining)
    return false;
  --remaining;
  int result = h.simplify();
  if (result)
    return result > 0;
  ll a, b;
  h.key(a, b);
  auto &ref = cap[hashkey(a, b) >> (64 - 26)];
  int v = ref.get(a, b);
  if (v >= 0)
    return v;
  ++cn;
  int stop = h.hall();
  if (stop) {
    ref.set(a, b, stop > 0);
    return stop > 0;
  }
  Move reds[60], blues[60];
  int n = h.moves(reds, false);
  for (int l = 0; l < n; ++l) {
    C x = h;
    x.move(reds[l].i, reds[l].j, 0);
    int m = x.moves(blues, true);
    bool ok = false;
    for (int k = 0; k < m && !ok; ++k) {
      C y = x;
      y.move(blues[k].i, blues[k].j, 1);
      ok = limited(y);
    }
    if (!ok) {
      if (remaining)
        ref.set(a, b, 0);
      return false;
    }
  }
  ref.set(a, b, 1);
  return true;
}

// The generator records the successful open states, with a separate
// indication for those reached by a successful fixed test.
struct Witness {
  bool terminal;
  Q board;
};
unordered_map<Key, Witness, Hash> successes;
struct T : Q {
  // No vertex is dropped before commitment. A demand may fall below -2.
  void key2(ll &a, ll &b, int *order = nullptr) {
    int p[W], r[W], k = 0;
    ll h[W], z[W];
    EACH(i, act) {
      p[k++] = i;
      h[i] = 1 + pc(g[i]) * 4099 + (D[i] + 2) * 257 + st[i] * 17 +
             (mask >> i & 1) * 13761;
    }
    EACH(i, act) {
      z[i] = h[i] * 177701u;
      EACH(j, g[i]) z[i] += h[j] * h[j];
    }
    sort(p, p + k,
         [&](int i, int j) { return z[i] < z[j] || (z[i] == z[j] && i < j); });
    a = 1;
    b = 0;
    for (int i = 0; i < k; ++i) {
      int x = p[i];
      r[x] = i;
      if (order)
        order[i] = x;
      if (D[x] < -9 || D[x] > 4 || st[x])
        abort();
      a = (a << 4) | (D[x] + 9);
    }
    for (int i = 1; i < k; ++i) {
      int t = 0;
      EACH(j, g[p[i]]) t |= 1 << r[j];
      b = (b << i) | (t & ((1u << i) - 1));
    }
  }
  Key position() {
    Key k;
    key2(k.a, k.b);
    return k;
  }

  bool proof(C h, int i, int j, int k, bool write, bool exact) {
    if (!h.staticCheck())
      return false;
    remaining = maxCalls;
    if (exact ? !C(h).win() : !limited(h))
      return false;
    if (write) {
      emit((k >= 0 ? 100 : 0) + 10 * i + j);
      if (k >= 0)
        emit(k);
      emitc(h);
    }
    return true;
  }
  bool goal(bool write = false, bool exact = false) {
    EACH(i, act) if (slack(i) >= 5) {
      if (slack(i) >= 6) {
        C h = *this;
        h.D[i] += 3;
        if (proof(h, i, i, -1, write, exact))
          return true;
      }
      EACH(j, act & ~(1u << i)) {
        int spare = slack(i) + slack(j) - 10;
        bool internal = g[i] >> j & 1;
        if (spare < internal)
          continue;
        C h = merge(i, j);
        if (spare >= 2 * internal && proof(h, i, j, -1, write, exact))
          return true;
        if (!internal)
          continue;
        // Reserve ij with a crossing edge at k. When both crossings
        // were present this replaces their original split reservation.
        m unique = (g[i] ^ g[j]) & ~((1u << i) | (1u << j));
        m both = g[i] & g[j];
        EACH(k, unique | both) {
          C x = h;
          x.g[i] ^= 1u << k;
          x.g[k] ^= 1u << i;
          if (both >> k & 1)
            ++x.D[k];
          else
            --x.D[i];
          if (proof(x, i, j, k, write, exact))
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
      if (blue && d > 3)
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
  bool solve(int depth = 0, bool quick = false) {
    if (++openCalls % 20000000 == 0)
      fprintf(stderr,
              "%.2lf calls %llu expanded %llu successes %zu fixed calls %llu "
              "fixed states %llu\n",
              clock() / 1e6, openCalls, expanded, successes.size(), attempts,
              cn);
    m low = 0;
    EACH(i, act) if (slack(i) >= 5) low |= 1u << i;
    if ((quick && !low) || !staticCheck())
      return false;
    Key k = position();
    auto &ref = table[hashkey(k.a, k.b) >> (64 - width)];
    int v = ref.get(k.a, k.b);
    if (v != -1)
      return v;
    if (low && goal()) {
      ref.set(k.a, k.b, 1);
      successes[k] = {true, *this};
      return true;
    }
    if (quick)
      return false;
    ++expanded;
    if (depth == rounds) {
      ref.set(k.a, k.b, 0);
      return false;
    }
    Move red[50], blue[50];
    int n = choices(red, false);
    if (!n)
      return false;
    for (int i = 0; i < n; ++i) {
      if (!depth && excepted[red[i].i][red[i].j])
        continue;
      T x = *this;
      x.move(red[i].i, red[i].j, 0);
      int p = x.choices(blue, true);
      bool ok = false;
      for (int step = 0; step < 1 + (depth + 1 < rounds) && !ok; ++step)
        for (int j = 0; j < p && !ok; ++j) {
          T y = x;
          y.move(blue[j].i, blue[j].j, 1);
          ok = y.solve(depth + 1, !step);
        }
      if (!ok) {
        ref.set(k.a, k.b, 0);
        return false;
      }
    }
    ref.set(k.a, k.b, 1);
    successes.emplace(k, Witness{false, *this});
    return true;
  }
  // Canonical tie breaking is label dependent. Use the representative
  // from the successful search and transport each reply back to the
  // labels of this certificate, even after a tie changes in a child.
  void writeTree(T source, const int *oldMap, int depth = 0) {
    if (!qproved.insert(position()).second)
      return;
    int before[W], after[W], renamed[W], back[W];
    Key k;
    source.key2(k.a, k.b, before);
    auto it = successes.find(k);
    if (it == successes.end())
      abort();
    if (it->second.terminal) {
      if (!goal(true) && !goal(true, true))
        abort();
      return;
    }
    if (depth >= rounds)
      abort();
    T rep;
    static_cast<Q &>(rep) = it->second.board;
    rep.key2(k.a, k.b, after);
    int change[W];
    for (int i = 0; i < W; ++i)
      change[before[i]] = after[i];
    for (int i = 0; i < W; ++i) {
      renamed[i] = change[oldMap ? oldMap[i] : i];
      back[renamed[i]] = i;
    }
    emit(255);
    EACH(i, act) EACH(j, g[i] & ((1u << i) - 1)) {
      if (!depth && excepted[i][j])
        continue;
      T x = rep;
      x.move(renamed[i], renamed[j], 0);
      Move blue[50];
      int p = x.choices(blue, true);
      bool ok = false;
      for (int step = 0; step < 2 && !ok; ++step)
        for (int l = 0; l < p && !ok; ++l) {
          T y = x;
          y.move(blue[l].i, blue[l].j, 1);
          auto u = successes.find(y.position());
          if (u == successes.end() || (!step && !u->second.terminal))
            continue;
          int a = back[blue[l].i], b = back[blue[l].j];
          emit(10 * max(a, b) + min(a, b));
          T next = *this;
          next.move(i, j, 0);
          next.move(a, b, 1);
          next.writeTree(y, renamed, depth + 1);
          ok = true;
        }
      if (!ok)
        abort();
    }
  }
};

#ifndef RED_GENERATOR
int main(int argc, char **argv) {
  if (argc > 1 && string(argv[argc - 1]).find("except=") == 0) {
    string edges = string(argv[--argc]).substr(7);
    if (edges.empty() || edges.size() % 2 ||
        edges.find_first_not_of("0123456789") != string::npos)
      return 2;
    for (size_t n = 0; n < edges.size(); n += 2) {
      int a = edges[n] - '0', b = edges[n + 1] - '0';
      if (a >= b || excepted[b][a])
        return 2;
      excepted[b][a] = true;
    }
    fprintf(stderr, "Excluding ONLY at first red turn after prefix: %s\n",
            edges.c_str());
  }
  if (argc < 6 || argc % 2)
    return 2;
  T h;
  h.act = h.mask = 1023;
  for (int i = 0; i < 10; i++) {
    h.D[i] = 3;
    h.g[i] = 1023 ^ (1u << i);
  }
  h.move(0, 1, 0);
  h.move(0, 2, 1);
  h.move(1, 2, 0);
  ++h.D[0];
  rounds = atoi(argv[2]);
  maxCalls = strtoull(argv[3], nullptr, 10);
  if (rounds < 0 || rounds > 21 || !maxCalls)
    return 2;
  for (int i = 4; i < argc; i++) {
    string arg = argv[i];
    if (arg.size() != 2 || arg.find_first_not_of("0123456789") != string::npos)
      return 2;
    int a = arg[0] - '0', b = arg[1] - '0';
    if (!(h.g[a] >> b & 1))
      return 2;
    h.move(a, b, i % 2);
  }
  int available = 0;
  for (int i = 1; i < W; ++i)
    for (int j = 0; j < i; ++j) {
      bool free = h.g[i] >> j & 1;
      if (excepted[i][j] && !free)
        return 2;
      if (free && !excepted[i][j])
        ++available;
    }
  if (!available)
    return 2;
  bool won = h.solve();
  fprintf(stderr,
          "won %d calls %llu expanded %llu successes %zu fixed calls %llu "
          "states %llu t %.3lf\n",
          won, openCalls, expanded, successes.size(), attempts, cn,
          clock() / 1e6);
  if (!won)
    return 1;
  if (!(out = fopen(argv[1], "wb")))
    return 2;
  h.writeTree(h, nullptr);
  if (fclose(out))
    return 2;
  printf("bytes %llu, open %zu, fixed %zu t %.3lf\n", nbytes, qproved.size(),
         cproved.size(), clock() / 1e6);
}
#endif

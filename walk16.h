// Verify the red choices separately. In packed mode recover advice from
// the search table, but never accept a position based on a search verdict.
// Check every possible blue response with a Boolean edge matrix.
#ifdef NDEBUG
#error Assertions required
#endif
#ifdef PACKED16
#ifdef DEEP16
constexpr int seenBits = 24;
#else
constexpr int seenBits = 26;
#endif
Entry *seen = new Entry[1u << seenBits]();
size_t visits;
#else
unordered_set<Key, Hash> seen;
#endif
unsigned long long blue, breaches;
struct Tree {
  int score[10]{};
  bool free[10][10]{};
#ifdef DEEP16
  // Necessary conditions for a single (i == j) or a pair at threshold
  // three. A pair has no internal edge here. Cancel two identical
  // incidences by crediting one of the moves to each player.
  bool viable(int i, int j) const {
    int slack[10];
    for (int u = 0; u < 10; u++)
      slack[u] = 3 - score[u];
    if (i == j)
      slack[i] -= 6;
    else {
      assert(!free[i][j]);
      slack[i] = -4 - score[i] - score[j];
      slack[j] = 99; // Isolate the superseded vertex.
    }
    auto edge = [&](int a, int b) {
      if (i == j)
        return free[a][b];
      if (a == b || a == j || b == j)
        return false;
      if (a == i)
        return free[i][b] != free[j][b];
      if (b == i)
        return free[a][i] != free[a][j];
      return free[a][b];
    };
    int zeros[10] = {};
    for (int a = 0; a < 10; a++) {
      if (slack[a] < 0)
        return false;
      for (int b = 0; b < 10; b++)
        if (!slack[b] && edge(a, b))
          zeros[a] |= 1 << b;
      if (__builtin_popcount(zeros[a]) > slack[a])
        return false;
      if (slack[a] > 0 && __builtin_popcount(zeros[a]) == slack[a])
        for (int b = 0; b < a; b++)
          if (slack[b] > 0 && __builtin_popcount(zeros[b]) == slack[b] &&
              edge(a, b) && !(zeros[a] & zeros[b]))
            return false;
    }
    return true;
  }
#endif
  void check(int turn) {
    // At every Alice turn, ensure no admissible joint or single target.
#ifdef DEEP16
    for (int i = 0; i < 10; i++) {
      assert(-3 <= score[i] && score[i] <= 3);
      if (score[i] == -3)
        assert(!viable(i, i));
      for (int j = 0; j < i; j++) {
        int sum = score[i] + score[j];
        assert(sum >= -4);
        if (sum == -4 && !free[i][j])
          assert(!viable(i, j));
      }
    }
#else
    int idx[10], num = 0;
    for (int i = 0; i < 10; i++) {
      assert(-2 <= score[i] && score[i] <= 3);
      if (score[i] == -2)
        idx[num++] = i;
    }
    for (int i = 1; i < num; i++)
      for (int j = 0; j < i; j++) {
        bool blocks = free[idx[i]][idx[j]];
        for (int k = 0; k < 10; k++)
          if (score[k] == 3 && free[k][idx[i]] != free[k][idx[j]])
            blocks = true;
        assert(blocks);
      }

#endif
    // At threshold one even a pure ceiling must fail. If there is a
    // high score it must be in a pair, otherwise an exposed edge of
    // two ones must meet the pair. Enumerate all viable partners.
    int high = -1, highs = 0, ones = 0;
    for (int i = 0; i < 10; i++) {
      if (score[i] >= 2) {
        high = i;
        highs++;
      }
      if (score[i] == 1)
        ones |= 1 << i;
    }
    if (highs <= 1) {
      auto exposed = [&](int mask) {
        for (int i = 0; i < 10; i++)
          if (mask >> i & 1)
            for (int j = 0; j < i; j++)
              if ((mask >> j & 1) && free[i][j])
                return true;
        return false;
      };
      if (highs == 0)
        assert(exposed(ones));
      for (int i = 0; i < 10; i++)
        if (highs ? i == high : score[i] == 1) {
          if (exposed(ones & ~(1 << i)))
            continue;
          for (int j = 0; j < 10; j++)
            if (i != j)
              assert(score[i] + score[j] + int(free[i][j]) > 0);
        }
    }
    if (turn == limit)
      return;
    // Match a certificate key (ordering just a speedup, no inference).
    int p[10], f[10]{}, w[10];
    ll z[10];
    for (int i = 0; i < 10; i++) {
      p[i] = i;
      for (int j = 0; j < 10; j++)
        f[i] += free[i][j];
      w[i] = 1 + 4099 * f[i] + 257 * (score[i] + 3);
    }
    for (int i = 0; i < 10; i++) {
      z[i] = 177701ull * w[i];
      for (int j = 0; j < 10; j++)
        if (free[i][j])
          z[i] += w[j] * w[j];
    }
    stable_sort(p, p + 10, [&](int i, int j) { return z[i] < z[j]; });
    Key key{1, 0};
    for (int i = 0; i < 10; i++) {
      key.a = key.a * 8 + score[p[i]] + scoreShift;
      for (int j = i - 1; j >= 0; j--)
        key.b = 2 * key.b + free[p[i]][p[j]];
    }
#ifdef PACKED16
    // Retrieve only a red move. Legality, all conditions and every reply
    // are still checked here, even when the generator returns a cache hit.
    ll a = key.a, b = key.b;
    auto &prior = seen[hashkey(a, b) >> (64 - seenBits)];
    if (prior.a == a && prior.b == b)
      return;
    Entry &adv = cache[hashkey(a, b) >> (64 - ::w)];
    if ((adv.a >> 7) != a || (adv.b >> 1) != b) {
      G h;
      for (int i = 0; i < 10; ++i) {
        h.s[i] = score[i];
        h.g[i] = 0;
        for (int j = 0; j < 10; ++j)
          h.g[i] |= unsigned(free[i][j]) << j;
      }
      assert(!h.solve(turn));
    }
    assert((adv.a >> 7) == a && adv.b == 2 * b);
    int move = adv.a & 127;
    assert(move < 100);
    Tree red = *this;
    int u = p[move / 10], v = p[move % 10];
#else
    if (seen.count(key))
      return;

    ll code = advice.at(key);
    int move = code % 100;
    code /= 100;
    int q[10];
    Tree red;
    for (int i = 0; i < 10; i++) {
      q[i] = code % 10;
      code /= 10;
      for (int j = 0; j < i; j++)
        assert(q[i] != q[j]);
      red.score[q[i]] = score[p[i]];
      for (int j = 0; j < i; j++)
        red.free[q[i]][q[j]] = red.free[q[j]][q[i]] = free[p[i]][p[j]];
    }
    int u = move / 10, v = move % 10;
#endif
    assert(red.free[u][v]);
    red.free[u][v] = red.free[v][u] = false;
    red.score[u]++;
    red.score[v]++;
#ifdef DEEP16
    assert(*min_element(red.score, red.score + 10) >= -2);
#endif
    for (int a = 1; a < 10; a++)
      for (int b = 0; b < a; b++)
        if (red.free[a][b]) {
          blue++;
          Tree x = red;
          x.free[a][b] = x.free[b][a] = false;
          x.score[a]--;
          x.score[b]--;
          if (*max_element(x.score, x.score + 10) <= 3)
            x.check(turn + 1);
          else {
            assert(*min_element(x.score, x.score + 10) >= -3);
            if (turn + 1 < limit) {
              ++breaches;
              // Use any vertex still at four. The fixed solver here needs
              // only a positive proof of the simultaneous red demands.
              bool ok = false;
              for (int i = 0; i < 10 && !ok; i++)
                if (x.score[i] == 4) {
#ifdef ALTERNATE16
#ifdef DEEP16
                  if (solved.size() > 3000000)
                    solved.clear();
#endif
                  Board state(10);
                  for (int j = 0; j < 10; ++j) {
                    state.s[j] = x.score[j] + (j == i ? -5 : 3);
                    for (int k = 0; k < j; ++k)
                      if (x.free[j][k])
                        state.flip(j, k);
                  }
                  for (int j = 0; j < 10 && !ok; ++j)
                    if (x.free[i][j]) {
                      Board b = state;
                      b.play(i, j, 1);
                      ok = b.fixed();
                    }
#else
                  C c;
                  c.act = 1023;
                  for (int j = 0; j < 10; j++) {
                    for (int k = 0; k < 10; k++)
                      if (x.free[j][k])
                        c.g[j] |= 1u << k;
                    int diff = pc(c.g[j]) - x.score[j] + (i == j ? 5 : -3);
                    assert(diff % 2 == 0);
                    c.D[j] = diff / 2;
                  }
                  for (int j = 0; j < 10 && !ok; j++)
                    if (x.free[i][j]) {
                      C h = c;
                      h.move(i, j, 1);
                      ok = h.win();
                    }
#endif
                }
              assert(ok);
            }
          }
        }
#ifdef PACKED16
    prior = {key.a, key.b};
    ++visits;
#else
    seen.insert(key);
#endif
  }
};

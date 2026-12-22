// Alternate check of the interrupted stars. Use C++17 with assertions enabled.
// The search suggests open replies. The fixed game uses direct minimax.
#ifdef NDEBUG
#error Assertions required
#endif
#define main proposed_main
#include "star_cases.cpp"
#undef main
#include <cassert>
#include "record15.h"
#include <unordered_map>
#include <unordered_set>

using Code = __uint128_t;
struct Hash {
  size_t operator()(Code a) const {
    return uint64_t(a) * 0x876849c7dca98793ULL ^
           uint64_t(a >> 64) * 0xa643a5339643552bULL;
  }
};
unordered_map<Code, bool, Hash> memo;
unordered_set<Code, Hash> checked;
ll openReplies = 0, fixedReplies = 0, discards = 0, reserved[3] = {},
   targets = 0;
int pick(unsigned &s) {
  int i = __builtin_ctz(s);
  s &= s - 1;
  return i;
}
int pop(unsigned f) { return __builtin_popcount(f); }
struct Board {
  unsigned active = 511, g[9] = {};
  // Current scores in open play and remaining slack after commitment.
  int s[9] = {};
  // Split all equal pairs of singles. Parity determines the remaining bit.
  bool single(int i) const { return (pop(g[i]) + s[i]) % 2 != 0; }
  void toggle(int i, int j) {
    assert(i != j);
    g[i] ^= 1u << j;
    g[j] ^= 1u << i;
  }
  void take(int i, int j, int sign) {
    assert(active >> i & 1);
    if (i == j)
      assert(single(i));
    else {
      assert(g[i] >> j & 1);
      toggle(i, j);
      s[j] += sign;
    }
    s[i] += sign;
  }
  Code key() const {
    int p[9], w[9], z[9], n = 0;
    for (unsigned b = active; b;) {
      int i = pick(b);
      p[n++] = i;
      w[i] = 64 * pop(g[i]) + s[i];
    }
    for (int k = 0; k < n; ++k) {
      int i = p[k];
      z[i] = w[i] * 4096;
      for (unsigned b = g[i]; b;)
        z[i] += w[pick(b)];
    }
    sort(p, p + n, [&](int i, int j) { return z[i] != z[j] ? z[i] < z[j] : i < j; });
    Code a = 1;
    for (int i = 0; i < n; ++i) {
      int v = p[i];
      assert(-32 <= s[v] && s[v] < 32);
      a = a * 64 + (s[v] + 32);
      for (int j = 0; j < i; ++j)
        a = a * 2 + ((g[v] >> p[j]) & 1);
    }
    return a;
  }
  struct Play {
    int i, j, w;
    bool operator<(Play b) const { return w > b.w; }
  };
  int moves(Play *out, int sign) const {
    int count = 0, w[9];
    for (unsigned b = active; b;) {
      int i = pick(b);
      w[i] = 12000 / (2 + s[i]) - sign * 70 * pop(g[i]);
      if (single(i))
        out[count++] = {i, i, w[i]};
      for (unsigned e = g[i] & ~b; e;) {
        int j = pick(e);
        out[count++] = {i, j, w[i] + w[j]};
      }
    }
    sort(out, out + count);
    return count;
  }
  bool win() {
    // Slack at least the graph degree means singles alone suffice.
    for (unsigned b = active; b;) {
      int i = pick(b);
      if (s[i] < 0)
        return false;
      if (s[i] < pop(g[i]))
        continue;
      active ^= 1u << i;
      b |= g[i];
      for (unsigned e = g[i]; e;)
        g[pick(e)] ^= 1u << i;
      g[i] = 0;
    }
    if (!active)
      return true;
    Code k = key();
    auto it = memo.find(k);
    if (it != memo.end())
      return it->second;
    Play first[45], second[45];
    int n = moves(first, -1);
    assert(n);
    for (int i = 0; i < n; ++i) {
      Board a = *this;
      a.take(first[i].i, first[i].j, -1);
      int count = a.moves(second, 1);
      bool found = false;
      for (int j = 0; j < count && !found; ++j) {
        Board b = a;
        b.take(second[j].i, second[j].j, 1);
        found = b.win();
      }
      if (!found)
        return memo[k] = false;
      ++fixedReplies;
    }
    return memo[k] = true;
  }
  Q proposal() const {
    Q x;
    x.act = active;
    x.mask = 511;
    for (unsigned b = active; b;) {
      int i = pick(b);
      x.g[i] = g[i];
      x.st[i] = single(i);
      x.D[i] = (pop(g[i]) + single(i) + s[i] - 4) / 2;
    }
    return x;
  }

  bool commit(int t, int i, int j = -1, int k = -1) const {
    Board x = *this;
    for (unsigned b = active; b;) {
      int v = pick(b);
      x.s[v] = t - s[v];
    }
    if (fallback)
      x.s[i] = 4 - s[i];
    else if (j < 0)
      x.s[i] = -t - s[i];
    else {
      x.active ^= 1u << j;
      x.s[i] = 2 - 2 * t - s[i] - s[j];
      // Internal edge alone costs two. Splitting it with a crossing
      // costs at most one at the pair and one at the outside endpoint.
      if (g[i] >> j & 1)
        x.s[i] -= (k < 0 ? 2 : 1);
      if (k >= 0) {
        assert((g[i] >> j & 1) && ((g[i] | g[j]) >> k & 1) && k != i && k != j);
        x.s[k]--;
      }
      for (unsigned b = x.active ^ (1u << i); b;) {
        int v = pick(b);
        int c = ((g[i] >> v) & 1) + ((g[j] >> v) & 1) - (v == k);
        x.g[v] &= ~((1u << i) | (1u << j));
        x.g[i] &= ~(1u << v);
        if (c == 1)
          x.toggle(i, v);
      }
      x.g[i] &= x.active;
      x.g[j] = 0;
    }
    if (!x.win())
      return false;
    target15(t, i, j, k);
    ++targets;
    if (k >= 0)
      ++reserved[((g[i] >> k) & 1) + ((g[j] >> k) & 1)];
    return true;
  }
  bool witness(int t) const {
    for (unsigned b = active; b;) {
      int i = pick(b);
      if (fallback) {
        if (commit(2, i))
          return true;
        continue;
      }
      if (s[i] > 1 - t)
        continue;
      if (s[i] <= -t && commit(t, i))
        return true;
      for (unsigned a = active ^ (1u << i); a;) {
        int j = pick(a);
        if (s[i] + s[j] > 2 - 2 * t)
          continue;
        if (commit(t, i, j))
          return true;
        if (!(g[i] >> j & 1))
          continue;
        unsigned others = active ^ (1u << i) ^ (1u << j);
        for (unsigned c = (g[i] | g[j]) & others; c;)
          if (commit(t, i, j, pick(c)))
            return true;
      }
    }
    return false;
  }
  bool tryDrop(int depth) const {
    for (int i = 0; i < 9; ++i)
      if (active >> i & 1)
        for (int j = 0; j < i; ++j)
          if (active >> j & 1) {
            int bound =
                s[i] + s[j] + 2 * ((g[i] >> j) & 1) + (single(i) != single(j));
            Board x = *this;
            x.active ^= (1u << i) | (1u << j);
            for (unsigned b = x.active; b;) {
              int v = pick(b);
              int n = pop(g[v] & ~x.active);
              if (n == 1)
                ++bound;
              x.g[v] &= x.active;
            }
            x.g[i] = x.g[j] = 0;
            if (bound <= 0 && bound >= -2 && x.proposal().solve(depth)) {
              emit15(128 + 10 * i + j);
            ++discards;
              x.verify(depth);
              return true;
            }
          }
    return false;
  }
  void verify(int depth = 0) const {
    Code h = key();
    if (checked.count(h))
      return;
    if (!fallback) {
      int lo = 100, hi = -100;
      for (unsigned b = active; b;) {
        int i = pick(b), worst = s[i] + pop(g[i]) + single(i);
        lo = min(lo, worst);
        hi = max(hi, worst);
      }
      if (lo + hi <= 0) {
        emit15(255);
        checked.insert(h);
        return;
      }
    }
    Q q = proposal();
    if (fallback ? q.cap_one() : q.goal(4) || q.goal(2)) {
      assert(fallback ? witness(2) : witness(4) || witness(2));
      checked.insert(h);
      return;
    }
    if (!fallback && tryDrop(depth)) {
      checked.insert(h);
      return;
    }
    emit15(254);
    assert(depth < LIMIT || (!fallback && pop(active) <= 5));
    int count = 0;
    for (int i = 0; i < 9; ++i)
      if (active >> i & 1)
        for (int j = 0; j <= i; ++j)
          if (i == j ? single(i) : (g[i] >> j & 1)) {
            Board b = *this;
            b.take(i, j, 1);
            ++count;
            Move candidates[45];
            int len = b.proposal().qmoves(candidates, true);
            bool ok = false;
            for (int pass = 0; pass < 2 && !ok; ++pass)
              for (int r = 0; r < len && !ok; ++r) {
                Board c = b;
                c.take(candidates[r].i, candidates[r].j, -1);
                if (!c.proposal().solve(depth + 1, !pass))
                  continue;
                emit15(10 * candidates[r].i + candidates[r].j);
                c.verify(depth + 1);
                ++openReplies;
                ok = true;
              }
            assert(ok);
          }
    assert(count);
    checked.insert(h);
  }
};
Board opening(Case r) {
  int board[11][11] = {};
  auto play = [&](int i, int j, int col) {
    assert(i != j && !board[i][j]);
    board[i][j] = board[j][i] = col;
  };
  for (int i = 0; i < r.k; ++i) {
    play(0, 2 * i + 1, 1);
    play(0, 2 * i + 2, -1);
  }
  play(r.red[0] - 'a', r.red[1] - 'a', 1);
  play(r.blue[0] - 'a', r.blue[1] - 'a', -1);
  int x = r.drop[0] - 'a', y = r.drop[1] - 'a', d[11] = {2}, idx[11], c = 0;
  for (int i = 0; i < 11; ++i) {
    if (i != x && i != y)
      idx[i] = c++;
    for (int j = 0; j < 11; ++j)
      d[i] += board[i][j];
  }
  assert(c == 9);
  int upper = d[x] + d[y] + (!board[x][y] ? 2 : 0);
  Board b;
  for (int i = 0; i < 11; ++i)
    if (i != x && i != y) {
      b.s[idx[i]] = d[i];
      if ((!board[i][x]) + (!board[i][y]) == 1) {
        upper++;
      }
      for (int j = 0; j < i; ++j)
        if (j != x && j != y && !board[i][j])
          b.toggle(idx[i], idx[j]);
    }
  assert(upper <= (r.limited ? -2 : 0));
  return b;
}
// Each color class of leaves is interchangeable.
void coverage() {
  int count = 0;
  for (int k = 0; k <= 4; ++k) {
    auto type = [&](int u, int v) {
      auto color = [&](int i) { return i > 2 * k ? 2 : i % 2; };
      return 3 * min(color(u), color(v)) + max(color(u), color(v));
    };
    bool need[9] = {};
    for (int i = 1; i <= 10; ++i)
      for (int j = 1; j < i; ++j)
        need[type(i, j)] = true;
    for (auto r : cases)
      if (r.k == k) {
        int u = r.red[0] - 'a', v = r.red[1] - 'a';
        assert(1 <= u && u <= 10 && 1 <= v && v <= 10 && u != v);
        int t = type(u, v);
        assert(need[t]);
        need[t] = false;
        opening(r);
        ++count;
      }
    for (bool b : need)
      assert(!b);
  }
  assert(count == 23);
}

void capGames() {
  Board base;
  for (int i = 0; i < 9; ++i) {
    base.g[i] = 511 ^ (1 << i);
    base.s[i] = 2;
  }
  Board first = base, second = base, third = base;
  first.take(0, 1, -1);
  second.s[0] = 0;
  third.s[0] = -2;
  third.take(0, 1, 1);
  third.take(0, 2, 1);
  assert(first.win() && second.win() && third.win());
  for (int k = 2; k <= 5; ++k) {
    Board v = base;
    // The remaining mark has 10-2k free moves and needs 5-k.
    v.s[0] = 0;
    for (int i = 1; i <= 2 * k - 2; ++i) {
      v.toggle(0, i);
      v.s[i] = (i <= k - 2 || i == 2 * k - 2) ? 3 : 1;
    }
    assert(v.win());
  }
}
// The deadline games have no singles during open play. Test every
// exception and enumerate ordinary moves directly for both colors.
unordered_map<Code, bool, Hash> timed;
bool byRound(const Board &x, int left) {
  Code k = (x.key() << 3) + left;
  auto it = timed.find(k);
  if (it != timed.end())
    return it->second;
  if (!left)
    return timed[k] = x.witness(2);
  if (byRound(x, 0))
    return timed[k] = true;
  auto list = [](const Board &b, Board::Play *r) {
    int n = 0;
    for (int i = 0; i < 9; ++i) {
      assert(!b.single(i));
      for (int j = 0; j < i; ++j)
        if (b.g[i] >> j & 1)
          r[n++] = {i, j, 50 * (b.s[i] + b.s[j]) + pop(b.g[i]) + pop(b.g[j])};
    }
    sort(r, r + n);
    return n;
  };
  Board::Play red[36], blue[36];
  int n = list(x, red);
  assert(n);
  for (int i = 0; i < n; ++i) {
    Board a = x;
    a.take(red[i].i, red[i].j, 1);
    int m = list(a, blue);
    bool ok = false;
    for (int t = 0; t <= left - 1 && !ok; t += max(1, left - 1)) {
      for (int j = 0; j < m && !ok; ++j) {
        Board b = a;
        b.take(blue[j].i, blue[j].j, -1);
        ok = byRound(b, t);
      }
    }
    if (!ok)
      return timed[k] = false;
  }
  return timed[k] = true;
}

#ifndef AUDIT_BOARD_ONLY
int main(int argc, char **argv) {
  if (argc != 2 || !argv[1][0] || argv[1][1])
    return 2;
  char mode = argv[1][0];
  coverage();
  fallback = mode == 'f';
  int k = mode - '0';
  if (mode == 'x' || mode == 'y' || mode == 'z' || mode == 'w') {
    fallback = true;
    int rounds = mode == 'x' ? 2 : mode == 'w' ? 4 : 3;
    int star = (mode == 'y' || mode == 'w') ? 3 : 2;
    bool won = byRound(opening({star, "bd", "ce", "ce", true}), rounds);
    printf("k%d by round %d %s, timed %zu\n", star, rounds, won ? "YES" : "NO",
           timed.size());
    assert(won == (mode == 'z' || mode == 'w'));
  } else if (mode == 'c')
    capGames();
  else {
    if (!fallback && (k < 0 || k > 4))
      return 2;
    LIMIT = fallback ? 4 : (k == 2 ? 8 : 7);
    for (auto r : cases)
      if (r.limited == fallback && (fallback || k == r.k)) {
        if (fallback) {
          Board b = opening(r);
          assert(byRound(b, 4));
          unsigned choices = 0;
          for (int j = 0; j < 9; ++j)
            if (b.commit(2, j))
              choices |= 1u << j;
          unsigned expected = r.red[1] == 'c' ? 3 : r.red[1] == 'f' ? 1 : 0;
          assert(choices == expected);
          printf("immediate exception mask %u ", choices);
        } else
          opening(r).verify();
        printf("k%d %s OK\n", r.k, r.red);
        fflush(stdout);
      }
  }
  printf("%c open %zu replies %llu targets %llu drops %llu reserved %llu %llu "
         "fixed %zu replies %llu\n",
         mode, checked.size(), openReplies, targets, discards, reserved[1],
         reserved[2], memo.size(), fixedReplies);
}
#endif

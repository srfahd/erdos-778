// Three-vertex transfer, enter the unfinished core or use its two centers.
// g++ -std=c++17 -O3 threegate.cpp -o threegate && ./threegate
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

using Edge = std::pair<int, int>;
using Mask = std::uint32_t;
struct Cache {
  std::uint64_t key;
  unsigned stamp;
  bool result;
};
constexpr int bits = 20;
Cache table[1 << bits];
unsigned serial;
std::uint64_t calls;

struct Board {
  std::vector<int> d;
  std::vector<Edge> moves;
  bool heavy = false;
  int limit = 10;
  int starter = -1;
  std::vector<Edge> pairs;
  int missing[16] = {};

  bool terminal() const {
    if (heavy) {
      if (*std::max_element(d.begin() + 3, d.end()) > 1)
        return false;
      int lo = *std::min_element(d.begin(), d.begin() + 3);
      int hi = *std::max_element(d.begin(), d.begin() + 3);
      return hi <= 3 || lo + hi <= 0;
    }
    // Upper bounds for the minimum and the maximum outside
    // vertex pairs that already cover one another.
    int lower = 99, upper = -99, paired = 0;
    for (auto [i, j] : pairs) {
      paired |= (1 << i) | (1 << j);
      int c = d[i] + d[j];
      assert(c % 2 == 0);
      int l = c / 2;
      if (l % 2 == 0)
        --l;
      lower = std::min(lower, l);
      if (c > 0)
        upper = std::max({upper, d[i] + missing[i], d[j] + missing[j]});
    }
    for (int i = 0; i < int(d.size()); ++i)
      if (!(paired >> i & 1)) {
        lower = std::min(lower, d[i]);
        upper = std::max(upper, d[i]);
      }
    return upper + lower <= 0;
  }

  // Group moves by the unordered pair of blocks at their ends.
  // Split consecutive pairs, recording individual possible gains.
  void shrink() {
    int rep[16];
    for (int i = 0; i < 16; ++i)
      rep[i] = i;
    for (auto [a, b] : pairs)
      rep[b] = a;
    int live[256] = {};
    std::vector<Edge> F;

    for (auto [a, b] : moves) {
      int i = rep[a], j = rep[b];
      if (i > j)
        std::swap(i, j);
      int id = i * 16 + j;
      if (live[id]) {
        int k = live[id] - 1;
        auto [u, v] = F[k];
        F[k] = {-1, -1};
        for (int t : {a, b})
          if (t != u && t != v)
            ++missing[t];
        for (int t : {u, v})
          if (t != a && t != b)
            ++missing[t];
        live[id] = 0;
      } else {
        F.emplace_back(a, b);
        live[id] = int(F.size());
      }
    }
    moves.clear();
    for (auto e : F)
      if (e.first >= 0)
        moves.push_back(e);
  }

  bool search(Mask left, Mask red, int delta) {
    ++calls;
    if (!left)
      return terminal();
    std::uint64_t key = (std::uint64_t(left) << 32) | red;
    Cache &c = table[(key * 11400714819323198485ull) >> (64 - bits)];
    if (c.stamp == serial && c.key == key)
      return c.result;
    bool ok = delta > 0;
    for (Mask choices = left; choices; choices &= choices - 1) {
      unsigned i = __builtin_ctz(choices);
      auto [u, v] = moves[i];
      d[u] += delta;
      d[v] += delta;
      bool child =
          search(left ^ (1u << i), delta > 0 ? red | (1u << i) : red, -delta);
      d[u] -= delta;
      d[v] -= delta;
      if (child != ok) {
        ok = child;
        break;
      }
    }
    c = {key, serial, ok};
    return ok;
  }

  bool test(bool isHeavy) {
    assert(moves.size() < 32);
    ++serial;
    assert(serial);
    heavy = isHeavy;
    return search((1u << moves.size()) - 1, 0, heavy ? 1 : starter);
  }

  void row(int score, int mask) {
    int v = int(d.size());
    d.push_back(score);
    for (int i = 0; i < 3; ++i)
      if ((mask >> i) & 1)
        moves.emplace_back(i, v);
  }
};

// Try matchings with at most four vertex pairs.
bool attempt(Board &g, int need, int start, int used) {
  if (!need) {
    Board h = g;
    h.shrink();
    return int(h.moves.size()) <= h.limit && h.test(false);
  }
  int n = int(g.d.size());
  for (int i = start; i < n; ++i)
    if (!(used >> i & 1))
      for (int j = i + 1; j < n; ++j)
        if (!(used >> j & 1)) {
          g.pairs.emplace_back(i, j);
          if (attempt(g, need - 1, i + 1, used | (1 << i) | (1 << j)))
            return true;
          g.pairs.pop_back();
        }
  return false;
}

bool certificate(Board g) {
  assert(g.d.size() <= 16);
  for (int i = 0; i < int(g.d.size()); ++i) {
    int value = g.d[i];
    for (auto [a, b] : g.moves)
      value += int(a == i || b == i);
    assert(value % 2 != 0);
  }
  for (int i = 1; i <= 4; ++i)
    if (attempt(g, i, 0, 0))
      return true;
  return false;
}

void verify(const Board &start, int splitParity, bool includeHeavy) {
  unsigned placements = 0, boards = 0, largest = 0;
  calls = 0;
  if (includeHeavy) {
    Board heavy = start;
    if (splitParity)
      heavy.row(0, 1);
    assert(heavy.test(true));
  }
  int n = int(start.d.size());
  for (int a = 3; a <= n; ++a)
    for (int b = a + 1; b <= n + 1; ++b) {
      if (b == n + 1 && a != n)
        continue;
      int newCenters = (a >= n) + (b >= n);
      Board core = start;
      for (int j = 0; j < newCenters; ++j)
        core.row(0, 1);
      int h = (splitParity + newCenters) % 2;
      ++placements;
      // Keep 0 or 1 additional split columns. The parity h determines
      // how many split rows outside the core to keep.
      for (int extra = 0; extra <= 1; ++extra) {
        Board retained = core;
        if (extra)
          retained.row(0, 1);
        if (h != extra)
          retained.row(0, 1);
        for (int mask = 0; mask < (1 << n); mask += 8) {
          if ((mask >> a & 1) || (mask >> b & 1))
            continue;
          Board game = retained;
          int k = 0;
          for (int v = 3; v <= n + newCenters; ++v)
            if ((mask >> v & 1) || (v == n + newCenters && extra)) {
              game.moves.emplace_back(a, v);
              game.moves.emplace_back(b, v);
              ++k;
            }
          // The core is unfinished. Keep two split columns
          // if deleting pairs would have removed all of it.
          if (k == 0) {
            for (int i = 0; i < 2; ++i) {
              int t = int(game.d.size());
              game.row(0, 1);
              game.moves.emplace_back(a, t);
              game.moves.emplace_back(b, t);
            }
            k = 2;
          }
          // A and B have identical split rows if both are new.
          // Otherwise try both orientations for even k.
          for (int s = (k % 2) - 2; s <= 0; s += 2) {
            if (s == 0 && newCenters == 2)
              continue;
            Board final = game;
            final.d[a] += s;
            final.d[b] += -2 - s;
            largest = std::max(largest, unsigned(final.moves.size()));
            assert(certificate(final));
            ++boards;
          }
        }
      }
    }
  std::cout << placements << ' ' << boards << ' ' << largest << " calls "
            << calls << std::endl;
}

#ifdef NDEBUG
#error Enable assertions for this verifier.
#endif
#ifndef THREEGATE_LIBRARY
int main() {
  // The six crossings at qz. Bits 1,2,4 are links to v,p,q.
  const int fresh[] = {1, 2, 1, 2, 3, 1};
  const int shift[] = {1, 0, 1, 1, 0, 2};
  for (int i = 0; i < 6; ++i) {
    Board G;
    int f = fresh[i], t = shift[i];
    G.d = {1, t, -t};
    G.row(1, i == 2 ? 0 : 6);
    G.row(1, 5);
    G.row(1, 3);
    if (i >= 2) {
      G.moves.emplace_back(0, 1);
      G.moves.emplace_back(0, 2);
    }
    for (int j = 1; j < f; ++j)
      G.row(0, 7);
    verify(G, (f + 1) % 2, i < 5);
  }
  // With no fresh rows, after qx or vy respectively.
  for (bool qx : {true, false}) {
    Board G;
    G.d = qx ? std::vector<int>{1, 1, -1} : std::vector<int>{2, 1, -2};
    G.row(qx ? 2 : 1, qx ? 2 : 6);
    G.row(qx ? 1 : 2, qx ? 5 : 4);
    G.moves.emplace_back(0, 1);
    G.moves.emplace_back(0, 2);
    verify(G, 1, false);
  }
  Board P;
  P.d = {2, 1, -1};
  P.row(1, 6);
  P.row(1, 5);
  P.moves.emplace_back(0, 1);
  verify(P, 1, true);
}
#endif

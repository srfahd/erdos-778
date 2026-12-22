// Search for an Alice strategy in the round-nine threshold test for P10.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <unordered_map>
#include <unordered_set>

using namespace std;
constexpr int n = 10;
using U = uint64_t;

struct Key {
  U scores, graph;
  bool operator==(const Key& k) const {
    return scores == k.scores && graph == k.graph;
  }
};
struct Hash {
  size_t operator()(const Key& k) const {
    return (k.scores * 0x9E3779B97F4A7C15ULL) ^ (k.graph * 0x3C79AC492BA7B653ULL);
  }
};

struct Move {
  int value, i, j;
  bool operator<(const Move& b) const { return value > b.value; }
};
unordered_map<Key, bool, Hash> outcomes;
unordered_set<Key, Hash> written;
FILE* out;

struct Position {
  int d[n] = {2};
  unsigned g[n];
  Position() {
    for (int i = 0; i < n; ++i) g[i] = ((1u << n) - 1) ^ (1u << i);
  }

  void play(int i, int j, int color) {
    g[i] ^= 1u << j;
    g[j] ^= 1u << i;
    d[i] += color;
    d[j] += color;
  }

  Key key() const {
    U h[n], z[n];
    int p[n];
    for (int i = 0; i < n; ++i) {
      p[i] = i;
      h[i] = 1 + 4099 * __builtin_popcount(g[i]) + 257 * (d[i] + 16);
    }
    for (int i = 0; i < n; ++i) {
      z[i] = h[i] * 177701;
      for (unsigned t = g[i]; t; t &= t - 1) {
        int j = __builtin_ctz(t);
        z[i] += h[j] * h[j];
      }
    }
    sort(p, p + n, [&](int i, int j) {
      return z[i] == z[j] ? i < j : z[i] < z[j];
    });
    Key k{};
    for (int i = 0; i < n; ++i) {
      k.scores = k.scores * 32 + (d[p[i]] + 16);
      for (int j = 0; j < i; ++j)
        k.graph = 2 * k.graph + ((g[p[i]] >> p[j]) & 1);
    }
    return k;
  }

  bool possible(int k, int target = -1) const {
    unsigned tight = 0;
    int slack[n];
    for (int i = 0; i < n; ++i) {
      slack[i] = k - d[i] - (i == target ? 2 * k : 0);
      if (slack[i] < 0) return false;
      if (!slack[i]) tight |= 1u << i;
    }
    for (int i = 0; i < n; ++i)
      if (__builtin_popcount(g[i] & tight) > slack[i]) return false;
    return true;
  }

  bool early(int rounds) const {
    return rounds < 9 && *min_element(d, d + n) - (9 - rounds) > -5
           && !possible(3);
  }

  bool candidate() const {
    if (possible(1)) return true;
    for (int k = 3; k <= 9; k += 2) {
      if (!possible(k)) continue;
      int equal = 0;
      for (int i = 0; i < n; ++i) {
        if (d[i] < -k) return true;
        if (d[i] == -k && (++equal > 1 || possible(k, i))) return true;
      }
    }
    return false;
  }

  // Heuristic ordering only. The verifier ignores all these weights.
  int moves(Move* list, bool blue) const {
    int w[n], count = 0;
    for (int i = 0; i < n; ++i) {
      int v = d[i], f = __builtin_popcount(g[i]);
      if (blue) {
        if (v >= 4) w[i] = v * 10000;
        else if (v <= -2) w[i] = 5000 - 100 * v - f;
        else if (v < 0) w[i] = 2200 + f;
        else if (v == 3) w[i] = 1400 - f;
        else if (!v) w[i] = 1400 + f;
        else w[i] = 120 + v * 250 + f;
      } else {
        if (v >= 4) w[i] = v * 3000;
        else if (v >= 3) w[i] = v * 600;
        else if (v <= -2) w[i] = 4000 + f;
        else if (v == 2) w[i] = 1450 + f;
        else w[i] = abs(v) * 500 - v * 50 + f;
      }
      for (int j = 0; j < i; ++j)
        if ((g[i] >> j) & 1) list[count++] = {w[i] + w[j], i, j};
    }
    sort(list, list + count);
    return count;
  }

  bool blocks(Move edge, int rounds) const {
    Position red = *this;
    red.play(edge.i, edge.j, 1);
    Move list[45];
    int count = red.moves(list, true);
    for (int t = 0; t < count; ++t) {
      Position next = red;
      next.play(list[t].i, list[t].j, -1);
      if (!next.wins(rounds + 1)) return false;
    }
    return true;
  }

  bool wins(int rounds) const {
    if (early(rounds)) return true;
    // Search a stronger Alice strategy, also ruling out earlier candidates.
    if (candidate()) return false;
    if (rounds == 9) return true;
    auto k = key();
    auto found = outcomes.find(k);
    if (found != outcomes.end()) return found->second;
    Move list[45];
    int count = moves(list, false);
    for (int t = 0; t < count; ++t)
      if (blocks(list[t], rounds)) return outcomes[k] = true;
    return outcomes[k] = false;
  }

  void write(int rounds) const {
    if (early(rounds) || rounds == 9 || !written.insert(key()).second) return;
    Move list[45];
    int count = moves(list, false);
    for (int t = 0; t < count; ++t) {
      Move edge = list[t];
      if (!blocks(edge, rounds)) continue;
      if (fputc(10 * edge.i + edge.j, out) == EOF) exit(2);
      Position red = *this;
      red.play(edge.i, edge.j, 1);
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < i; ++j) {
          if (!((red.g[i] >> j) & 1)) continue;
          Position next = red;
          next.play(i, j, -1);
          next.write(rounds + 1);
        }
      }
      return;
    }
    abort();
  }
};

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  Position x;
  if (!x.wins(0)) return 1;
  if (!(out = fopen(argv[1], "wb"))) return 2;
  x.write(0);
  if (fclose(out)) return 2;
  printf("Wrote %zu red choices\n", written.size());
}

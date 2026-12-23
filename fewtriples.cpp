// Two or four degree-three rows after projection. Assertions required.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>

using namespace std;
using U = uint64_t;
using Column = array<int, 3>; // row mask, presence of a single, score
using Demands = array<int, 17>;
static vector<Column> columns, types;
static int rows, degree[4], n, g, all;
static int support[24], moves[17], W[17];
static long long counts[7], calls;
static U powers[25], cache[1 << 22], stamp;
static int sizeOf(int x) { return __builtin_popcount(unsigned(x)); }

// Assign twice the positive demands to disjoint sets of moves.
bool slots(const Demands &b, int free) {
  int who[16], k = 0, total = 0;
  for (int i = 0; i < n; ++i)
    if (b[i] > 0) {
      if (2 * b[i] > sizeOf(moves[i] & free))
        return false;
      who[k++] = i;
      total += 2 * b[i];
    }
  if (total > sizeOf(free))
    return false;
  static int used[1 << 16], need[1 << 16];
  for (int mask = 1; mask < (1 << k); ++mask) {
    int rest = mask & (mask - 1), i = who[__builtin_ctz(mask)];
    used[mask] = used[rest] | (moves[i] & free);
    need[mask] = need[rest] + 2 * b[i];
    if (need[mask] > sizeOf(used[mask]))
      return false;
  }
  return true;
}

bool attack() {
  Demands b{};
  for (int i = 0; i < n; ++i)
    b[i] = sizeOf(moves[i]) - W[i] - 1;
  for (int i = 0; i < n; ++i) {
    b[i] += 3;
    for (int m = moves[i]; m; m &= m - 1) {
      Demands c = b;
      int edge = m & -m;
      for (int x = support[__builtin_ctz(edge)]; x; x &= x - 1)
        --c[__builtin_ctz(x)];
      if (slots(c, all ^ edge))
        return true;
    }
    b[i] -= 3;
  }
  return false;
}

// Exact red counts on rows. Every remaining move is at most a single.
static int reds, blues;
void light(int i, int free, int red) {
  if ((reds & blues) == all)
    return;
  if (i < rows) {
    int row = moves[i];
    assert(sizeOf(row) == 3 && (row & free) == row);
    for (int x = row; x; x &= x - 1) {
      int one = x & -x;
      light(i + 1, free ^ row, red | (W[i] == 1 ? one : row ^ one));
    }
  } else if (free) {
    int bit = free & -free;
    light(i, free ^ bit, red);
    light(i, free ^ bit, red | bit);
  } else if (sizeOf(red) == g / 2) {
    int defect = 0;
    for (int j = rows; j < n; ++j) {
      int d = W[j] - sizeOf(moves[j] & red);
      if (d < 0 || (defect += d) > 1)
        return;
    }
    reds |= red;
    blues |= all ^ red;
  }
}

U &entry(U code) { return cache[(code * 11400714819323198485ull) >> 42]; }

// A sufficient test that Alice can secure the lower bounds early.
// Called only when Alice has the turn.
bool early(const Demands &b, int free, U key) {
  U &cell = entry(key);
  if (cell / 2 == key)
    return cell & 1;
  int need = 0, urgent = 0;
  for (int i = 0; i < n; ++i)
    if (b[i] > 0) {
      need += b[i];
      if (2 * b[i] > sizeOf(moves[i] & free))
        urgent |= 1 << i;
    }
  int budget = sizeOf(free) / 2 - 2;
  if (!need)
    return true;
  if (need > 2 * budget)
    return false;
  if (!urgent && need <= budget && slots(b, free))
    return true;
  for (int z = free; z; z &= z - 1) {
    int j = __builtin_ctz(z);
    if (urgent & ~support[j])
      continue;
    Demands c = b;
    bool useful = false;
    for (int u = support[j]; u; u &= u - 1)
      if (--c[__builtin_ctz(u)] >= 0)
        useful = true;
    if (!useful)
      continue;
    bool ok = true;
    int a = free ^ (1 << j);
    for (int y = a; y; y &= y - 1) {
      int k = __builtin_ctz(y);
      if (!early(c, a ^ (1 << k), key + powers[j] + 2 * powers[k])) {
        ok = false;
        break;
      }
    }
    if (ok) {
      cell = 2 * key + 1;
      return true;
    }
  }
  cell = 2 * key;
  return false;
}

// Per vertex, w below is half its final score if all free moves are blue.
bool win(int free, int red, U key, bool blue, bool heavy) {
  U &cell = entry(key);
  if (cell / 2 == key)
    return cell & 1;
  ++calls;
  int lo = 30, hi = -30, total = 0, rank[16];
  bool exact = true;
  for (int i = 0; i < n; ++i) {
    int w = sizeOf(red & moves[i]) - W[i];
    lo = min(lo, w);
    hi = max(hi, w);
    total += w;
    if (i < rows && w != 0)
      exact = false;
    int s = 2 * w + sizeOf(free & moves[i]);
    if (blue)
      rank[i] = s >= 3 ? 180 : s > 0 ? 60 : s < 0 ? 70 : 25;
    else
      rank[i] = s <= -3 ? 200 : s < 0 ? 60 : s > 0 ? 50 : 35;
  }
  if (lo >= -1 && (heavy || sizeOf(free) >= 4))
    return false;
  if (!free)
    return (lo <= -2 && lo + hi <= -1) ||
           (!heavy && hi <= 0 && total >= -1 && exact);
  pair<int, int> order[24];
  int length = 0;
  for (int bits = free; bits; bits &= bits - 1) {
    int j = __builtin_ctz(bits), weight = 0;
    for (int s = support[j]; s; s &= s - 1)
      weight += rank[__builtin_ctz(s)];
    order[length++] = {-weight, j};
  }
  sort(order, order + length);
  bool result = !blue;
  for (int i = 0; i < length; ++i) {
    int j = order[i].second, bit = 1 << j;
    if (win(free ^ bit, blue ? red : red | bit, key + (1 + blue) * powers[j],
            !blue, heavy) == blue) {
      result = blue;
      break;
    }
  }
  cell = 2 * key + result;
  return result;
}

void add(int s) {
  assert(g < 24);
  support[g] = s;
  for (int x = s; x; x &= x - 1)
    moves[__builtin_ctz(x)] |= 1 << g;
  ++g;
}

U fresh() {
  ++stamp;
  assert(stamp < (1u << 22));
  return stamp << 40;
}

void check() {
  ++counts[0];
  g = 0;
  n = rows + columns.size();
  assert(n <= 16);
  fill(moves, moves + n, 0);
  for (int i = 0; i < rows; ++i) {
    W[i] = i < rows / 2 ? 1 : 2;
    if (degree[i] == 2)
      add(1 << i);
  }
  for (int i = rows; i < n; ++i) {
    auto [mask, single, score] = columns[i - rows];
    W[i] = (sizeOf(mask) + single - score) / 2;
    if (single)
      add(1 << i);
    for (int x = mask; x; x &= x - 1)
      add((1 << i) | (x & -x));
  }
  if (g % 2)
    add(0);
  all = (1 << g) - 1;
  Demands b{};
  for (int i = 0; i < n; ++i)
    b[i] = W[i] - 1;
  if (slots(b, all))
    return;
  ++counts[1];
  if (attack())
    return;
  ++counts[2];
  reds = blues = 0;
  light(0, all, 0);
  if ((reds & blues) != all)
    return;
  ++counts[3];
  if (early(b, all, fresh()))
    return;
  ++counts[4];
  if (!win(all, 0, fresh(), false, false))
    return;
  ++counts[5];
  if (!win(all, 0, fresh(), true, true)) {
    ++counts[6];
    assert(false);
  }
}

bool least() {
  if (rows == 2)
    return true;
  for (int p = 1; p < 4; ++p) {
    auto other = columns;
    for (auto &a : other) {
      int m = 0;
      for (int i = 0; i < 4; ++i)
        if ((a[0] >> i) & 1)
          m |= 1 << (i ^ ((p >> (i / 2)) & 1));
      a[0] = m;
    }
    sort(other.begin(), other.end());
    if (other < columns)
      return false;
  }
  return true;
}

void generate(int start, int sum) {
  if (sum >= -2 && *min_element(degree, degree + rows) >= 2 && least())
    check();
  int left = 0;
  for (int i = 0; i < rows; ++i)
    if (degree[i] < 3)
      left |= 1 << i;
  for (int j = start; j < int(types.size()); ++j) {
    auto col = types[j];
    if (col[0] & ~left)
      continue;
    columns.push_back(col);
    for (int i = 0; i < rows; ++i)
      degree[i] += (col[0] >> i) & 1;
    generate(j, sum + col[2]);
    for (int i = 0; i < rows; ++i)
      degree[i] -= (col[0] >> i) & 1;
    columns.pop_back();
  }
}

int main() {
  powers[0] = 1;
  for (int i = 1; i <= 24; ++i)
    powers[i] = powers[i - 1] * 3;
  assert(powers[24] < (1ull << 40));
  for (rows = 2; rows <= 4; rows += 2) {
    types.clear();
    for (int m = 1; m < (1 << rows); ++m)
      for (int stub = 0; stub <= 1; ++stub) {
        int d = sizeOf(m) + stub;
        for (int s = -d; s < d; s += 2)
          if (d + abs(s) > 2)
            types.push_back({m, stub, s});
      }
    fill(counts, counts + 7, 0);
    calls = 0;
    generate(0, 0);
    printf("%d", rows);
    for (auto v : counts)
      printf(" %lld", v);
    printf(" calls %lld\n", calls);
    fflush(stdout);
  }
}

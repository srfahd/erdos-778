// Strict test with row scores of magnitude up to six. Compile with assertions
// enabled. Input per line: row count, stub mask, four center scores, then
// mask/score pairs. Output: 1 if Bob wins, 0 otherwise, followed by the number
// of cache misses.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
using namespace std;

using Centers = array<int, 4>;
using Key = __uint128_t;
struct State {
  Centers center;
  int stubs, n;
  // Each nonzero row code stores its score and its free column mask.
  array<int, 12> rows;
};

constexpr int bits = 24;
static Key cache[1 << bits];
static long long calls;
int row(int score, int mask) {
  assert(-6 <= score && score <= 6 && 0 <= mask && mask < 16);
  return 16 * (7 + score) + mask;
}

bool win(const State &input, bool red) {
  int low = -2, high = 2;
  bool noLight = false;
  for (int j = 0; j < input.n; ++j) {
    int id = input.rows[j], d = __builtin_popcount(id % 16), v = id / 16 - 7;
    assert(abs(v) + d <= 6);
    if (abs(v) > d)
      noLight = true;
    if (!d) {
      low = min(low, v);
      high = max(high, v);
    }
  }

  // When all-zero rows are impossible, the interval [-2,2] cannot
  // change the heavy test. Completed rows can enlarge this interval.
  State s = input;
  s.n = 0;
  for (int j = 0; j < input.n; ++j) {
    int id = input.rows[j], m = id % 16, d = __builtin_popcount(m),
        v = id / 16 - 7;
    if (!d)
      continue;
    if (noLight && (high == 6 || (v + d <= high && v - d >= low)))
      s.stubs ^= m;
    else
      s.rows[s.n++] = id;
  }
  if (noLight) {
    if (high > 2 || low == -2)
      s.rows[s.n++] = row(high, 0);
    if ((low == -6 && high < 6) || (low == -4 && high == 2))
      s.rows[s.n++] = row(low, 0);
  }
  assert(s.n <= 12);
  sort(s.rows.begin(), s.rows.begin() + s.n);

  // All four center scores, all rows, stub mask and player to move.
  Key key = 16 + s.stubs;
  for (int v : s.center) {
    assert(-16 <= v && v < 16);
    key = 32 * key + v + 16;
  }
  for (int j = 0; j < s.n; ++j)
    key = 256 * key + s.rows[j];
  key = 2 * key + red;
  uint64_t folded = uint64_t(key) ^ uint64_t(key >> 64);
  Key &cell = cache[(folded * 11400714819323198485ull) >> (64 - bits)];
  if (cell / 2 == key)
    return cell & 1;
  ++calls;

  bool any = false;
  int delta = red ? 1 : -1;
  for (int l = 0; l <= s.n; ++l) {
    int j = red ? s.n - 1 - l : l;
    if (l < s.n && j && s.rows[j] == s.rows[j - 1])
      continue;
    int available = l == s.n ? s.stubs : s.rows[j] % 16;
    for (int k = 0; k < 4; ++k) {
      int i = red ? 3 - k : k;
      if (!(available >> i & 1))
        continue;
      any = true;
      State a = s;
      a.center[i] += delta;
      if (l == s.n)
        a.stubs ^= 1 << i;
      else {
        a.rows[j] = row(a.rows[j] / 16 - 7 + delta, available ^ (1 << i));
        sort(a.rows.begin(), a.rows.begin() + a.n);
      }
      if (win(a, !red) != red) {
        cell = 2 * key + !red;
        return !red;
      }
    }
  }
  bool result = red;
  if (!any) {
    int lo = *min_element(s.center.begin(), s.center.end());
    int hi = *max_element(s.center.begin(), s.center.end());
    bool rowsZero = true;
    for (int i = 0; i < s.n; ++i) {
      int v = s.rows[i] / 16 - 7;
      lo = min(lo, v);
      hi = max(hi, v);
      rowsZero &= v == 0;
    }
    result = lo + hi <= -2 && lo <= -2 && (lo <= -4 || rowsZero);
  }
  cell = 2 * key + result;
  return result;
}

int main() {
  State s{};
  while (scanf("%d%d", &s.n, &s.stubs) == 2) {
    assert(0 <= s.n && s.n <= 11 && 0 <= s.stubs && s.stubs < 16);
    for (int &v : s.center) {
      int read = scanf("%d", &v);
      assert(read == 1);
    }
    for (int i = 0; i < s.n; ++i) {
      int m, v;
      int read = scanf("%d%d", &m, &v);
      assert(read == 2);
      s.rows[i] = row(v, m);
    }
    calls = 0;
    bool result = win(s, true);
    printf("%d %lld\n", int(result), calls);
    fflush(stdout);
  }
}

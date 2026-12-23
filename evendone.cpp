// Two or three consecutive same-row replies. Run with assertions enabled.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
using namespace std;

using Centers = array<int, 4>;
using Key = __uint128_t;
struct State {
  Centers center;
  int stubs, n;
  // Each nonzero row code stores its score and its free column mask.
  array<int, 6> rows;
};

constexpr int bits = 23;
static Key cache[1 << bits];
static long long calls;
int row(int score, int mask) {
  assert(-6 <= score && score <= 6 && 0 <= mask && mask < 16);
  return 16 * (7 + score) + mask;
}

bool win(const State &s, bool red) {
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

bool checked(Centers c, int u, int a, int b, int d = 0) {
  State s{c, 0, 0, {}};
  for (int i = 0; i < 4; ++i)
    if ((c[i] - u) % 2)
      s.stubs |= 1 << i;
  for (int i : {a, b, d})
    if (i) {
      ++s.center[0];
      --s.center[i];
      s.rows[s.n++] = row(-2, 15);
    }
  if (u && d) {
    // Pair the neutral with the first affected positive row and two stubs.
    assert(s.stubs == 15);
    s.stubs ^= 1 | (1 << a);
  } else {
    s.rows[s.n++] = row(2, 14 ^ (1 << a));
    if (u)
      s.rows[s.n++] = row(0, 15);
  }
  s.rows[s.n++] = row(2, 14 ^ (1 << b));
  if (d)
    s.rows[s.n++] = row(2, 14 ^ (1 << d));
  assert(s.n <= 6);
  sort(s.rows.begin(), s.rows.begin() + s.n);
  return win(s, true);
}

int main() {
  Centers starts[] = {{-6, 0, 0, 4}, {-6, 0, 1, 3},  {-6, 0, 2, 2},
                      {-6, 1, 1, 2}, {-5, -1, 1, 3}, {-5, 0, 0, 3},
                      {-5, 0, 1, 2}, {-5, 1, 1, 1}};
  int cases = 0, kept = 0, finals = 0;
  for (int u : {0, 1})
    for (auto c : starts)
      for (int a = 1; a <= 3; ++a)
        for (int b = a; b <= 3; ++b) {
          ++cases;
          bool v = checked(c, u, a, b);
          assert(v == ((c == starts[0] && a == 3 && b == 3) ||
                       (c == starts[2] && a == 2 && b == 3)));
          if (!v)
            continue;
          ++kept;
          for (int d = 1; d <= 3; ++d) {
            ++finals;
            bool last = checked(c, u, a, b, d);
            assert(!last);
          }
        }
  printf("%d %d %d %lld\n", cases, kept, finals, calls);
}

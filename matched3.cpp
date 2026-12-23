// Three opposite pairs at four centers. Assertions required.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
using namespace std;
using State = array<int, 6>;
using Scores = array<int, 4>;
using Key = __uint128_t;
static Key cache[1 << 22];
static long long calls;

// A row is numbered by its score plus four, then its column mask.
bool win(Scores s, State rows, int stubs, bool red) {
  Key k = 16 + stubs;
  for (int x : s) {
    assert(-16 <= x && x < 16);
    k = k * 32 + x + 16;
  }
  for (int x : rows)
    k = k * 256 + x;
  k = 2 * k + red;
  uint64_t hash = (uint64_t(k) ^ uint64_t(k >> 64)) * 11400714819323198485ull;
  Key &cell = cache[hash >> 42];
  if (cell / 2 == k)
    return cell & 1;
  ++calls;
  bool available = false, result = red;
  for (int t = 0; t <= 6; ++t) {
    int i = red ? 5 - t : t;
    if (t != 6 && i && rows[i] == rows[i - 1])
      continue;
    int moves = t == 6 ? stubs : rows[i] % 16;
    for (int j = 0; j < 4; ++j)
      if (moves >> j & 1) {
        available = true;
        Scores a = s;
        State b = rows;
        int delta = red ? 1 : -1, f = stubs;
        a[j] += delta;
        if (t == 6)
          f ^= 1 << j;
        else {
          b[i] += 16 * delta - (1 << j);
          sort(b.begin(), b.end());
        }
        if (win(a, b, f, !red) != red) {
          cell = 2 * k + !red;
          return !red;
        }
      }
  }
  if (!available) {
    int lowRow = rows.front() / 16 - 4, highRow = rows.back() / 16 - 4;
    int low = min(lowRow, *min_element(s.begin(), s.end()));
    int high = max(highRow, *max_element(s.begin(), s.end()));
    result = low <= -2 && low + high <= -2 &&
             (low <= -4 || (lowRow == 0 && highRow == 0));
  }
  cell = 2 * k + result;
  return result;
}

int main() {
  for (int i = 1; i <= 4; ++i) {
    State rows{};
    for (int j = 0; j < 3; ++j) {
      int mask = 15 ^ (1 << (i <= 3 ? i : j + 1));
      rows[2 * j] = 3 * 16 + mask;
      rows[2 * j + 1] = 5 * 16 + mask;
    }
    sort(rows.begin(), rows.end());
    bool strict = win({-4, 0, 1, 1}, rows, 12, true);
    printf("%d %d %lld\n", i, strict, calls);
    assert(!strict);
  }
}

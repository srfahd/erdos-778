// Crossing lemma in fourblocks.md. C++17, no external dependencies.
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>

using Row = std::array<int, 4>;
constexpr Row rows[] = {
    {0, 0, 0, 0}, {-1, 0, 0, 1}, {-2, -1, 1, 2}, {-2, 0, 0, 2}, {-1, -1, 0, 2}};

bool good(const Row &r, int a) { return r[0] + a >= 1 || r[1] + a >= 2; }

struct Result {
  int gain;
  bool valid, strong;
};

Result next(const Row &old, Row after) {
  int nominated = after[3];
  std::sort(after.begin(), after.end());
  int a = good(old, old[3]) ? nominated : after[3];
  return {a - old[3], after[0] + a >= 0 && (!a || after[1] + a >= 1),
          good(after, a)};
}

Row x, y;
int gap;
bool terminal(int red) {
  Row p = x, q = y;
  for (int i = 0; i < 4; ++i) {
    p[i] -= 2;
    q[i] -= 2;
  }
  for (int i = 0; i < 16; ++i)
    if (red & (1 << i)) {
      ++p[i / 4];
      ++q[i % 4];
    }
  Result a = next(x, p), b = next(y, q);
  if (!a.valid || !b.valid || a.gain < 0 || b.gain < 0 ||
      a.gain + b.gain < (x[3] == 0 ? 2 : 1))
    return false;
  int rise = std::max(a.gain, b.gain - gap);
  bool keep = good(x, x[3]) || (gap == 0 && good(y, y[3]));
  if (x[3] + rise >= 2 && (rise > 0 || keep))
    return (a.gain == rise && a.strong) || (b.gain - gap == rise && b.strong);
  return true;
}

constexpr int size3 = 43046721; // 3^16
unsigned char memo[size3];
int power[16];
long long states;

bool solve(int red, int blue, int key, bool alice) {
  if ((red | blue) == 65535)
    return terminal(red);
  if (memo[key])
    return memo[key] == 2;
  ++states;
  for (int i = 15; i >= 0; --i) {
    int move = 1 << i;
    if ((red | blue) & move)
      continue;
    bool value = alice ? solve(red | move, blue, key + power[i], false)
                       : solve(red, blue | move, key + 2 * power[i], true);
    if (value == alice) {
      memo[key] = 1 + alice;
      return alice;
    }
  }
  memo[key] = 2 - alice;
  return !alice;
}

int main() {
  power[0] = 1;
  for (int i = 1; i < 16; ++i)
    power[i] = 3 * power[i - 1];
  int cases = 0;
  for (Row p : rows)
    for (Row q : rows) {
      x = p;
      y = q;
      if (x[3] < y[3])
        continue;
      int low = x[3] - y[3], high = x[3] == 2 ? 3 : low;
      for (gap = low; gap <= high; ++gap) {
        std::memset(memo, 0, sizeof memo);
        if (!solve(0, 0, 0, true))
          return 1;
        ++cases;
      }
    }
  std::printf("verified %d %lld\n", cases, states);
}

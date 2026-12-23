// Extra crossings in latefour.md.
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>

using Row = std::array<int, 4>;
Row x, y;
unsigned char memo[43046721];
int power[16];
long long states;

bool lead;
bool test(int red) {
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
  for (int s : q)
    if (s < -1 || s > 2)
      return false;
  if (lead) {
    int a = p[3];
    std::sort(p.begin(), p.end());
    return a >= 2 && p[0] + a >= 0 && (p[0] + a >= 1 || p[1] + a >= 2);
  }
  return *std::min_element(p.begin(), p.end()) >= -2;
}

bool local(int red, int blue, int key, bool alice) {
  if ((red | blue) == 65535)
    return test(red);
  if (memo[key])
    return memo[key] == 2;
  ++states;
  for (int i = 15; i >= 0; --i) {
    int move = 1 << i;
    if ((red | blue) & move)
      continue;
    bool value = alice ? local(red | move, blue, key + power[i], false)
                       : local(red, blue | move, key + 2 * power[i], true);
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
  lead = true;
  y = {0, 0, 0, 0};
  constexpr Row leaders[] = {{-2, 0, 0, 2}, {-1, -1, 0, 2}};
  for (Row p : leaders) {
    x = p;
    std::memset(memo, 0, sizeof memo);
    if (!local(0, 0, 0, true))
      return 1;
  }
  lead = false;
  x = {-2, -1, 0, 0};
  constexpr Row options[] = {
      {0, 0, 0, 0}, {-1, 0, 0, 1}, {-1, -1, 0, 2}, {-1, -1, 1, 1}};
  for (Row q : options) {
    y = q;
    std::memset(memo, 0, sizeof memo);
    if (!local(0, 0, 0, true))
      return 1;
  }
  std::printf("verified 6 %lld\n", states);
}

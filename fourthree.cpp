// Final two local tests in fourblocks.md.
#include <cstdio>
#include <cstring>

unsigned char memo[531441]; // 3^12
int power[12];
long long states;

bool terminal(int red, bool high) {
  int row[4] = {}, col[3] = {};
  for (int i = 0; i < 12; ++i)
    if (red & (1 << i)) {
      ++row[i / 3];
      ++col[i % 3];
    }
  for (int i = 0; i < 3; ++i)
    if (row[i] < 1 || col[i] < 1)
      return false;
  return high ? row[3] >= 2 : col[0] >= 2 && col[1] >= 2;
}

bool solve(int red, int blue, int key, bool alice, bool high) {
  if ((red | blue) == 4095)
    return terminal(red, high);
  if (memo[key])
    return memo[key] == 2;
  ++states;
  for (int i = 11; i >= 0; --i) {
    int move = 1 << i;
    if ((red | blue) & move)
      continue;
    bool value = alice
                     ? solve(red | move, blue, key + power[i], false, high)
                     : solve(red, blue | move, key + 2 * power[i], true, high);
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
  for (int i = 1; i < 12; ++i)
    power[i] = 3 * power[i - 1];
  if (!solve(0, 0, 0, true, true))
    return 1;
  std::memset(memo, 0, sizeof memo);
  if (!solve(0, 0, 0, true, false))
    return 1;
  std::printf("verified 2 %lld\n", states);
}

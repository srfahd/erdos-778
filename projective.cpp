// All reduced boards on at most five retained vertices.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <vector>

using namespace std;
using Scores = array<int, 5>;
static bool twins[5][5];
static int n, g, d[5], masks[16], power[17], stamp, goal;
static int table[1 << 16];
static vector<int> seen, choices;
static Scores delta[1 << 16], s;
static long long counts[6];

// Ternary states have digit zero for free, one for red, two for blue.
bool search(int remaining, int blue, int key, bool turn) {
  if (!remaining)
    return table[blue] & goal;
  if (abs(seen[key]) == stamp)
    return seen[key] > 0;
  bool value = !turn;
  for (int q = remaining; q; q &= q - 1) {
    int bit = q & -q;
    if (search(remaining ^ bit, turn ? blue | bit : blue,
               key + (turn + 1) * power[__builtin_ctz(bit)], !turn) == turn) {
      value = turn;
      break;
    }
  }
  seen[key] = value ? stamp : -stamp;
  return value;
}

bool win(int target, bool first) {
  ++stamp;
  goal = target;
  return search((1 << g) - 1, 0, 0, first);
}

void test(int v = 0, int sum = 0) {
  if (v < n) {
    for (int x = -d[v]; x < d[v]; x += 2)
      if (x != 0 || d[v] > 2) {
        s[v] = x;
        test(v + 1, sum + x);
      }
    return;
  }
  if (sum < -2)
    return;
  for (int i = 1; i < n; ++i)
    for (int j = 0; j < i; ++j)
      if (twins[i][j] && s[i] < s[j])
        return;
  ++counts[1];

  // Check Hall only on the ordinary edges induced by the retained set.
  bool fail = false;
  for (int a = 1; a < (1 << n) && !fail; ++a) {
    int slack = 0;
    for (int i = 0; i < n; ++i)
      if ((a >> i) & 1)
        slack += s[i] + 2;
    for (int i = 0; i < g; ++i)
      if (__builtin_popcount(masks[i]) == 2 && !(masks[i] & ~a))
        --slack;
    if (slack < 0)
      fail = true;
  }
  if (!fail)
    return;
  ++counts[2];

  int reds = 0, blues = 0;
  for (int b : choices) {
    int lo = 30, hi = -30, total = 0;
    for (int i = 0; i < n; ++i) {
      int x = s[i] + delta[b][i];
      lo = min(lo, x);
      hi = max(hi, x);
      total += x;
    }
    bool heavy = lo <= -4 && lo + hi <= -2;
    bool light = hi <= 0 && total >= -2;
    if (light) {
      reds |= ((1 << g) - 1) ^ b;
      blues |= b;
    }
    table[b] = heavy ? 3 : light;
  }
  if (reds != (1 << g) - 1 || blues != (1 << g) - 1)
    return;
  ++counts[3];
  if (!win(1, false))
    return;
  ++counts[4];
  if (win(2, true))
    return;
  ++counts[5];
  assert(false);
}

// Bit m-1 records a move on the nonempty vertex mask m.
void board(int bits) {
  g = 0;
  fill(d, d + n, 0);
  for (int m = 1; m < (1 << n); ++m)
    if (__builtin_popcount(m) <= 2 && ((bits >> (m - 1)) & 1)) {
      masks[g++] = m;
      for (int i = 0; i < n; ++i)
        d[i] += (m >> i) & 1;
    }
  if (*min_element(d, d + n) < 2)
    return;
  if (g % 2)
    masks[g++] = 0;
  assert(g <= 16);

  int p[5];
  for (int i = 0; i < n; ++i)
    p[i] = i;
  while (next_permutation(p, p + n)) {
    int alt = 0;
    for (int j = 0; j < g; ++j)
      if (masks[j]) {
        int m = 0;
        for (int i = 0; i < n; ++i)
          if ((masks[j] >> i) & 1)
            m |= 1 << p[i];
        alt |= 1 << (m - 1);
      }
    if (alt < bits)
      return;
  }
  for (int i = 1; i < n; ++i)
    for (int j = 0; j < i; ++j) {
      twins[i][j] = true;
      for (int k = -1; k < n; ++k)
        if (k != i && k != j) {
          int v = k < 0 ? 0 : 1 << k;
          int first = (1 << i) | v, second = (1 << j) | v;
          if (((bits >> (first - 1)) & 1) != ((bits >> (second - 1)) & 1))
            twins[i][j] = false;
        }
    }
  ++counts[0];

  choices.clear();
  for (int b = 0; b < (1 << g); ++b)
    if (2 * __builtin_popcount(b) == g) {
      choices.push_back(b);
      for (int i = 0; i < n; ++i) {
        delta[b][i] = 0;
        for (int j = 0; j < g; ++j)
          if ((masks[j] >> i) & 1)
            delta[b][i] += ((b >> j) & 1) ? -1 : 1;
      }
    }
  test();
}

int main() {
  power[0] = 1;
  for (int i = 1; i <= 16; ++i)
    power[i] = 3 * power[i - 1];
  seen.resize(power[16]);
  for (n = 1; n <= 5; ++n) {
    int all = 0;
    for (int m = 1; m < (1 << n); ++m)
      if (__builtin_popcount(m) <= 2)
        all |= 1 << (m - 1);
    fill(counts, counts + 6, 0);
    for (int bits = all; bits; bits = (bits - 1) & all)
      board(bits);
    printf("%d", n);
    for (long long c : counts)
      printf(" %lld", c);
    puts("");
  }
}

#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
constexpr int MAX = 16;

int n, g, ends[MAX][2], cap[MAX], deg[MAX], table[1 << MAX];
vector<int> sub;
long long strictSecond = 0, exceptions = 0;
int pw[MAX];
int timeid = 0;
vector<int> hit;
bool win(int blue, int rem, int st, int goal, bool toBlue) {
  if (!rem)
    return table[blue] & goal;
  if (abs(hit[st]) == timeid)
    return hit[st] > 0;
  bool value = !toBlue;
  for (int q = rem; q; q &= q - 1) {
    int w = q & -q;
    int i = __builtin_ctz(w);
    if (win(blue + (toBlue ? w : 0), rem - w, st + (1 + toBlue) * pw[i], goal,
            !toBlue) == toBlue) {
      value = toBlue;
      break;
    }
  }
  hit[st] = value ? timeid : -timeid;
  return value;
}
bool won(int goal, bool first) {
  if (++timeid >= 1000000000) {
    fill(hit.begin(), hit.end(), 0);
    timeid = 1;
  }
  return win(0, (1 << g) - 1, 0, goal, first);
}

int u[1 << MAX][MAX];
// Two vertices on one side, all other active vertices on the other.
// The last vertex in this function is the dummy isolate.
bool twoCenters() {
  int r = g / 2;
  if (n != r + 3 || cap[n - 1] != 0)
    return false;
  for (int i = 0; i < n - 1; i++)
    for (int j = i + 1; j < n - 1; j++) {
      if (deg[i] != r || deg[j] != r)
        continue;
      if (min(cap[i], cap[j]) != (r - 1) / 2 || max(cap[i], cap[j]) != r / 2)
        continue;
      bool good = true;
      for (int x = 0; x < n - 1; x++)
        if (x != i && x != j && (deg[x] != 2 || cap[x] != 1))
          good = false;
      for (int k = 0; k < g; k++) {
        int cnt = 0;
        for (int x : ends[k])
          cnt += x == i || x == j;
        if (cnt != 1)
          good = false;
      }
      if (good)
        return true;
    }
  return false;
}
void test() {
  int sum = 0;
  for (int i = 0; i < n; i++)
    sum += cap[i];
  assert(sum == g - 1);
  for (int w : sub) {
    int mn = 0, mx = 0;
    for (int i = 0; i < n; i++) {
      int x = cap[i] - u[w][i];
      mn = min(mn, x);
      mx = max(mx, x);
    }
    bool strict = mx + mn < 0;
    table[w] = strict + 2 * (strict && mn <= -2);
  }
  if (!won(1, false))
    return;
  ++strictSecond;
  if (won(2, true))
    return;
  ++exceptions;
  assert(twoCenters());
}
long long graphs, capacities, cycles;
int fct[MAX], anyblue[100000], anyred[100000];
int deg0[MAX], left0[MAX], adj[MAX][MAX];
void scanGraph() {
  graphs++;
  // Use mixed radix d_i on the nonisolated vertices and radix 2 at the dummy.
  int product = 1;
  for (int i = 0; i < n; ++i) {
    fct[i] = product;
    product *= deg0[i];
  }
  fct[n] = product;
  assert(product * 2 <= 100000);
  fill(anyblue, anyblue + 2 * product, 0);
  fill(anyred, anyred + 2 * product, 0);
  vector<int> fam;
  for (int w : sub) {
    fill(u[w], u[w] + n + 1, 0);
    for (int j = 0; j < g; j++)
      if (w >> j & 1)
        for (int x : ends[j])
          u[w][x]++;
    int id = 0, forced = -1;
    for (int i = 0; i < n; ++i) {
      id += fct[i] * u[w][i];
      if (u[w][i] == deg0[i]) {
        if (forced >= 0) {
          forced = -2;
          break;
        }
        forced = i;
      }
    }
    if (forced == -2)
      continue;
    for (int i = 0; i <= n; ++i) {
      if (i < n && !u[w][i])
        continue;
      if (forced != -1 && i != forced)
        continue;
      int a = i == n ? id + fct[n] : id - fct[i];
      assert(0 <= a && a < 2 * product);
      if (!anyblue[a])
        fam.push_back(a);
      anyblue[a] |= w;
      anyred[a] |= ((1 << g) - 1) ^ w;
    }
  }
  capacities += fam.size();
  for (int a : fam)
    if (anyblue[a] == (1 << g) - 1 && anyred[a] == (1 << g) - 1) {
      cycles++;
      int t = a;
      for (int i = 0; i < n; ++i) {
        cap[i] = t % deg0[i];
        t /= deg0[i];
      }
      cap[n] = -t;
      ++n;
      test();
      --n;
    }
}
// Fill the upper triangle in row order, breaking ties by earlier columns.
void links(int i, int j, int k) {
  if (i == n) {
    assert(k == g);
    scanGraph();
    return;
  }
  if (left0[i] > n - j)
    return;
  if (j == n) {
    if (!left0[i])
      links(i + 1, i + 2, k);
    return;
  }
  bool refuse = false;
  if (j > i + 1 && deg0[j - 1] == deg0[j] && !adj[i][j - 1]) {
    refuse = true;
    for (int r = 0; r < i; ++r)
      if (adj[r][j - 1] != adj[r][j]) {
        refuse = false;
        break;
      }
  }
  if (!refuse && left0[i] && left0[j]) {
    --left0[i];
    --left0[j];
    adj[i][j] = 1;
    ends[k][0] = i;
    ends[k][1] = j;
    links(i, j + 1, k + 1);
    ++left0[i];
    ++left0[j];
    adj[i][j] = 0;
  }
  if (left0[j] < n - i - 1)
    links(i, j + 1, k);
}
void parts(int i, int rem, int top) {
  if (i == n) {
    if (rem == 0) {
      copy(deg0, deg0 + n, left0);
      copy(deg0, deg0 + n, deg);
      deg[n] = 0;
      links(0, 1, 0);
    }
    return;
  }
  for (int d = min(top, rem - (n - i - 1)); d * (n - i) >= rem; --d) {
    deg0[i] = d;
    parts(i + 1, rem - d, d);
  }
}
int main(int argc, char **argv) {
  assert(argc == 2);
  g = atoi(argv[1]);
  assert(g >= 2 && g <= 14 && g % 2 == 0);
  pw[0] = 1;
  for (int i = 1; i <= g; i++)
    pw[i] = 3 * pw[i - 1];
  hit.resize(pw[g]);
  for (int w = 0; w < 1 << g; w++)
    if (__builtin_popcount(w) == g / 2)
      sub.push_back(w);
  for (n = 2; n <= g + 1; ++n) {
    parts(0, 2 * g, n - 1);
    printf("n%d g%d graphs %lld feasible %lld both %lld strict %lld exceptions "
           "%lld\n",
           n, g, graphs, capacities, cycles, strictSecond, exceptions);
    fflush(stdout);
  }
}

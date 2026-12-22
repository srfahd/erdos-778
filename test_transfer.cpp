// Check the exterior decomposition of K14. Compile with assertions enabled.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <utility>
constexpr int n = 14;
using namespace std;
struct Edge {
  int a, b;
  Edge(int x, int y) : a(min(x, y)), b(max(x, y)) { assert(x != y); }
  Edge() : a(-1), b(-1) {}
  int incidence(int y) const { return int(a == y || b == y); }
  bool has(int x, int y) const {
    return (a == x && b == y) || (b == x && a == y);
  }
};
long long cases[4] = {};
void test(int u, int x, int v, int b, int c, int type) {
  // Vertices grouped in classes 0,1 and ten singletons.
  int m = (type == 2 ? c : b), z = (type == 2 ? b : (type == 3 ? c : -1));
  int part[n], numcore = 0;
  for (int j = 0; j < n; ++j)
    part[j] = (j == u || j == v) ? 0 : ((j == x || j == m) ? 1 : 2 + numcore++);
  assert(numcore == 10);
  Edge fixed[4] = {{u, x},
                   {u, v},
                   type == 1 ? Edge(v, x)
                             : (type == 2 ? Edge(x, b) : Edge(b, c)),
                   Edge(x, m)};
  pair<Edge, Edge> p[21];
  int np = 0;
  for (int j = 0; j < n; ++j)
    if (j != x && part[j] != 0)
      p[np++] = {{u, j}, {v, j}};
  if (type == 2)
    p[np++] = {{v, x}, {c, b}};
  if (type == 3)
    p[np++] = {{v, x}, {x, c}};
  for (int j = 0; j < n; ++j)
    if (part[j] >= 2 && j != z)
      p[np++] = {{x, j}, {m, j}};
  assert(np == 21);
  bool covered[n][n] = {};
  auto check = [&](Edge e) {
    assert(!covered[e.a][e.b]);
    covered[e.a][e.b] = 1;
  };
  for (auto e : fixed)
    check(e);
  for (auto [e, f] : p) {
    check(e);
    check(f);
  }
  for (int j = 0; j < n; ++j)
    for (int k = j + 1; k < n; ++k)
      assert(covered[j][k] == (part[j] < 2 || part[k] < 2));
  // Signed external score in each class, summed over all class members.
  int base[n] = {}, radius[n] = {};
  for (int i = 0; i < 4; i++) {
    Edge e = fixed[i];
    int s = 1 - 2 * (i % 2);
    base[part[e.a]] += s;
    base[part[e.b]] += s;
  }
  for (auto [e, f] : p) {
    int q[n] = {};
    q[part[e.a]]++;
    q[part[e.b]]++;
    q[part[f.a]]--;
    q[part[f.b]]--;
    for (int t = 0; t < 12; t++)
      radius[t] += abs(q[t]);
  }
  for (int i = 0; i < n; ++i) {
    int t = part[i];
    assert(base[t] + radius[t] <= 2 * (i == z));
    if (t >= 2 && i != z)
      assert(base[t] == 0 && radius[t] == 0);
    if (i == z)
      assert(base[t] == 1 && radius[t] == 1);
  }
  cases[type]++;
}
int main() {
  int first = 0, second = 0;
  for (int u = 0; u < n; ++u)
    for (int x = 0; x < n; ++x)
      if (u != x)
        for (int v = 0; v < n; ++v)
          if (v != u && v != x) {
            ++first;
            bool covered[n][n] = {};
            for (int b = 0; b < n; ++b)
              if (b != x && b != u && b != v) {
                test(u, x, v, b, -1, 1);
                covered[v][x] = covered[x][v] = 1;
                for (int c = 0; c < n; ++c)
                  if (c != b && c != x && c != u && c != v) {
                    test(u, x, v, b, c, 2);
                    covered[x][b] = covered[b][x] = 1;
                    test(u, x, v, b, c, 3);
                    covered[b][c] = covered[c][b] = 1;
                  }
              }
            int cnt = 0;
            for (int j = 0; j < n; ++j)
              for (int k = j + 1; k < n; ++k) {
                bool in = (j != u && j != v && k != u && k != v) ||
                          Edge(j, k).has(x, v);
                assert(covered[j][k] == in);
                cnt += in;
              }
            assert(cnt == 67);
            second += cnt;
          }
  printf(
      "Ordered starts %d, red cases %d, rows %lld/%lld/%lld; %lld "
      "decompositions with exact extrema over all 2^21 pair colorings each.\n",
      first, second, cases[1], cases[2], cases[3],
      cases[1] + cases[2] + cases[3]);
}

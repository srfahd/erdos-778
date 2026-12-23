// Joint minimax for the final three positions. See lastgate.md.
#define THREEGATE_LIBRARY
#include "threegate.cpp"

int main() {
  int t, x, y, n;
  while (std::cin >> t >> x >> y >> n) {
    // 0 = T, 1 = X, 2 = Y, 3 = immediately before the blue px in X.
    assert(t >= 0 && t <= 3 && n % 2 && x != y);
    assert(x >= 0 && y >= 0 && x < n && y < n && n + 3 <= 16);
    Board g;
    const int exterior[][3] = {{2, 0, -2}, {1, 0, -1}, {2, 1, -3}, {1, 1, -1}};
    g.d.assign(exterior[t], exterior[t] + 3);
    g.moves = {{0, 1}, {0, 2}};
    for (int i = 0; i < n; ++i) {
      int d;
      std::cin >> d;
      if (i == x)
        g.row(d + 1 + (t == 3), t == 2 ? 6 : t == 3 ? 2 : 0);
      else if (i == y)
        g.row(d + 1, t == 1 || t == 3 ? 5 : 0);
      else
        g.row(d, 1);
    }
    int r;
    std::cin >> r;
    for (int j = 0; j < r; ++j) {
      int a, b;
      std::cin >> a >> b;
      assert(a >= 0 && a < n && b >= 0 && b < n && a != b);
      g.moves.emplace_back(a + 3, b + 3);
    }
    assert(std::cin && g.moves.size() % 2 == unsigned(t != 3));
    g.starter = t == 3 ? -1 : 1;
    bool pass = certificate(g);
    if (!pass) {
      g.limit = 13;
      pass = certificate(g);
    }
    if (!pass && g.moves.size() <= 15)
      pass = g.test(false);
    std::cout << pass << '\n';
  }
}

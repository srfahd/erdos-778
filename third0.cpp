// The remaining star centered at 0, excluding k = 06.
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main

long long exits[10], pairs[10];
struct Game {
  int d[12] = {-1, -1, -1, -1, -1, -1, 0, 1, 1, 1, 1, 1};
  bool used[13][13] = {};
  Game() {
    for (int t = 0; t < 12; t++)
      if (t != 6)
        used[12][t] = used[t][12] = true;
  }
  void play(int i, int j, int sign) {
    assert(i >= 0 && j >= 0 && i < 13 && j < 13 && i != j && !used[i][j]);
    used[i][j] = used[j][i] = true;
    if (i < 12)
      d[i] += sign;
    if (j < 12)
      d[j] += sign;
  }
  bool finish(int x, int y, int v) const {
    // All singleton crossings to the pair are charged at the survivor.
    assert(x != y && x != v && y != v);
    int no[12], n = 0, cost[12] = {}, single = (used[x][12] != used[y][12]);
    for (int i = 0; i < 12; i++)
      if (i != x && i != y) {
        cost[i] = d[i] + (used[x][i] != used[y][i]);
        single += cost[i] - d[i];
        if (i != v)
          no[n++] = i;
      }
    if (d[x] + d[y] + 2 * !used[x][y] + single % 2 > (v < 0 ? -6 : 0))
      return false;
    if (v >= 0) {
      int spokes = !used[v][12];
      for (int t = 0; t < n; t++)
        if (!used[v][no[t]]) {
          ++spokes;
          ++cost[no[t]];
        }
      if (cost[v] + spokes % 2 > -4)
        return false;
    }
    Board b(n);
    for (int t = 0; t < n; t++) {
      b.s[t] = 4 - cost[no[t]];
      for (int h = 0; h < t; h++)
        if (!used[no[t]][no[h]])
          b.flip(t, h);
    }
    for (int t = 0; t < n; t++)
      assert(b.single(t) == !used[no[t]][12]);
    return b.fixed();
  }
  bool choose(int depth) const {
    for (int i = 0; i <= 6; i++)
      for (int j = i + 1; j <= 6; j++)
        if (!used[i][j] && d[i] + d[j] <= -4) {
          Game g = *this;
          g.play(i, j, -1);
          if (g.finish(i, j, -1)) {
            ++pairs[depth];
            return true;
          }
        }
    for (int v = 0; v <= 6; v++)
      if (d[v] <= -3)
        for (int w : {7, 8, 2, 3, 4, 5, 6, 9, 10, 11, 0, 1})
          if (v != w && !used[v][w]) {
            Game g = *this;
            g.play(v, w, -1);
            for (int i = 0; i < 12; i++)
              if (i != v)
                for (int j = i + 1; j < 12; j++)
                  if (j != v && g.finish(i, j, v))
                    return true;
          }
    return false;
  }
  void stage(int fresh, int depth, int u, int v, int x, bool hot) const {
    assert(depth >= 1 && depth <= 9);
    for (int j = 1; j <= 12; j++)
      for (int i = 0; i < j; i++)
        if (!used[i][j]) {
          if (j < 12 && j > fresh && !(i == fresh && j == fresh + 1))
            continue;
          Game g = *this;
          g.play(i, j, 1);
          int r = max(fresh, j == 12 ? 0 : j + 1);
          if (depth == 1 && i == 0) {
            g.play(2, 6, -1);
            g.stage(r, 2, u, j, -1, false);
          } else if (depth == 2 && (i == 2 || j == 2)) {
            int w = i + j - 2;
            if (w >= 7 && (w == 7 || w == u || w == v)) {
              g.play(6, w, -1);
              g.stage(r, 3, u, v, w, false);
            } else {
              g.play(w == 1 ? 3 : 1, 6, -1);
              g.stage(r, 4, u, v, w, false);
            }
          } else if (depth == 3 && (i == 6 || j == 6)) {
            int w = i + j - 6;
            g.play(w == 1 ? 3 : 1, 6, -1);
            bool special =
                (w == 7 && x == 8 && min(u, v) == 7 && max(u, v) == 8);
            g.stage(r, 5, u, v, x, special);
          } else if (hot && (i == 7 || j == 7)) {
            int w = i + j - 7, q = 0;
            if (depth == 5 && w == 8)
              q = 3;
            else
              while (q < 12 && (q == 7 || g.used[7][q]))
                ++q;
            assert(q < 12);
            g.play(7, q, -1);
            g.stage(max(r, q + 1), depth + 1, u, v, x, true);
          } else {
            ++exits[depth];
            assert(g.choose(depth));
          }
        }
  }
};
int main() {
  Game g;
  g.play(5, 7, 1);
  g.play(0, 1, -1);
  g.play(1, 3, 1);
  g.play(0, 2, -1);
  g.play(0, 4, 1);
  g.play(0, 3, -1);
  for (int u : {5, 7, 8}) {
    Game h = g;
    h.play(0, u, 1);
    h.play(0, 6, -1);
    h.stage(max(8, u + 1), 1, u, -1, -1, false);
    printf("through %d %lld %lld\n", u, fixedResponses, fixedMisses);
    fflush(stdout);
  }
  for (int d = 1; d <= 9; d++)
    printf("%d %lld %lld\n", d, exits[d], pairs[d]);
  printf("%lld replies %lld misses\n", fixedResponses, fixedMisses);
}

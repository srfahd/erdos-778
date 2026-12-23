// The remaining star centered at leaf 7.
#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main

int exits[5], pairs[5], histories[5];
struct Game {
  int d[12] = {-1, -1, -1, -1, -1, -1, 1, 1, 1, 1, 1, 1};
  bool used[12][12] = {};
  void play(int i, int j, int sign) {
    assert(i >= 0 && j >= 0 && i < 12 && j < 12 && i != j && !used[i][j]);
    used[i][j] = used[j][i] = true;
    d[i] += sign;
    d[j] += sign;
  }
  bool finish(int x, int y, int v) const {
    // All singleton crossings to the pair are charged at the survivor.
    assert(x != y && x != v && y != v);
    int no[12], n = 0, cost[12] = {}, single = 0;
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
      int spokes = 0;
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
      assert(!b.single(t));
    return b.fixed();
  }
  bool choose(int depth) const {
    for (int v : {0, 3, 2, 4, 1, 5})
      if (d[v] <= -3)
        for (int w : {8, 9, 10, 11, 6, 5, 4, 3, 2, 1, 0})
          if (v != w && !used[v][w]) {
            Game g = *this;
            g.play(v, w, -1);
            for (int i = 0; i < 12; i++)
              if (i != v)
                for (int j = i + 1; j < 12; j++)
                  if (j != v && g.finish(i, j, v))
                    return true;
          }
    for (int i = 0; i < 6; i++)
      for (int j = i + 1; j < 6; j++)
        if (!used[i][j] && d[i] + d[j] <= -4) {
          Game g = *this;
          g.play(i, j, -1);
          if (g.finish(i, j, -1)) {
            ++pairs[depth];
            return true;
          }
        }
    return false;
  }
  void stage(int depth) const {
    assert(d[7] == 4);
    ++histories[depth];
    for (int i = 0; i < 12; i++)
      for (int j = i + 1; j < 12; j++)
        if (!used[i][j]) {
          Game g = *this;
          g.play(i, j, 1);
          if (i == 7 || j == 7) {
            assert(depth < 4 && g.d[7] == 5);
            for (int x : {3, 2, 4, 6, 8, 9, 10, 11})
              if (!g.used[7][x]) {
                g.play(7, x, -1);
                break;
              }
            g.stage(depth + 1);
          } else if (depth) {
            ++exits[depth];
            if (!g.choose(depth)) {
              fprintf(stderr, "failure %d %d %d\n", depth, i, j);
              abort();
            }
          }
        }
  }
};
int main() {
  Game g;
  g.play(5, 7, 1);
  g.play(0, 1, -1);
  g.play(1, 7, 1);
  g.play(0, 2, -1);
  g.play(0, 7, 1);
  g.play(0, 3, -1);
  g.stage(0);
  for (int d = 1; d <= 4; d++)
    printf("%d %d %d %d\n", d, histories[d], exits[d], pairs[d]);
  printf("%lld replies %lld misses\n", fixedResponses, fixedMisses);
}

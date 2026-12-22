// In positions A and B the two blue moves 18 and 28, in either
// order, work around any red edge outside that pair of moves.
#define main unused_joint
#include "make_joint.cpp"
#undef main
#include <cassert>
#include <sstream>

#define main unused_slack
#define Key SlackKey
#define Hash SlackHash
#include "replay15.cpp"
#undef Hash
#undef Key
#undef main
int main() {
  const string prefix[]{"34 56 05 06 67 68 69 26 16", "34 56 57 68 69 26 16"};
  for (int row = 0; row < 2; row++) {
    Q h;
    h.act = 1023;
    for (int i = 0; i < 10; i++) {
      h.g[i] = i < 3 ? 1016 : 1023 ^ (1u << i);
      h.D[i] = 3 - (i == 2);
    }
    int t = 0;
    istringstream moves(prefix[row]);
    string e;
    while (moves >> e) {
      int i = e[0] - '0', j = e[1] - '0';
      assert(h.g[i] >> j & 1);
      h.move(i, j, t++ % 2);
    }
    assert(t % 2 == 1);
    // A red move distinct from both blue moves can be applied last
    // when computing the resulting demands and graph.
    assert(h.g[8] >> 1 & 1);
    assert(h.g[8] >> 2 & 1);
    h.move(1, 8, 1);
    h.move(2, 8, 1);
    int covered = 0;
    EACH(i, 1023) EACH(j, h.g[i] & ((1u << i) - 1)) {
      Q z = h;
      z.move(i, j, 0);
      assert(z.merge(2, 8).win());
      Board b(10);
      b.s[0] = b.s[1] = 2;
      for (int u = 3; u < 10; u++)
        for (int v = 0; v < u; v++)
          b.flip(u, v);
      istringstream again(prefix[row]);
      int k = 0;
      while (again >> e)
        b.play(e[0] - '0', e[1] - '0', k++ % 2 ? -1 : 1);
      b.play(8, 1, -1);
      b.play(i, j, 1);
      b.play(8, 2, -1);
      for (int u = 0; u < 10; u++)
        b.s[u] = 3 - b.s[u];
      b.s[2] += b.s[8] - 10;
      for (int v = 0; v < 10; v++)
        if (b.a[8] >> v & 1)
          b.flip(2, v);
      b.forget(8);
      assert(b.fixed());
      ++covered;
    }
    assert(covered == 31 + 2 * row);
    printf("%c: %d red edges, blue target pair 2 and 8\n", 'A' + row, covered);
  }
}

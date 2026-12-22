#define main star_cases_main
#include "star_cases.cpp"
#undef main

// Fourth-round departure, with first red different from uv and vy.
// Vertex 0 is the center, 1..4 the red neighbors, 5 = y.
// Vertices 6,7,8 have free spokes. The single at y represents vy.
constexpr int Y = 5;
Q board() {
  Q h;
  h.act = h.mask = 511;
  for (int i = 0; i <= 8; ++i) {
    h.g[i] = h.act ^ (1u << i);
    if (i > 0 && i < 6)
      h.g[i] ^= 1;
    if (i == 0)
      h.g[i] = h.act ^ ((1u << 6) - 1);
    if (i == Y)
      h.st[i] = 1;
    int d[] = {3, 1, 1, 1, 1, -2, 0, 0, 0};
    int n = pc(h.g[i]) + h.st[i] + d[i] - 4;
    if (n % 2)
      abort();
    h.D[i] = n / 2;
  }
  return h;
}

// Alice plays yz, z different from v. Bob plays yv. If Alice plays uv
// next, reply on a spoke. Otherwise play uv, and cap all nine at four.
bool incident(int z) {
  constexpr int y = Y;
  Q h = board();
  h.move(y, z, 0);
  h.move(y, y, 1);
  EACH(i, h.act)
  EACH(j, h.g[i] & ((1u << i) - 1)) {
    C q = h;
    q.move(i, j, 0);
    if (!q.win()) {
      printf("Failed cap %d %u %u\n", z, i, j);
      return false;
    }
  }
  // Alice took uv. The removed sum is -2 and gives the extra
  // option of capping all surviving scores at two.
  EACH(j, h.g[0]) {
    Q q = h;
    q.move(0, j, 1);
    if (q.solve())
      return true;
  }
  return false;
}

// Any other first red, excluding uv. Play yv and reserve uv with yz.
// Require three further blue edges at y, and the usual caps elsewhere.
bool disjoint() {
  constexpr int y = Y;
  Q h = board();
  EACH(i, h.act & ~(1u << y))
  EACH(j, h.g[i] & ((1u << i) - 1) & ~(1u << y)) {
    C q = h;
    q.move(i, j, 0);
    q.move(y, y, 1);
    bool ok = false;
    EACH(z, q.g[y]) {
      C p = q;
      p.move(y, z, 0);
      p.D[y] = 3;
      if (p.win()) {
        ok = true;
        break;
      }
    }
    if (!ok) {
      printf("Failed disjoint %u %u\n", i, j);
      return false;
    }
  }
  return true;
}

int main() {
  LIMIT = 6;
  fallback = false;
  pair_credit = true;
  if (!disjoint())
    return 1;
  EACH(z, board().g[Y])
  if (!incident(z))
    return 1;
  printf("Fourth-round disjoint and incident moves OK. Open calls %llu, demand calls %llu.\n",
         calls, cc);
  return 0;
}

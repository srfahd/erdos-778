#define main star_cases_main
#include "star_cases.cpp"
#undef main

// Bob's fifth response off the star in the remaining 24 cases.
// 0 is the center, 1..5 red neighbors, 6 = y, 7 the other remaining
// blue neighbor and 8 the sole vertex with a free spoke.
// The score at y is -2, its unmatched edge vy is a single at y.
constexpr int Y = 6;
Q board() {
  Q h;
  h.act = h.mask = 511;
  for (int i = 0; i <= 8; ++i) {
    h.g[i] = h.act ^ (1u << i);
    if (i > 0 && i < 8)
      h.g[i] ^= 1;
    if (i == 0)
      h.g[i] = h.act ^ ((1u << (8)) - 1);
    if (i == Y)
      h.st[i] = 1;
    int d[] = {3, 1, 1, 1, 1, 1, -2, -1, 0};
    int n = pc(h.g[i]) + h.st[i] + d[i] - 4;
    if (n % 2)
      abort();
    h.D[i] = n / 2;
  }
  return h;
}

// Alice takes uv or vy first. Give both red and play a spoke.
bool common() {
  Q h = board();
  h.move(Y, Y, 0);
  h.move(0, 8, 1);
  return h.solve();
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
  h.move(0, 8, 1);
  return h.solve();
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
  LIMIT = 7;
  fallback = false;
  if (!disjoint() || !common())
    return 1;
  EACH(z, board().g[Y])
  if (!incident(z))
    return 1;
  printf("Fifth-round departure OK. Open calls %llu, demand calls %llu.\n",
         calls, cc);
  return 0;
}

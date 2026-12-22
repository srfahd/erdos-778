#define PRELOAD10
#define ONLY_FOUR
#include "audit_split.cpp"

int main() {
  LIMIT = 8;
  Q x;
  x.act = x.mask = 1023;
  Initial z;
  for (int i = 0; i < 10; i++) {
    x.D[i] = 2 + (i < 5);
    x.g[i] = 1023 ^ (1u << i);
  }
  x.move(5, 6, 1);
  z.take(5, 6, -1);
  Q y = x;
  assert(y.solve());
  z.verify(x, 0);
  printf("K10 with center four, %zu open %lld replies %zu fixed states %lld "
         "fixed replies\n",
         initial.size(), reps, verified.size(), unrolled);
}

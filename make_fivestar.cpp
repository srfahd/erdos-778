#define PRELOAD10
#include "audit_split.cpp"
#include "fivestar_cases.h"

int main() {
  LIMIT = 4;
  for (const auto &line : extra) {
    Q x;
    x.act = x.mask = 1023;
    Initial z;
    for (int i = 0; i < 10; ++i) {
      x.D[i] = 2 + (i < 4);
      x.g[i] = 1023 ^ (1u << i);
      z.d[i] = i < 4 ? 1 : -1;
    }
    for (int k = 0; k < 2; ++k)
      for (const char *s = k ? line.blue : line.red; *s; s += 2) {
        int i = s[0] - '0', j = s[1] - '0';
        assert(i >= 0 && i < j && j < 10);
        x.move(i, j, k);
        z.take(i, j, k ? -1 : 1);
      }
    assert(x.solve());
    z.verify(x, 0);
  }
  printf("Additional games, %zu open states, %lld replies\n", initial.size(), reps);
}

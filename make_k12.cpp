#define PRELOAD10
#include "audit_split.cpp"
int main(int argc, char **argv) {
  assert(argc == 4);
  LIMIT = atoi(argv[1]);
  assert(LIMIT >= 1 && LIMIT <= 8);
  int n = atoi(argv[2]);
  assert(n >= 4 && n <= 6);
  Q x;
  x.act = x.mask = 1023;
  Initial z;
  for (int i = 0; i < 10; i++) {
    x.D[i] = 2 + (i < n);
    x.g[i] = 1023 ^ (1u << i);
    z.d[i] = i < n ? 1 : -1;
  }
  int i = argv[3][0] - '0', j = argv[3][1] - '0';
  assert(i >= 0 && j < 10 && i < j);
  x.move(i, j, 0);
  z.take(i, j, 1);
  Q y = x;
  if (!y.solve()) {
    puts("no certificate");
    return 1;
  }
  fprintf(stderr, "solution %.1lf\n", double(clock()) / CLOCKS_PER_SEC);
  z.verify(x, 0);
  printf("%d red %d%d open %zu reps %lld fixed %zu one %lld replies %lld\n", n,
         i, j, initial.size(), reps, verified.size(), one, unrolled);
}

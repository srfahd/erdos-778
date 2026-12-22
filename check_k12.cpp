#define main parent_main
#include "replay15.cpp"
#undef main
int main(int argc, char **argv) {
  if (argc != 4 || !(source = fopen(argv[3], "rb")))
    return 2;
  int n = atoi(argv[1]);
  assert(n >= 4 && n <= 6);
  int i = argv[2][0] - '0', j = argv[2][1] - '0';
  assert(i >= 0 && j < 10 && i < j);
  Board b(10);
  for (int u = 0; u < 10; u++) {
    b.s[u] = u < n ? 1 : -1;
    for (int v = 0; v < u; v++)
      b.flip(u, v);
  }
  b.play(i, j, 1);
  b.verify();
  assert(fgetc(source) == EOF && !ferror(source));
  fclose(source);
  printf("%d red %d%d %lld bytes %zu states %lld replies %lld targets %zu "
         "fixed states %lld fixed replies\n",
         n, i, j, bytesRead, done.size(), responses, targets, solved.size(),
         fixedResponses);
  return 0;
}

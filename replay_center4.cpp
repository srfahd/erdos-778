#define main parent_main
#define ONLY_FOUR
#include "replay15.cpp"
#undef main

int main(int argc, char **argv) {
  if (argc != 2 || !(source = fopen(argv[1], "rb")))
    return 2;
  Board b(10);
  for (int i = 0; i < 10; i++) {
    b.s[i] = i < 5 ? 1 : -1;
    for (int j = 0; j < i; j++)
      b.flip(i, j);
  }
  b.play(6, 5, -1);
  b.verify();
  assert(fgetc(source) == EOF && !ferror(source));
  fclose(source);
  printf("K10 with center four, %lld bytes %zu states %lld replies %lld "
         "targets %zu fixed states %lld fixed replies\n",
         bytesRead, done.size(), responses, targets, solved.size(),
         fixedResponses);
  return 0;
}

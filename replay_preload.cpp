#include <string>
// No search code. Reuse the standalone order-fifteen checker.
#define main parent_main
#include "replay15.cpp"
#undef main

int main(int argc, char **argv) {
  if (argc != 3 || !argv[1][0] || !(source = fopen(argv[2], "rb")))
    return 2;
  Board b(9);
  for (int i = 1; i < 9; ++i)
    for (int j = 0; j < i; ++j)
      b.flip(i, j);
  if (argv[1][0] >= '1' && argv[1][0] <= '4') {
    string name = argv[1];
    assert(name.size() == 3);
    int n = name[0] - '0', i = name[1] - '0', j = name[2] - '0';
    assert(1 <= i && i < j && j <= 8);
    for (int v = 1; v <= n; ++v) {
      b.play(v, 0, 1);
      b.play(v + n, 0, -1);
    }
    b.s[0] += 2;
    b.play(j, i, 1);
  } else {
    assert(!argv[1][1]);
    b.play(1, 0, 1);
    switch (argv[1][0]) {
    case 'L':
      for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < i; ++j)
          if (i != 1)
            b.play(i, j, 1);
      }
      for (int i = 0; i < 4; ++i)
        b.s[i] = 1;
      break;
    case 'J':
      b.s[2] = 2;
      b.play(3, 2, 1);
      b.play(2, 1, -1);
      break;
    case 'W':
      b.play(2, 0, 1);
      break;
    case 'M':
      b.play(3, 2, 1);
      break;
    case 'D':
      b.s[2] += 2;
      break;
    default:
      return 2;
    }
  }
  b.verify();
  assert(fgetc(source) == EOF && !ferror(source));
  fclose(source);
  printf("Verified %s bytes %lld states %zu replies %lld targets %lld fixed "
         "states %zu fixed replies %lld\n",
         argv[1], bytesRead, done.size(), responses, targets, solved.size(),
         fixedResponses);
  return 0;
}

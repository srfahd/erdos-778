#define main parent_main
#include "replay15.cpp"
#undef main

int main(int argc, char **argv) {
  if (argc != 3 || !(source = std::fopen(argv[2], "rb")))
    return 2;
  int k = std::atoi(argv[1]);
  assert(k == 2 || k == 3);
  Board b(9);
  for (int i = 1; i < 9; ++i)
    for (int j = 0; j < i; ++j)
      if ((j != 0 || i > 2*k+1) && !(i==2 && j==1))
        b.flip(i,j);
  b.s[0] = 1;
  for (int i = 1; i <= k; ++i)
    b.s[i] = i <= 2 ? 2 : 1;
  for (int i = k+1; i <= 2*k+1; ++i)
    b.s[i] = -1;
  for (int i = 0; i < 9; ++i)
    assert(!b.single(i));
  b.verify();
  assert(std::fgetc(source) == EOF && !std::ferror(source));
  std::fclose(source);
  std::printf("k=%d verified %lld bytes %zu states %lld replies %lld targets %zu fixed states %lld fixed replies\n",
              k, bytesRead, done.size(), responses, targets, solved.size(), fixedResponses);
  return 0;
}

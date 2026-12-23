#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
#include <cstring>
int main(int argc, char **argv) {
  if (argc < 2)
    return 2;
  for (int k = 1; k < argc; k++) {
    Board h(10);
    for (int i = 1; i < 10; i++)
      for (int j = 0; j < i; j++)
        h.flip(i, j);
    assert(std::strlen(argv[k]) == 10);
    for (int l = 0; l < 10; l += 2) {
      int i = argv[k][l] - '0', j = argv[k][l + 1] - '0';
      assert(0 <= i && i < j && j < 10 && (h.a[i] >> j & 1));
      h.flip(i, j);
    }
    for (int i = 0; i < 10; i++)
      h.s[i] = countBits(h.a[i]) - 6;
    bool ok = h.fixed();
    printf("%s %s %lld %lld\n", argv[k], ok ? "verified" : "unclear",
           fixedResponses, fixedMisses);
    fflush(stdout);
    if (!ok)
      return 1;
  }
}

// Remaining ten-vertex demands for hseven.md.
#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
#include <string>

bool check(const std::string &edges, int reduction) {
  Board h(10);
  for (int i = 1; i < 10; ++i)
    for (int j = 0; j < i; ++j)
      h.flip(i, j);
  for (int i = 1; i <= 5; ++i)
    h.flip(0, i);
  for (int i : {0, 2}) {
    int a = edges[i] - '0', b = edges[i + 1] - '0';
    assert(1 <= a && a < b && b <= 9 && h.freeMove(a, b));
    h.flip(a, b);
  }
  assert(!reduction || edges.find('0' + reduction) == std::string::npos);
  for (int i = 0; i < 10; ++i) {
    int need = i == 0 || i == reduction ? 2 : 3;
    h.s[i] = countBits(h.a[i]) - 2 * need;
  }
  return h.fixed();
}

int main() {
  for (const char *edges : {"1223", "1226", "1626", "1667", "1617", "6778"})
    if (!check(edges, 5))
      return 1;
  printf("Verified 6 tests, %lld red moves and %lld misses\n", fixedResponses,
         fixedMisses);
}

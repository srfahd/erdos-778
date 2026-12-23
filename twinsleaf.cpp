// Final degree games after withdrawing a negative pair in L12.
#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
#include <string>

bool test(int n, const string &holes) {
  Board h(n);
  for (int i = 0; i < n; ++i)
    h.a[i] = ((1u << n) - 1) ^ (1u << i);
  for (size_t j = 0; j < holes.size(); j += 2) {
    int a = holes[j] - '0', b = holes[j + 1] - '0';
    assert(h.freeMove(a, b) && a < b);
    h.flip(a, b);
  }
  for (int i = 0; i < n; ++i) {
    int demand = n == 8 || i < 3 ? 2 : 3;
    h.s[i] = countBits(h.a[i]) - 2 * demand;
  }
  bool ok = h.fixed();
  printf("%d %s %s %lld %lld\n", n, holes.c_str(), ok ? "verified" : "unclear",
         fixedResponses, fixedMisses);
  return ok;
}
int main() {
  for (auto holes : {"010203", "010212", "011223", "010234", "012345"})
    if (!test(8, holes))
      return 1;
  for (auto holes : {"010212", "01021203", "01021234"})
    if (!test(9, holes))
      return 1;
}

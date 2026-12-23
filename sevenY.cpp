// Final degree games after withdrawing a negative pair in Y3 after 07.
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
    int demand = i < 2 ? 2 : 3;
    h.s[i] = countBits(h.a[i]) - 2 * demand;
  }
  bool ok = h.fixed();
  printf("%d %s %s %lld %lld\n", n, holes.c_str(), ok ? "verified" : "unclear",
         fixedResponses, fixedMisses);
  return ok;
}
int main() {
  return !test(9, "0102") || !test(9, "0123");
}

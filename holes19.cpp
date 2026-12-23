#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
#include <string>
int countTests;
void test(int n, const string &red, const string &blue,
          const string &bonus = "") {
  Board x(n);
  for (int i = 1; i < n; i++)
    for (int j = 0; j < i; j++)
      x.flip(i, j);
  int req[10];
  fill(req, req + n, 3);
  for (auto &a : {red, blue}) {
    assert(a.size() % 2 == 0);
    for (size_t p = 0; p < a.size(); p += 2) {
      int i = a[p] - 48, j = a[p + 1] - 48;
      assert(0 <= i && i < j && j < n && x.freeMove(i, j));
      x.flip(i, j);
    }
  }
  for (char c : blue + bonus) {
    assert('0' <= c && c < '0' + n);
    --req[c - 48];
  }
  for (int i = 0; i < n; i++)
    x.s[i] = countBits(x.a[i]) - 2 * req[i];
  assert(x.fixed());
  countTests++;
}
void out() {
  printf("%d %lld %lld\n", countTests, fixedResponses, fixedMisses);
  fflush(stdout);
}
int main() {
  test(9, "0102", "", "0");
  test(9, "0102", "", "1");
  test(9, "0102", "", "34");
  test(9, "0123", "", "0");
  test(9, "0123", "", "4");
  out();
  test(10, "010203041223", "05");
  out();
  test(10, "010203046778", "05");
  out();
}

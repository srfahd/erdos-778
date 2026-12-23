// Degree checks on nine and ten in the reductions on fourteen vertices.
#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
#include <string>

bool check(int n, int i, int j, bool high) {
  Board h(n);
  for (int z = 1; z < n; ++z)
    for (int t = 0; t < z; ++t)
      h.flip(z, t);
  for (int t = 1; t <= n - 6; ++t)
    h.flip(0, t);
  if (n == 10 && !high)
    h.flip(1, 2);
  if (!h.freeMove(i, j))
    return false;
  h.flip(i, j);
  for (int z = 0; z < n; ++z) {
    int need = 3;
    if (z == 0 || (n == 9 && z <= 2) || (high && z == 1))
      --need;
    if (high && z == 2)
      ++need;
    h.s[z] = countBits(h.a[z]) - 2 * need;
  }
  return h.fixed();
}

int main(int argc, char **argv) {
  if (argc != 2)
    return 1;
  std::string group(argv[1]);
  bool ok = false;
  if (group == "four")
    ok = check(10, 1, 3, false) && check(10, 3, 4, false);
  if (group == "high")
    ok = check(10, 1, 3, true) && check(10, 1, 5, true);
  if (group == "nine") {
    ok = true;
    for (int ij : {4, 12, 23, 13, 14, 24, 34, 45})
      if (!check(9, ij / 10, ij % 10, false))
        return 1;
  }
  if (!ok)
    return 1;
  printf("verified %lld replies %lld misses\n", fixedResponses, fixedMisses);
}

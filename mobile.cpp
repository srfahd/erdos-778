// Nine leaves, two unavailable red edges and two extra playable links.
#define DIRECT15
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main

bool check(bool path, int links) {
  Board h(10);
  for (int i = 1; i < 9; ++i)
    for (int j = 0; j < i; ++j)
      h.flip(i, j);
  h.flip(0, 1);
  if (path)
    h.flip(0, 2);
  else
    h.flip(2, 3);
  h.flip(9, links / 10);
  h.flip(9, links % 10);
  for (int i = 0; i < 10; ++i) {
    int need = i == 9 ? 0 : 3;
    h.s[i] = countBits(h.a[i]) - 2 * need;
  }
  bool ok = h.fixed();
  printf("%s %02d %s %lld %lld\n", path ? "path" : "disjoint", links,
         ok ? "verified" : "failed", fixedResponses, fixedMisses);
  fflush(stdout);
  return ok;
}

int main() {
  for (int links : {13, 3, 12, 1})
    if (!check(true, links))
      return 1;
  for (int links : {1, 2, 4})
    if (!check(false, links))
      return 1;
}

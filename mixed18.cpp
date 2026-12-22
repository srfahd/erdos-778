// A = last red 89. B = last red 9A. A bare letter tests a red edge
// incident with the contracted pair. A suffix gives a red edge on ten.
#define DIRECT15
#define ELEVEN_BOUND
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
#include <string>
int main(int argc, char **argv) {
  if (argc < 2)
    return 2;
  for (int i = 1; i < argc; ++i) {
    string task = argv[i];
    assert(task.size() == 1 || task.size() == 3);
    assert(task[0] == 'A' || task[0] == 'B');
    bool contracted = task.size() == 3;
    Board h(contracted ? 11 : 10);
    for (int a = 0; a < 10; ++a)
      for (int b = a + 1; b < 10; ++b)
        h.flip(a, b);
    for (int e : {1, 3, 13, 45, task[0] == 'A' ? 14 : 16})
      h.flip(e / 10, e % 10);
    if (contracted)
      for (int v : {0, 1, 3})
        h.flip(v, 10);
    for (int v = 0; v < h.n; ++v)
      h.s[v] = countBits(h.a[v]) - 2 * (v == 10 ? 1 : 3);
    if (contracted) {
      int a = task[1] - '0', b = task[2] - '0';
      assert(0 <= a && a < b && b < 10);
      h.play(a, b, -1);
    }
    bool ok = h.fixed();
    printf("%s %s cumulative replies %lld cache misses %lld\n", argv[i],
           ok ? "verified" : "no certificate", fixedResponses, fixedMisses);
    fflush(stdout);
    if (!ok)
      return 1;
  }
  return 0;
}

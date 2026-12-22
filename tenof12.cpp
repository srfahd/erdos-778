// Direct demand verifier for ten specified rows of outside18.md.
#define MAX_FIXED_STATES 16000000
#define DIRECT15
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
#include <string>
int main(int argc, char **argv) {
  if (argc < 2)
    return 2;
  for (int k = 1; k < argc; k++) {
    string z = argv[k];
    assert(z.size() == 2);
    string alphabet = "0123456789AB";
    size_t u = alphabet.find(z[0]), v = alphabet.find(z[1]);
    assert(u < v && v < 12);
    int pos[12], n = 0;
    for (size_t i = 0; i < 12; i++)
      pos[i] = (i == u || i == v) ? -1 : n++;
    Board h(n);
    for (int i = 1; i < n; i++)
      for (int j = 0; j < i; j++)
        h.flip(i, j);
    int single[12] = {};
    for (int i = 0; i < 12; i++)
      single[i] = 2;
    for (int e : {1, 3, 13, 14, 45, 16}) {
      int a = e / 10, b = e % 10;
      if (pos[a] >= 0 && pos[b] >= 0)
        h.flip(pos[a], pos[b]);
      else if (pos[a] >= 0)
        --single[a];
      else if (pos[b] >= 0)
        --single[b];
    }
    for (int i = 0; i < 12; i++)
      if (pos[i] >= 0) {
        int j = pos[i];
        h.s[j] = countBits(h.a[j]) + single[i] - 2 * (4 - (i == 1));
        assert(h.single(j) == bool(single[i] % 2));
      }
    bool ok = h.fixed();
    printf("omit %s %s cumulative replies %lld states %zu\n", argv[k],
           ok ? "verified" : "no certificate", fixedResponses, solved.size());
    fflush(stdout);
    if (!ok)
      return 1;
    solved.clear();
  }
  return 0;
}

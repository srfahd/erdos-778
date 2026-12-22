// Generate or independently check blue strategies protecting any nine
// of the twelve rows in outside18.md. The protected set is chosen at setup.
#define main unused_cap_main
#ifdef REPLAY_NINE
#include "replay_cap.cpp"
#else
#include "make_cap.cpp"
#endif
#undef main

int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
#ifdef REPLAY_NINE
  strategy.open(argv[1], ios::binary);
  if (!strategy)
    return 2;
#else
  out.exceptions(ios::badbit | ios::failbit);
  out.open(argv[1], ios::binary);
#endif
  int cases = 0;
  for (unsigned keep = 0; keep < 4096; keep++) {
    if (__builtin_popcount(keep) != 9)
      continue;
    int pos[12], n = 0;
    for (int i = 0; i < 12; i++)
      pos[i] = (keep >> i & 1) ? n++ : -1;
#ifdef REPLAY_NINE
    // Build the free graph from the listed edges of the triangle and path.
    Board x;
    x.active[9] = false;
    for (int i = 0; i < 10; i++)
      for (int j = 0; j < 10; j++)
        x.freeEdge[i][j] = false;
    for (int i = 0; i < 12; i++)
      if (pos[i] >= 0) {
        int a = pos[i];
        x.need[a] = i == 1 ? 3 : 4;
        for (int j = 0; j < 12; j++) {
          if (j == i)
            continue;
          int e = 12 * min(i, j) + max(i, j);
          if (e == 1 || e == 3 || e == 15 || e == 16 || e == 53 || e == 18)
            continue;
          if (pos[j] < 0)
            ++x.singles[a];
          else
            x.freeEdge[a][pos[j]] = true;
        }
      }
    x.check();
#else
    C x;
    x.act = 511;
    for (int i = 0; i < 12; i++)
      if (pos[i] >= 0) {
        x.D[pos[i]] = 4 - (i == 1);
        x.st[pos[i]] = 3;
        x.g[pos[i]] = 511 ^ (1u << pos[i]);
      }
    for (int e : {1, 3, 13, 14, 45, 16}) {
      int a = pos[e / 10], b = pos[e % 10];
      if (a >= 0 && b >= 0)
        x.move(a, b, 0);
      else if (a >= 0 || b >= 0)
        --x.st[max(a, b)];
    }
    x.emit();
#endif
    cases++;
    if (cases % 10 == 0)
      fprintf(stderr, "%d cases, %zu open states\n", cases, proved.size());
  }
#ifdef REPLAY_NINE
  if (strategy.get() != EOF || strategy.bad())
    throw runtime_error("trailing bytes or read error");
#else
  out.close();
#endif
  printf("%d cases, %zu states and %llu blue replies\n", cases, proved.size(),
         (unsigned long long)replies);
  return cases != 220;
}

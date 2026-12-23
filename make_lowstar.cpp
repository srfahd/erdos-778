#define PRELOAD9
#include "audit_deep.cpp"

int main(int argc, char **argv) {
  assert(argc == 2);
  int k = std::atoi(argv[1]);
  assert(k == 2 || k == 3);
  Board b;
  for (int i = 0; i < W; ++i)
    b.g[i] = 511u ^ (1u << i);
  for (int i = 1; i <= 2*k+1; ++i)
    b.take(0, i, i <= k ? 1 : -1);
  b.s[0] += 2;
  b.take(1, 2, 1);
  assert(candidate(b).solve());
  replay(b);
  std::printf("k=%d %zu open states, %llu replies, %llu targets\n",
              k, checked.size(), openReplies, targets);
}

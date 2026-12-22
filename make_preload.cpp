#include <string>
// Use the adaptive nine-vertex generator from the proof for order fifteen.
#define PRELOAD9
#include "audit_deep.cpp"

int main(int argc, char **argv) {
  assert(argc == 2 && argv[1][0]);
  Board b;
  for (int i = 0; i < W; ++i)
    b.g[i] = 511u ^ (1u << i);
  if (argv[1][0] >= '1' && argv[1][0] <= '4') {
    string name = argv[1];
    assert(name.size() == 3);
    int k = name[0] - '0', i = name[1] - '0', j = name[2] - '0';
    assert(i > 0 && i < j && j < W);
    b.s[0] = 2;
    for (int v = 1; v <= 2 * k; ++v)
      b.take(0, v, v <= k ? 1 : -1);
    b.take(i, j, 1);
  } else {
    assert(!argv[1][1]);
    b.take(0, 1, 1);
    switch (argv[1][0]) {
    case 'L':
      for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < i; ++j)
          if (i != 1)
            b.take(i, j, 1);
      }
      for (int i = 0; i < 4; ++i)
        b.s[i] = 1;
      break;
    case 'J':
      b.s[2] = 2;
      b.take(3, 2, 1);
      b.take(2, 1, -1);
      break;
    case 'W':
      b.take(0, 2, 1);
      break;
    case 'M':
      b.take(2, 3, 1);
      break;
    case 'D':
      b.s[2] = 2;
      break;
    default:
      return 2;
    }
  }
  assert(candidate(b).solve());
  replay(b);
  printf("%s %zu open states, %llu replies, %llu targets, %zu fixed states, "
         "%llu fixed replies\n",
         argv[1], checked.size(), openReplies, targets, memo.size(),
         fixedReplies);
}

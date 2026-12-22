// Fixed lower bounds in the game with two marked vertices.
#define AUDIT_BOARD_ONLY
#include "audit_cases.cpp"

void fixed(Board b, int i) {
  for (int j = 0; j < 9; ++j)
    b.s[j] -= j == i ? 4 : -2;
  assert(b.win());
}

int main() {
  Board b;
  b.s[0] = b.s[1] = 2;
  for (int i = 0; i < 9; ++i)
    b.g[i] = 511u ^ (1u << i);
  b.take(0, 1, 1);
  Board c = b;
  c.take(0, 2, -1);
  c.take(1, 2, 1);
  fixed(c, 1);
  b.take(2, 3, -1);
  b.take(1, 2, 1);
  int tested = 0;
  for (int i = 0; i < 9; ++i)
    for (int j = 0; j < i; ++j)
      if (b.g[i] >> j & 1) {
        Board h = b;
        h.take(i, j, -1);
        if (j == 1) {
          assert(i >= 3);
          h.take(0, i, 1);
          fixed(h, 0);
        } else {
          h.take(1, 3, 1);
          fixed(h, 1);
        }
        ++tested;
      }
  assert(tested == 33);
  printf("Two marks on nine, 1 + %d fixed tests, %zu states and %llu blue "
         "moves with a successful red response\n",
         tested, memo.size(), fixedReplies);
}

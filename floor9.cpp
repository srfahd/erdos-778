// The player moving second can require degree at least three on nine vertices.
#define AUDIT_BOARD_ONLY
#include "audit_cases.cpp"

int main() {
  Board b;
  for (int i = 0; i < 9; i++) {
    b.g[i] = 511u ^ (1u << i);
    b.s[i] = 8 - 2 * 3;
  }
  if (!b.win())
    return 1;
  printf("K9 minimum degree three, %zu states and %llu moves with a successful red response\n",
         memo.size(), fixedReplies);
}

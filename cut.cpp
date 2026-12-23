#define main parent_main
#include "replay15.cpp"
#undef main
int checks;
void run(int p, int q, int center, bool first) {
  Board x(9);
  for (int i = 0; i < 9; i++)
    x.a[i] = 511 ^ (1 << i);
  for (int i = 1; i <= p + q; ++i)
    x.play(0, i, i <= p ? 1 : -1);
  x.s[0] = center;
  if (first) {
    if (p + q < 8)
      x.play(0, p + q + 1, 1);
    else
      x.play(1, 2, 1);
  }
  for (int i = 0; i < 9; ++i)
    x.s[i] += 2;
  x.s[0] -= 6;
  assert(x.fixed());
  ++checks;
}
int main() {
  for (int k = 0; k <= 5; k++) {
    if (k >= 2) {
      run(k - 2, k, 4, true);
      run(k, k - 2, 4, false);
    }
    if (k >= 1)
      run(k - 1, k - 1, 4, true);
    if (k <= 4)
      run(k, k, 4, true);
    if (k >= 1 && k <= 4) {
      run(k - 1, k, 5, false);
      run(k, k - 1, 5, false);
      run(k, k - 1, 3, true);
    }
    printf("k%d checks %d fixed %lld\n", k, checks, fixedResponses);
    fflush(stdout);
  }
}

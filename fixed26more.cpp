#define main unused_fixed
#include "replay15.cpp"
#undef main
#include <string>
int main() {
  Board b(10);
  b.s[0] = b.s[1] = 2;
  for (int i = 3; i < 10; i++)
    for (int j = 0; j < i; j++)
      b.flip(i, j);
  string s = "34563568066916088967261878";
  for (int k = 0; k < s.size(); k += 2)
    b.play(s[k] - 48, s[k + 1] - 48, k % 4 ? -1 : 1);
  for (auto a : {"032812", "054534", "132802", "154534", "232801", "364601",
                 "374801", "384801", "394801", "454801"}) {
    Board c = b;
    c.play(a[0] - 48, a[1] - 48, -1);
    c.play(a[2] - 48, a[3] - 48, 1);
    for (int x = 0; x < 10; ++x)
      c.s[x] += 1;
    int i = a[4] - 48, j = a[5] - 48;
    c.s[i] += c.s[j] - 6;
    if (c.a[i] >> j & 1) {
      c.flip(i, j);
      c.s[i] -= 2;
    }
    for (int x = 0; x < 10; ++x)
      if (c.a[j] >> x & 1)
        c.flip(x, i);
    c.forget(j);
    assert(c.fixed());
    printf("C088967261878%c%c red %c%c pair3 %c%c\n", a[0], a[1], a[2], a[3],
           a[4], a[5]);
  }
}

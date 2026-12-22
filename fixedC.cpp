#define main unused_fixed
#include "replay15.cpp"
#undef main
#include <string>
void fixedCase(string suffix, string other, int n) {
  Board b(10);
  b.s[0] = b.s[1] = 2;
  for (int i = 3; i < 10; i++)
    for (int j = 0; j < i; j++)
      b.flip(i, j);
  string s = "34563568066916" + suffix;
  for (int k = 0; k < s.size(); k += 2)
    b.play(s[k] - 48, s[k + 1] - 48, k % 4 ? -1 : 1);
  int fixedCount = 0, exceptions = 0;
  printf("C%s\n", suffix.c_str());
  for (int i = 0; i < 10; i++)
    for (int j = i + 1; j < 10; j++)
      if (b.freeMove(i, j)) {
        bool skip = false;
        for (int k = 0; k < other.size(); k += 2)
          if (i == other[k] - 48 && j == other[k + 1] - 48) {
            skip = true;
            break;
          }
        if (skip) {
          ++exceptions;
          continue;
        }
        Board c = b;
        c.play(i, j, -1);
        c.play(1, 3, 1);
        for (int x = 0; x < 10; ++x)
          c.s[x] += 3;
        if (suffix == "08896718")
          c.s[1] -= 8;
        else {
          c.s[1] += c.s[3] - 14;
          for (int x = 0; x < 10; ++x)
            if (c.a[3] >> x & 1)
              c.flip(x, 1);
          c.forget(3);
        }
        assert(c.fixed());
        ++fixedCount;
        printf(" %d%d", i, j);
        fflush(stdout);
      }
  printf(" red13 fixed count %d others %d\n", fixedCount, exceptions);
  assert(fixedCount == n && exceptions * 2 == other.size());
}
int main() {
  fixedCase("08896718", "1314151719", 26);
  fixedCase("088967181736", "030713141519232737383947577879", 14);
  fixedCase("088967181536", "031314171923373839", 20);
  fixedCase("08896736", "0313141517181923373839", 20);
}

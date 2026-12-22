// Independent check of the fixed demands for the five positions in T.
// Reconstruct the prefixes, then work in margins using replay15.cpp.
#define main replaymain
#include "replay15.cpp"
#undef main
#include <sstream>
#include <string>
const char *path[] = {"34 56 05 06 67 68 69 26 16", "34 56 57 68 69 26 16",
                      "34 56 35 68 06 69 16", "34 56 35 68 06 69 36",
                      "34 56 35 68 36 69 89 67 06"};
bool pairtest(Board h, int a, int b) {
  h.play(a, b, 1);
  for (int i = 0; i < 10; i++)
    h.s[i] += 3;
  // Replace the two individual margins with score[a]+score[b]-8.
  h.s[a] += h.s[b] - 14;
  for (int i = 0; i < 10; i++)
    if (h.a[b] >> i & 1)
      h.flip(a, i);
  h.forget(b);
  return h.fixed();
}
bool hightest(Board h) {
  for (int i = 0; i < 10; i++)
    h.s[i] += 3;
  h.s[0] -= 8;
  for (int i = 1; i < 10; i++)
    if (h.a[0] >> i & 1) {
      Board y = h;
      y.play(0, i, 1);
      if (y.fixed())
        return true;
    }
  return false;
}
// Count red choices universally and blue choices existentially.
// Call on the real scores and free edges, before converting to margins.
// Zero remaining replies still allows the red move before Bob's turn.
bool sweep(const Board &x, int more, bool bob) {
  if (bob) {
    if (*min_element(x.s, x.s + 10) < -1)
      return true;
    if (!more)
      return false;
  }
  int p[10];
  for (int i = 0; i < 10; ++i)
    p[i] = i;
  sort(p, p + 10, [&](int i, int j) { return x.s[i] < x.s[j]; });
  bool any = false;
  for (int i = 0; i < 10; ++i)
    for (int j = i + 1; j < 10; ++j)
      if (x.freeMove(p[i], p[j])) {
        any = true;
        Board y = x;
        y.play(p[i], p[j], bob ? -1 : 1);
        if (sweep(y, more - int(bob), !bob) == bob)
          return bob;
      }
  assert(any);
  return !bob;
}
int main() {
  int ok = 0, bad = 0, duals = 0, singles = 0;
  for (int k = 4; k >= 0; k--) {
    Board x(10);
    x.s[0] = x.s[1] = 2;
    for (int i = 3; i < 10; i++)
      for (int j = 0; j < i; j++)
        x.flip(i, j);
    istringstream in(path[k]);
    string a;
    int sign = 1;
    while (in >> a) {
      x.play(a[0] - 48, a[1] - 48, sign);
      sign = -sign;
    }
    assert(sign == -1);
    for (int i = 0; i < 10; i++)
      for (int j = i + 1; j < 10; j++)
        if (x.freeMove(i, j)) {
          Board h = x;
          h.play(i, j, -1);
          if (k < 2 || i == 0 || i == 3 || j == 3 || (k == 2 && i == 1)) {
            assert(sweep(h, 5, false));
            for (int z = 0; z < 10; z++)
              h.s[z] = 3 - h.s[z];
            assert(h.fixed());
            ok++;
          } else {
            if (k > 2) {
              assert(pairtest(h, 0, 3));
              duals++;
            } else {
              h.play(0, 3, 1);
              for (int u = 0; u < 10; u++)
                for (int v = u + 1; v < 10; v++)
                  if (h.freeMove(u, v)) {
                    Board y = h;
                    y.play(u, v, -1);
                    if (u == 0) {
                      assert(pairtest(y, 1, 3));
                      duals++;
                    } else {
                      assert(hightest(y));
                      singles++;
                    }
                  }
            }
            bad++;
          }
        }
    printf("%c OK, cumulative kept %d discarded %d pairs %d singles %d fixed "
           "cache %zu\n",
           65 + k, ok, bad, duals, singles, solved.size());
    fflush(stdout);
  }
  assert(ok == 107 && bad == 64 && duals == 136 && singles == 504);
}

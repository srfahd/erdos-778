// Verify the two active rows using the order-fifteen margin recursion.
#define main parent_main
#include "replay15.cpp"
#undef main
#include <vector>

long long afterTwo = 0, afterThree = 0;
bool limitFour(Board b, int i, int j) {
  Board h = b;
  for (int k = 0; k < 9; k++)
    h.s[k] = 4 - b.s[k];
  if (i == j) {
    assert(b.s[i] == -4);
    h.s[i] = -4 - b.s[i];
  } else {
    assert(!b.freeMove(i, j) && b.s[i] + b.s[j] == -6);
    h.s[i] = -6 - b.s[i] - b.s[j];
    for (int k = 0; k < 9; k++)
      if ((h.a[j] >> k) & 1)
        h.flip(i, k);
    h.forget(j);
  }
  return h.fixed();
}

void verifyThird(const Board &b, int a, int c, int d) {
  ++afterTwo;
  assert(b.s[a] == -3 && b.s[c] == -2 && b.s[d] == -2);
  assert(b.freeMove(c, d));
  for (int i = 0; i < 9; i++)
    for (int j = 0; j <= i; j++)
      if (b.freeMove(i, j)) {
        ++afterThree;
        Board x = b;
        x.play(i, j, 1);
        if (i == a || j == a) {
          x.play(c, d, -1);
          assert(limitFour(x, c, d));
        } else {
          bool ok = false;
          for (int k = 0; k < 9 && !ok; k++)
            if (a != k && x.freeMove(a, k)) {
              Board y = x;
              y.play(a, k, -1);
              ok = limitFour(y, a, a);
            }
          assert(ok);
        }
      }
}

int main() {
  for (int code : {213, 217, 278, 313, 1313, 314, 317, 334, 337, 378}) {
    bool special = code == 1313;
    code %= 1000;
    int k = code / 100;
    bool fresh = !special && code != 317 && code != 337 && code != 378;
    Board start(9);
    for (int i = 0; i < 9; i++)
      start.a[i] = 511u ^ (1u << i);
    int last = 2 * k + (fresh ? 2 : 0);
    for (int i = 1; i <= last; i++)
      start.play(0, i, i <= k ? 1 : -1);
    start.s[0] = 2;
    start.play(1, 2, 1);
    start.play(code / 10 % 10, code % 10, 1);
    for (int i = 0; i < 9; i++)
      assert(!start.single(i));
    vector<int> tri;
    for (int i = k + 1; i <= last && tri.size() < 3; i++)
      if (start.s[i] == -1)
        tri.push_back(i);
    assert(tri.size() == 3);
    int q = (code == 314 || code == 334) ? 4 : 7, r = 8;
    auto outside = [&](int i) {
      return find(tri.begin(), tri.end(), i) == tri.end();
    };
    assert(outside(q) && outside(r));
    vector<int> choices = {11 * q, 11 * r};
    for (int i = 0; i < 9; i++)
      for (int j = i + 1; j < 9; j++)
        if (outside(i) && outside(j) && start.freeMove(i, j))
          choices.push_back(i * 10 + j);
    int count[3] = {};
    for (int m : choices)
      for (int n : choices) {
        if (m == n && m / 10 != m % 10)
          continue;
        Board x = start;
        int step = 0, p = 0, row[9] = {};
        for (int z : {m, n}) {
          if (z / 10 == z % 10) {
            ++p;
            ++row[z / 10];
          } else {
            x.play(z / 10, z % 10, 1);
          }
          x.play(tri[0], tri[++step], -1);
        }
        for (int i = 0; i < 9; i++) {
          if (row[i])
            x.s[i] += p;
          assert(x.single(i) == (p == 1 && row[i]));
        }
        if (*max_element(x.s, x.s + 9) > 3)
          continue;
        bool tight = false;
        if (!p)
          for (int i = 0; i < 9; i++)
            for (int j = i + 1; j < 9; j++)
              if (x.freeMove(i, j) && x.s[i] == 3 && x.s[j] == 3)
                tight = true;
        if (tight)
          continue;
        ++count[p];
        verifyThird(x, tri[0], tri[1], tri[2]);
      }
    assert(count[2] == 4);
    printf("%d %d%d%d %d%d %d %d %d\n", code, tri[0], tri[1], tri[2],
           q, r, count[0], count[1], count[2]);
  }
  printf("Verified %lld positions, %lld third red choices, %lld fixed replies\n",
         afterTwo, afterThree, fixedResponses);
}

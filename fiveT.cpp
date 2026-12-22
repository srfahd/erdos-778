// The last five lines after 34/56. Run without arguments for the local
// comparison. Run with one letter for a separate deadline verification.
// DEEP16 also tests commitments at minimum -3. Use -DDEEP16 for
// deadline 12, or set it to a specific round for other experiments.
#ifdef DEEP16
#ifndef PACKED16
#define PACKED16
#endif
#ifndef ALTERNATE16
#define ALTERNATE16
#endif
#endif
#define TRIANGLE_PREFIX
#include "delay16.cpp"
#include <sstream>

const string prefixesFive[] = {"34 56 05 06 67 68 69 26 16",
                               "34 56 57 68 69 26 16", "34 56 35 68 06 69 16",
                               "34 56 35 68 06 69 36",
                               "34 56 35 68 36 69 89 67 06"};

Q game(const G &h, bool red) {
  Q x;
  x.act = 1023;
  for (int i = 0; i < 10; ++i) {
    x.g[i] = h.g[i];
    x.D[i] = (pc(x.g[i]) + (red ? -h.s[i] : h.s[i]) - 3) / 2;
  }
  return x;
}

// After a red move, Bob has a free choice. Try to violate a necessary
// condition for Alice to guarantee a floor of -1.
bool attack(G h, int depth);
bool allRed(G h, int depth) {
  EACH(i, 1023) EACH(j, h.g[i] & ((1u << i) - 1)) {
    G y = h;
    y.play(i, j, 1);
    if (!attack(y, depth))
      return false;
  }
  return true;
}
bool attack(G h, int depth) {
  Q f = game(h, true);
  for (int i = 0; i < 10; i++)
    ++f.D[i];
  if (!f.staticCheck())
    return true;
  if (!depth)
    return false;
  for (int sum = -2; sum <= 6; sum++)
    EACH(i, 1023) EACH(j, h.g[i] & ((1u << i) - 1)) {
      if (h.s[i] + h.s[j] != sum)
        continue;
      G y = h;
      y.play(i, j, -1);
      if (allRed(y, depth - 1))
        return true;
    }
  return false;
}

bool highPair(G h, int a, int b) {
  assert(h.g[a] >> b & 1);
  h.play(a, b, 1);
  Q x = game(h, true);
  C y = x.merge(a, b);
  y.D[a] += 2; // The desired increment is seven, not five.
  return y.win();
}
void punish(G h, int k) {
  if (k >= 3) {
    assert(highPair(h, 0, 3));
    return;
  }
  assert(k == 2 && (h.g[0] >> 3 & 1));
  h.play(0, 3, 1);
  EACH(i, 1023) EACH(j, h.g[i] & ((1u << i) - 1)) {
    G x = h;
    x.play(i, j, -1);
    if (j == 0)
      assert(highPair(x, 1, 3));
    else
      assert(x.s[0] == 4 && x.high(0));
  }
}

int main(int argc, char **argv) {
  assert(argc == 1 || (argc == 2 && string(argv[1]).size() == 1 &&
                       argv[1][0] >= 'A' && argv[1][0] <= 'E'));
#ifdef DEEP16
  constexpr int deadline = DEEP16 == 1 ? 12 : DEEP16;
  static_assert(5 <= deadline && deadline <= 21);
#else
  int deadlines[] = {12, 11, 10, 11, 11};
#endif
  int counts[] = {33, 35, 17, 11, 11};
  for (int k = 0; k < 5; ++k) {
    if (argc == 2 && argv[1][0] != 'A' + k)
      continue;
#ifdef DEEP16
    limit = deadline;
#else
    limit = deadlines[k];
#endif
    G h;
    for (int i = 0; i < 10; ++i)
      h.g[i] = i < 3 ? 1016 : 1023 ^ (1u << i);
    istringstream in(prefixesFive[k]);
    string e;
    int n = 0;
    while (in >> e) {
      int i = e[0] - '0', j = e[1] - '0';
      assert(h.g[i] >> j & 1);
      h.play(i, j, n++ % 2 ? -1 : 1);
    }
    assert(n % 2 == 1);
    int kept = 0, total = 0, skip = 0;
    EACH(i, 1023) EACH(j, h.g[i] & ((1u << i) - 1)) {
      G x = h;
      x.play(i, j, -1);
      ++total;
      m good = k < 2 ? 1023 : k == 2 ? 11 : 9;
      if (!(good & ((1u << i) | (1u << j)))) {
        punish(x, k);
        continue;
      }
      ++kept;
      if (argc == 1) {
        assert(game(x, false).win());
        assert(allRed(x, 2));
      } else {
#ifndef DEEP16
        if (k == 4 && ((i == 7 && j == 3) ||
                       ((i == 8 || i == 9) && (j == 0 || j == 3)))) {
          ++skip;
          continue;
        }
#endif
        assert(!x.solve((n + 1) / 2));
        Tree t;
        for (int a = 0; a < 10; ++a) {
          t.score[a] = x.s[a];
          for (int b = 0; b < 10; ++b)
            t.free[a][b] = x.g[a] >> b & 1;
        }
        t.check((n + 1) / 2);
      }
    }
    assert(total == 42 - n && kept == counts[k]);
    printf("%c: %d of %d pass the move filter\n", 'A' + k, kept, total);
    if (argc == 2) {
#ifdef DEEP16
      assert(skip == 0);
#else
      assert(skip == (k == 4 ? 5 : 0));
#endif
      printf("Excluded through %d for %d retained replies, checked %llu blue "
             "edges\n",
             limit, kept - skip, blue);
    }
    fflush(stdout);
  }
}

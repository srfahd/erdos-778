#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <fstream>
#include <sstream>
#include <string>

int digit(char c) {
  assert(('0' <= c && c <= '9') || c == 'A');
  return c == 'A' ? 10 : c - '0';
}

Board project(const Board &x, int u, int v) {
  assert(x.n == 11 && u != v);
  int p[9], n = 0;
  for (int i = 0; i < 11; i++) {
    assert(!x.single(i));
    if (i != u && i != v)
      p[n++] = i;
  }
  assert(n == 9);
  Board b(9);
  int upper = x.s[u] + x.s[v] + 2 * x.freeMove(u, v);
  for (int i = 0; i < 9; i++) {
    b.s[i] = x.s[p[i]];
    for (int j = 0; j < i; j++)
      if (x.freeMove(p[i], p[j]))
        b.flip(i, j);
    bool single = x.freeMove(p[i], u) != x.freeMove(p[i], v);
    upper += single;
  }
  assert(upper <= 0);
  for (int i = 0; i < 9; i++)
    assert(b.single(i) == (x.freeMove(p[i], u) != x.freeMove(p[i], v)));
  return b;
}

int tables, withdrawals, full;
long long entries;
void check(ifstream &input, const Board &x, string prefix) {
  string line, header, item;
  assert(getline(input, line));
  istringstream moves(line);
  assert(moves >> header && header == prefix);
  if (seen.size() > 900000) {
    entries += seen.size();
    seen.clear();
  }
  if (solved.size() > 800000)
    solved.clear();
  bool covered[11][11] = {};
  if (moves >> item && item == "direct") {
    assert(!(moves >> item));
    assert(solve(x));
    ++full;
    return;
  }
  ++tables;
  do {
    assert(item.size() == 6);
    int p = digit(item[0]), q = digit(item[1]);
    assert(p < q && !covered[p][q]);
    covered[p][q] = true;
    Board y = x;
    y.play(p, q, 1);
    int i = digit(item[2]), j = digit(item[3]);
    assert(i < j);
    y.play(i, j, -1);
    if (item.substr(4) == "--") {
      check(input, y, prefix + item.substr(0, 4));
    } else {
      auto z = project(y, digit(item[4]), digit(item[5]));
      if (!solve(z)) {
        fprintf(stderr, "Failed %s/%s\n", prefix.c_str(), item.c_str());
        abort();
      }
      ++withdrawals;
    }
  } while (moves >> item);
  for (int i = 0; i < 11; i++)
    for (int j = i + 1; j < 11; j++)
      assert(x.freeMove(i, j) == covered[i][j]);
}

int main() {
  Board x(11);
  for (int i = 0; i < 11; i++)
    x.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 8; i++)
    x.play(0, i, i <= 3 ? 1 : -1);
  x.s[0] = 2;
  x.play(1, 2, 1);
  x.play(3, 4, 1);
  x.play(9, 10, -1);
  x.play(1, 3, 1);
  x.play(1, 5, -1);
  ifstream input("tree334.txt");
  check(input, x, "15");
  string tail;
  assert(!(input >> tail) && input.eof());
  printf("Verified %d tables, %d withdrawals, %d direct. Entries %lld, "
         "calls %lld, fixed replies %lld\n", tables, withdrawals, full,
         entries + (long long)seen.size(), trials, fixedResponses);
}

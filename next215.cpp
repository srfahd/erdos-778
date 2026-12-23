#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <string>

int label(char c) {
  assert(('0' <= c && c <= '9') || c == 'A');
  return c == 'A' ? 10 : c - '0';
}

Board start213(string s) {
  Board b(11);
  for (int i = 0; i < 11; i++)
    b.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 6; i++)
    b.play(0, i, i <= 2 ? 1 : -1);
  b.s[0] = 2;
  b.play(1, 2, 1);
  for (int i = 0; i < int(s.size()); i += 2)
    b.play(label(s[i]), label(s[i + 1]), i % 4 ? -1 : 1);
  return b;
}

bool close213(const Board &x) {
  Option replies[Board::maxMoves];
  int m = choices(x, replies, true);
  for (int i = 0; i < m; i++)
    replies[i].priority = abs(x.s[replies[i].i] - x.s[replies[i].j]);
  sort(replies, replies + m);
  for (int i = 0; i < m; i++) {
    Board y = x;
    y.play(replies[i].i, replies[i].j, -1);
    if (goal(y, 4))
      return true;
  }
  return false;
}

#include <sstream>

Board project(const Board &x, int u, int v) {
  assert(x.n == 11 && u != v);
  int p[9], n = 0, upper = x.s[u] + x.s[v] + 2 * x.freeMove(u, v);
  for (int i = 0; i < 11; i++) {
    assert(!x.single(i));
    if (i != u && i != v)
      p[n++] = i;
  }
  assert(n == 9);
  Board b(9);
  for (int i = 0; i < 9; i++) {
    b.s[i] = x.s[p[i]];
    for (int j = 0; j < i; j++)
      if (x.freeMove(p[i], p[j]))
        b.flip(i, j);
    upper += (x.freeMove(p[i], u) != x.freeMove(p[i], v));
  }
  for (int i = 0; i < 9; i++)
    assert(b.single(i) == (x.freeMove(p[i], u) != x.freeMove(p[i], v)));
  assert(upper <= 0);
  return b;
}

int direct, total;

void test215(string suffix, int skip = -1, string extra = "") {
  Board x = start213("1756" + suffix);
  bool used[11][11] = {};
  istringstream words(extra);
  string w;
  while (words >> w) {
    assert(w.size() == 2);
    int i = label(w[0]), j = label(w[1]);
    assert(i < j && x.freeMove(i, j) && !used[i][j]);
    used[i][j] = true;
  }
  int checked = 0;
  for (int i = 0; i < 11; i++)
    for (int j = i + 1; j < 11; j++)
      if (x.freeMove(i, j)) {
        ++total;
        if (i == skip || j == skip || used[i][j])
          continue;
        Board y = x;
        y.play(i, j, 1);
        if (!close213(y)) {
          fprintf(stderr, "Failed at %s %X%X\n", suffix.c_str(), i, j);
          abort();
        }
        ++direct;
        ++checked;
      }
  printf("%s checked %d\n", suffix.c_str(), checked);
}

int main() {
  test215("18451513", -1, "14 16 19 1A 34 36");
  test215("18451513191A", -1, "14 16 34 36");
  test215("184515131416", -1, "19 1A 36");
  test215("184515131416191A", -1, "36");
  test215("184515133436", -1, "16");
  test215("18451513191A3436", -1, "16");
  test215("1845151334361614", -1, "19 1A");
  test215("1845151334361614191A");

  for (string line : {"2536", "5736", "5836"}) {
    Board x = start213("1756" + line);
    for (int v = 1; v < 11; ++v)
      if (x.freeMove(v, 6) && v != 4) {
        string move;
        move += "0123456789A"[min(v, 6)];
        move += "0123456789A"[max(v, 6)];
        test215(line + move + "46");
      }
  }
  for (string line : {"2636", "6736", "6836"}) {
    test215("1516" + line, 6);
    Board x = start213("17561516" + line);
    for (int v = 1; v < 11; ++v)
      if (x.freeMove(v, 6) && v != 4) {
        string move;
        move += "0123456789A"[min(v, 6)];
        move += "0123456789A"[max(v, 6)];
        test215("1516" + line + move + "46");
      }
  }
  test215("15163646", 6);

  for (string line :
       {"1536", "2536", "5736", "5836", "15162636", "15166736", "15166836"})
    test215(line + "4635", 3);

  Board b = start213("175635463626");
  assert(solve(project(b, 3, 5)));
  printf("Direct %d total %d withdrawal entries %zu calls %lld fixed replies "
         "%lld\n",
         direct, total, seen.size(), trials, fixedResponses);
}

#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <sstream>
#include <string>

int label(char c) {
  assert(('0' <= c && c <= '9') || c == 'A');
  return c == 'A' ? 10 : c - '0';
}

Board start378() {
  Board b(11);
  for (int i = 0; i < 11; i++)
    b.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 8; i++)
    b.play(0, i, i <= 3 ? 1 : -1);
  b.s[0] = 2;
  b.play(1, 2, 1);
  b.play(9, 10, 1);
  b.play(7, 8, -1);
  return b;
}

bool close378(const Board &x) {
  Option replies[Board::maxMoves];
  int m = choices(x, replies, true);
  for (int j = 0; j < m; ++j) {
    Board y = x;
    y.play(replies[j].i, replies[j].j, -1);
    if (goal(y, 4))
      return true;
  }
  return false;
}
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

struct Stage {
  string history, replies;
};

const Stage stages[] = {
    {"47586889",
     "090A47 0A0947 131547 141857 151347 161547 171856 191347 1A1347 "
     "231347 241857 251847 261547 271856 291547 2A0A47 341857 350A47 "
     "361347 371856 381847 390947 3A0947 451857 461857 480947 491857 "
     "4A1857 560956 570A57 590947 5A0A47 673835 690947 6A0947 791856 "
     "7A1856 "},
    {"475868891828",
     "090A47 0A1547 131547 143857 151347 161347 173856 191547 1A1547 "
     "231347 243857 250A47 261347 271515 291547 2A0947 343857 350947 "
     "361347 371356 381347 390947 3A0A47 451357 463857 481347 491456 "
     "4A3857 560956 570A57 590947 5A0A47 671525 690947 6A0A47 791456 "
     "7A1515 8A1A47 "},
    {"475868898A18",
     "090A56 0A1547 130947 142857 150A47 160947 171A56 190A47 1A0947 "
     "230947 242857 252347 260947 272856 282A47 290947 2A1547 342857 "
     "350947 360947 372356 380A47 390947 3A0A47 452357 462525 480947 "
     "492525 4A2857 560956 570957 590959 5A0A47 672525 690947 6A0947 "
     "790A56 7A2856 "},
};

int main() {
  int direct = 0, later = 0, exits = 0;
  for (string line : {"1345", "1458", "1758", "1958", "3458", "3758", "3958",
                      "4567", "4758", "4958", "7958"}) {
    Board x = start378();
    x.play(label(line[0]), label(line[1]), 1);
    x.play(label(line[2]), label(line[3]), -1);
    for (int i = 0; i < 11; i++)
      for (int j = i + 1; j < 11; j++)
        if (x.freeMove(i, j)) {
          Board y = x;
          y.play(i, j, 1);
          if (line[1] == '7' || line[0] == '7') {
            if (j == 8 || i == 8) {
              if (line == "4758" && i == 6)
                continue;
              y.play(i == 6 ? 4 : 6, 8, -1);
              ++exits;
              for (int k = 0; k < 11; k++)
                for (int l = k + 1; l < 11; l++)
                  if (y.freeMove(k, l)) {
                    Board z = y;
                    z.play(k, l, 1);
                    assert(close378(z));
                    ++later;
                  }
              continue;
            }
          }
          assert(close378(y));
          ++direct;
        }
    printf("%s %d %d %d fixed %lld\n", line.c_str(), direct, exits, later,
           fixedResponses);
    fflush(stdout);
  }
  assert(direct == 434 && exits == 27 && later == 1080);
  int count = 0;
  for (const auto &stage : stages) {
    Board x = start378();
    for (int i = 0; i < int(stage.history.size()); i += 2)
      x.play(label(stage.history[i]), label(stage.history[i + 1]),
             i % 4 ? -1 : 1);
    bool used[11][11] = {};
    if (stage.history == "47586889")
      used[1][8] = used[2][8] = used[8][10] = true;
    istringstream words(stage.replies);
    string w;
    while (words >> w) {
      assert(w.size() == 6);
      int i = label(w[0]), j = label(w[1]);
      assert(i < j && !used[i][j]);
      used[i][j] = true;
      Board y = x;
      y.play(i, j, 1);
      y.play(label(w[2]), label(w[3]), -1);
      if (!solve(project(y, label(w[4]), label(w[5])))) {
        fprintf(stderr, "Failed at %s %s\n", stage.history.c_str(), w.c_str());
        abort();
      }
      ++count;
    }
    for (int i = 0; i < 11; i++)
      for (int j = i + 1; j < 11; j++)
        assert(used[i][j] == x.freeMove(i, j));
    printf("Stage %s exits %d entries %zu calls %lld fixed replies %lld\n",
           stage.history.c_str(), count, seen.size(), trials, fixedResponses);
    fflush(stdout);
  }
  assert(count == 113);
}

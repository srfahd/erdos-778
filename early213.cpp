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

struct Line213 {
  string history;
  int except;
};

const Line213 lines213[] = {
    {"13560745", 0}, {"13561445", 5}, {"13561745", 1}, {"13562345", 0},
    {"13562445", 5}, {"13562745", 0}, {"13563445", 5}, {"13563745", 0},
    {"13564546", 6}, {"13564745", 5}, {"17560745", 0}, {"17560845", 0},
    {"17561516", 6}, {"17561845", 1}, {"17562345", 0}, {"17562536", 6},
    {"17562745", 0}, {"17562845", 0}, {"17563445", 5}, {"17563745", 0},
    {"17563845", 0}, {"17565736", 6}, {"17565836", 6}};

int main(int argc, char **argv) {
  int direct = 0, pending = 0;
  for (auto line : lines213) {
    if (argc > 1 && line.history.substr(0, 2) != argv[1])
      continue;
    Board x = start213(line.history);
    int count = 0;
    for (int i = 0; i < 11; i++)
      for (int j = i + 1; j < 11; j++)
        if (x.freeMove(i, j)) {
          ++count;
          if ((line.except >= 5 && (i == line.except || j == line.except)) ||
              (line.except == 1 && i == 1 && j == 5)) {
            ++pending;
            continue;
          }
          Board y = x;
          y.play(i, j, 1);
          assert(close213(y));
          ++direct;
        }
    assert(count == 44);
    printf("%s direct %d pending %d fixed %lld\n", line.history.c_str(), direct,
           pending, fixedResponses);
    fflush(stdout);
  }
  assert(direct);
}

#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <sstream>
#include <string>

int digit(char c) {
  assert(('0' <= c && c <= '9') || c == 'A');
  return c == 'A' ? 10 : c - '0';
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
  if (u == 9 && v == 10)
    assert(upper <= 0);
  else {
    assert(u == 0 && (v == 1 || v == 2) && !x.freeMove(u, v));
    for (int i : {u, v})
      assert(x.s[i] + countBits(x.a[i]) <= 4);
  }
  return b;
}

void round317(Board &x, string moves) {
  assert(moves.size() == 4 && moves[0] < moves[1] && moves[2] < moves[3]);
  x.play(digit(moves[0]), digit(moves[1]), 1);
  x.play(digit(moves[2]), digit(moves[3]), -1);
}

bool finish317(const Board &b, bool quick = false) {
  ++trials;
  Key k = b.key(true);
  auto it = seen.find(k);
  if (it != seen.end() && (it->second != NeedPlay || quick))
    return it->second == Passed;
  if (it == seen.end()) {
    int lo = 30, hi = -30;
    for (int i = 0; i < b.n; i++) {
      int upper = b.s[i] + countBits(b.a[i]) + b.single(i);
      lo = min(lo, upper);
      hi = max(hi, upper);
    }
    if (max(hi, 4) + lo <= 0 || goal(b, 4)) {
      seen[k] = Passed;
      return true;
    }
    seen[k] = NeedPlay;
  }
  if (quick || *max_element(b.s, b.s + b.n) > 4)
    return false;
  Option rs[Board::maxMoves], bs[Board::maxMoves];
  int n = choices(b, rs, false);
  if (!n)
    return false;
  for (int i = 0; i < n; i++) {
    Board x = b;
    x.play(rs[i].i, rs[i].j, 1);
    int m = choices(x, bs, true);
    auto weight = [&](int v) {
      int d = x.s[v], tight = 0, near = 0;
      for (int j = 0; j < x.n; ++j)
        if ((x.a[v] >> j) & 1) {
          tight += x.s[j] == -2;
          near += x.s[j] == -1;
        }
      if (d >= 5)
        return 500000;
      if (d <= -3)
        return 300000;
      if (d == -2)
        return 100000 + 100 * countBits(x.a[v]);
      if (d == -1)
        return 20000 + 2000 * tight + near;
      if (!d)
        return 8000 + 2000 * tight + near;
      return d * 400;
    };
    for (int j = 0; j < m; ++j)
      bs[j].priority =
          weight(bs[j].i) + (bs[j].i != bs[j].j ? weight(bs[j].j) : 0);
    sort(bs, bs + m);
    bool ok = false;
    for (int pass = 0; pass < 2 && !ok; pass++)
      for (int j = 0; j < (pass ? min(m, 3) : m) && !ok; j++) {
        Board y = x;
        y.play(bs[j].i, bs[j].j, -1);
        ok = finish317(y, pass == 0);
      }
    if (!ok) {
      seen[k] = Unknown;
      return false;
    }
  }
  seen[k] = Passed;
  return true;
}

struct Stage {
  string history, replies, outstanding;
};
const Stage stages[] = {
    {"1315251623263637",
     "0924 0A24 1756 1817 1917 1A17 2427 2867 2924 2A24 3427 3567 "
     "3867 3927 3A27 4517 4624 4724 4817 4917 4A17 5624 5724 5817 "
     "5917 5A17 6827 6917 6A17 7824 7924 7A24 8917 8A17 ",
     "27 67"},
    {"13152516232636372728",
     "0917 0A17 1718 1856 1917 1A17 2435 2924 2A24 3435 3568 3934 "
     "3A34 4517 4624 4718 4824 4917 4A17 5624 5718 5824 5917 5A17 "
     "6738 6918 6A18 7824 7918 7A18 8924 8A24 ",
     "38 68"},
    {"131525162326363727283834",
     "0917 0A17 1745 1845 1917 1A17 2456 2924 2A24 3546 3935 3A35 "
     "4524 4635 4735 4835 4917 4A17 5624 5724 5824 5917 5A17 6917 "
     "6A17 7824 7917 7A17 8918 8A18 ",
     "67 68"},
    {"1315251623263637272838346724",
     "0918 0A18 1718 1835 1917 1A17 2918 2A18 3935 3A35 4535 4635 "
     "4735 4835 4935 4A35 5618 5718 5835 5917 5A17 6835 6918 6A18 "
     "7835 7918 7A18 8935 8A35 ",
     "35"},
    {"131525162326363727286835",
     "0924 0A24 1817 1917 1A17 2457 2924 2A24 3438 3924 3A24 4524 "
     "4617 4724 4817 4917 4A17 5624 5724 5824 5924 5A24 6724 6917 "
     "6A17 7824 7924 7A24 8917 8A17 ",
     "17 38"},
    {"1315251623263637272868353824",
     "0917 0A17 1734 1817 1917 1A17 2917 2A17 3934 3A34 4534 4617 "
     "4734 4817 4917 4A17 5634 5734 5834 5934 5A34 6734 6917 6A17 "
     "7834 7934 7A34 8917 8A17 ",
     "34"},
    {"1315251623263637272868351718",
     "0924 0A24 1924 1A24 2458 2924 2A24 3438 3924 3A24 4524 4624 "
     "4724 4824 4924 4A24 5624 5724 5824 5924 5A24 6724 6924 6A24 "
     "7824 7924 7A24 8924 8A24 ",
     "38"},
    {"13152516232636376728",
     "0934 0A34 1718 1917 1A17 2427 2738 2924 2A24 3435 3934 3A34 "
     "4534 4618 4718 4827 4917 4A17 5634 5734 5834 5918 5A18 6834 "
     "6918 6A18 7834 7918 7A18 8927 8A27 ",
     "18 35 38"},
    {"131525162326363767281835",
     "0917 0A17 1917 1A17 2417 2724 2917 2A17 3417 3917 3A17 4517 "
     "4617 4717 4817 4917 4A17 5617 5717 5817 5917 5A17 6817 6917 "
     "6A17 7817 7917 7A17 8917 8A17 ",
     "17 38"},
    {"1315251623263637672818351719",
     "2724 2924 2A24 3438 3938 3A38 461A 471A 481A 491A 4A1A 561A "
     "571A 581A 591A 5A1A 681A 691A 6A1A 781A 791A 7A1A 891A 8A1A ",
     "09 0A 1A 24 38 45"},
    {"1315251623263637672818353817",
     "0934 0A34 1934 1A34 2427 2924 2A24 3457 3934 3A34 4527 4624 "
     "4727 4824 4924 4A24 5627 5734 5827 5927 5A27 6824 6924 6A24 "
     "7827 7927 7A27 8924 8A24 ",
     "27"},
    {"131525162326363767283538",
     "0918 0A18 1718 1917 1A17 2418 2718 2917 2A17 3418 3918 3A18 "
     "4517 4617 4717 4818 4917 4A17 5617 5717 5818 5917 5A17 6818 "
     "6917 6A17 7818 7917 7A17 8918 8A18 ",
     "18"},
    {"1315251623263637672835381817",
     "0934 0A34 1934 1A34 2427 2924 2A24 3478 3934 3A34 4524 4624 "
     "4727 4827 4924 4A24 5624 5727 5827 5924 5A24 6827 6924 6A24 "
     "7834 7927 7A27 8927 8A27 ",
     "27"},
    {"131525162326363767283835",
     "0934 0A34 1718 1917 1A17 2427 2924 2A24 3458 3934 3A34 4534 "
     "4618 4718 4827 4917 4A17 5634 5734 5834 5934 5A34 6827 6918 "
     "6A18 7834 7918 7A18 8927 8A27 ",
     "18 27"},
    {"1315251623263637672838352724",
     "0918 0A18 1718 1834 1917 1A17 2918 2A18 3934 3A34 4534 4618 "
     "4718 4834 4917 4A17 5634 5734 5834 5934 5A34 6834 6918 6A18 "
     "7834 7918 7A18 8934 8A34 ",
     "34"},
};
Board initial(string moves, string first = "149A") {
  Board x(11);
  for (int i = 0; i < 11; i++)
    x.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 8; i++)
    x.play(0, i, i <= 3 ? 1 : -1);
  x.s[0] = 2;
  x.play(1, 2, 1);
  round317(x, first);
  for (int i = 0; i < int(moves.size()); i += 4)
    round317(x, moves.substr(i, 4));
  return x;
}

int main() {
  int count = 0;
  for (auto s : stages) {
    Board x = initial(s.history);
    bool visited[11][11] = {};
    auto mark = [&](const string &w) {
      int i = digit(w[0]), j = digit(w[1]);
      assert(i < j && x.freeMove(i, j) && !visited[i][j]);
      visited[i][j] = true;
    };
    istringstream ordinary(s.replies), exceptions(s.outstanding);
    string w;
    while (ordinary >> w) {
      mark(w);
      Board y = x;
      round317(y, w);
      assert(w[3] < '9' || w.substr(2) == "1A");
      assert(solve(project(y, 9, 10)));
      ++count;
    }
    while (exceptions >> w) {
      assert(w.size() == 2);
      mark(w);
    }
    for (int i = 0; i < 11; i++)
      for (int j = i + 1; j < 11; j++)
        assert(visited[i][j] == x.freeMove(i, j));
    printf("Stage %s exits %d entries %zu calls %lld\n", s.history.c_str(),
           count, seen.size(), trials);
    fflush(stdout);
  }
  seen.clear();
  Board x = initial(stages[2].history);
  assert(x.s[7] == x.s[8]);
  for (int j = 0; j < 11; j++)
    if (j != 7 && j != 8)
      assert(x.freeMove(j, 7) == x.freeMove(j, 8));
  auto strong = [](int stage, string move, int v) {
    Board y = initial(stages[stage].history);
    round317(y, move);
    if (!finish317(project(y, 0, v))) {
      fprintf(stderr, "Failed at %d %s\n", stage, move.c_str());
      abort();
    }
  };
  strong(3, "3546", 2);
  strong(5, "3456", 2);
  strong(6, "3845", 1);
  strong(9, "0945", 1);
  strong(9, "0A09", 1);
  strong(9, "1A09", 1);
  strong(9, "2409", 1);
  strong(9, "3809", 1);
  strong(9, "4556", 1);
  strong(10, "2745", 1);
  strong(12, "2748", 1);
  strong(14, "3456", 2);
  printf("Strong 12 entries %zu calls %lld fixed replies %lld\n", seen.size(),
         trials, fixedResponses);
}

#define ELEVEN_BOUND
#define ORDER_19_TIES
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <sstream>
#include <string>

int digit(char c) {
  assert(('0' <= c && c <= '9') || c == 'A');
  return c == 'A' ? 10 : c - '0';
}

Board project(const Board &x, int u, int v) {
  assert(x.n == 11 && u != v && !x.freeMove(u, v));
  int p[9], n = 0, upper = x.s[u] + x.s[v];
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
    assert(u == 0 && (v == 1 || v == 2));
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
    {"",
     "1A15 2324 2516 2615 2715 2815 3516 3615 3715 3815 4516 4615 "
     "4715 4815 5615 5715 5815 591A 5A1A 6715 6815 691A 6A1A 7815 "
     "791A 7A1A 891A 8A1A ",
     "09 0A 15 16 17 18 24 29 2A 34 39 3A 49 4A"},
    {"1516",
     "1746 1846 1A17 2317 2417 2517 2617 2717 2817 291A 2A1A 3417 "
     "3517 3617 3717 3817 391A 3A1A 4517 4718 4817 491A 4A1A 5617 "
     "5717 5817 591A 5A1A 6718 6817 691A 6A1A 7817 791A 7A1A 891A "
     "8A1A ",
     "09 0A 46"},
    {"15164623",
     "2417 2517 2617 2717 2817 291A 2A1A 3417 3517 3617 3717 3817 "
     "391A 3A1A 4517 4717 4817 491A 4A1A 5617 5717 5817 591A 5A1A "
     "6717 6817 691A 6A1A 7817 791A 7A1A 891A 8A1A ",
     "09 0A 17 18 1A"},
    {"151646231718",
     "241A 251A 261A 271A 281A 291A 2A1A 341A 351A 361A 371A 381A "
     "391A 3A1A 451A 471A 481A 491A 4A1A 561A 571A 581A 591A 5A1A "
     "671A 681A 691A 6A1A 781A 791A 7A1A 891A 8A1A ",
     "09 0A 1A"},
    {"151646231A17",
     "2418 2518 2618 2718 2818 3418 3518 3618 3718 3818 4518 4718 "
     "4818 5618 5718 5818 6718 6818 7818 ",
     "09 0A 18 29 2A 39 3A 49 4A 59 5A 69 6A 79 7A 89 8A"},
    {"2425",
     "1615 1715 1815 1A15 2315 2615 2715 2815 3415 3515 3615 3715 "
     "3815 391A 3A1A 4515 4615 4715 4815 491A 4A1A 5615 5715 5815 "
     "591A 5A1A 6715 6815 691A 6A1A 7815 791A 7A1A 891A 8A1A ",
     "09 0A 15 29 2A"},
    {"24251516",
     "1A17 2317 2718 2817 3417 3517 3617 3717 3817 391A 3A1A 4517 "
     "4617 4717 4817 491A 4A1A 5617 5717 5817 591A 5A1A 6718 6817 "
     "691A 6A1A 7817 791A 7A1A 891A 8A1A ",
     "09 0A 17 18 26 29 2A"},
    {"242515161718",
     "1A34 2326 2628 271A 2826 291A 2A1A 341A 351A 3623 371A 3823 "
     "391A 3A1A 451A 461A 471A 481A 491A 4A1A 561A 571A 581A 591A "
     "5A1A 671A 691A 6A1A 781A 791A 7A1A 891A 8A1A ",
     "09 0A 68"},
    {"2425151617186835",
     "1A45 2326 2628 271A 2826 291A 2A1A 361A 371A 381A 391A 3A1A "
     "451A 461A 471A 481A 491A 4A1A 561A 571A 581A 591A 5A1A 671A "
     "691A 6A1A 781A 791A 7A1A 891A 8A1A ",
     "09 0A 34"},
    {"24251516171868353423",
     "261A 271A 281A 291A 2A1A 361A 371A 381A 391A 3A1A 451A 461A "
     "471A 481A 491A 4A1A 561A 571A 581A 591A 5A1A 671A 691A 6A1A "
     "781A 791A 7A1A 891A 8A1A ",
     "09 0A 1A"},
    {"242515162627",
     "1817 1A17 2317 2817 3417 3517 3617 3717 3817 391A 3A1A 4517 "
     "4617 4717 4817 491A 4A1A 5617 5717 5817 591A 5A1A 6717 6817 "
     "691A 6A1A 7817 791A 7A1A 891A 8A1A ",
     "09 0A 17 29 2A"},
    {"2425151626271718",
     "1A28 2328 3423 3523 3623 3723 3834 391A 3A1A 451A 461A 471A "
     "481A 491A 4A1A 561A 571A 581A 591A 5A1A 671A 681A 691A 6A1A "
     "781A 791A 7A1A 891A 8A1A ",
     "09 0A 28 29 2A"},
    {"24251516262717182823",
     "341A 351A 361A 371A 381A 391A 3A1A 451A 461A 471A 481A 491A "
     "4A1A 561A 571A 581A 591A 5A1A 671A 681A 691A 6A1A 781A 791A "
     "7A1A 891A 8A1A ",
     "09 0A 1A 29 2A"},
};
const string blue[] = {
    "686868686868686868686868686868686868686868686868686868"
    "686868686868686868686868686868686868686868686868686868"
    "686868686868686868686868686868686868686868686868686868",
    "565856584556564539562A45452656565656564528455656095626"
    "5656575626565756565626560A2645564556565656564556565645"
    "565645565656565626565656564556565645455626565645094526",
    "454645363645344534452A450A3445454545454529454545094534"
    "472A460A34344534340A2948093434453445454545453445454534"
    "344529453434093434454545453445454534094529454534093434",
    "784778272778787827372778273727782778787837782778277827"
    "674778472767786778472767277927672778786778672778787867"
    "787867786778677847786778672778787867677847787867476727",
    "787847782778277827783778272778787827377827787827272737"
    "786778674778787867674778472767786778787867786778677827"
    "67784778786747672778786778677867782747672767782727277A",
};
Board initial(string moves) {
  Board x(11);
  for (int i = 0; i < 11; i++)
    x.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 8; i++)
    x.play(0, i, i <= 3 ? 1 : -1);
  x.s[0] = 2;
  x.play(1, 2, 1);
  round317(x, "199A");
  round317(x, "1314");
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
  int rows[] = {0, 2, 3, 4};
  for (int i = 0; i < 5; i++) {
    int index[] = {3, 9, 12, 4, 4};
    Board x = initial(stages[index[i]].history);
    assert(blue[i].size() == 162);
    for (int code = 0; code < 81; code++) {
      Board y = x;
      int h = code;
      for (int j : rows) {
        int state = h % 3;
        h /= 3;
        if (state) {
          y.play(j, 9, state == 1 ? 1 : -1);
          y.play(j, 10, state == 1 ? -1 : 1);
        }
      }
      round317(y, string(i < 3    ? "1A"
                         : i == 3 ? "59"
                                  : "5A") +
                      blue[i].substr(2 * code, 2));
      if (!finish317(project(y, 0, i == 2 ? 2 : 1))) {
        fprintf(stderr, "Failed %d %d\n", i, code);
        abort();
      }
    }
    printf("Group %d entries %zu calls %lld fixed replies %lld\n", i,
           seen.size(), trials, fixedResponses);
    fflush(stdout);
  }
}

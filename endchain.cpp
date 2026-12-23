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
     "1A17 2317 2417 2517 2617 2817 291A 2A1A 3417 3517 3617 3817 "
     "391A 3A1A 4517 4717 4817 491A 4A1A 5617 5717 5817 591A 5A1A "
     "6717 6817 691A 6A1A 7817 791A 7A1A 891A 8A1A ",
     "09 0A 17 18 37"},
    {"1718",
     "1A78 2334 241A 251A 261A 291A 2A1A 3436 351A 3634 391A 3A1A "
     "451A 471A 481A 491A 4A1A 561A 571A 581A 591A 5A1A 671A 681A "
     "691A 6A1A 781A 791A 7A1A 891A 8A1A ",
     "09 0A 28 37 38"},
    {"1817",
     "1A37 2324 241A 251A 261A 281A 291A 2A1A 341A 351A 361A 381A "
     "391A 3A1A 451A 471A 481A 491A 4A1A 561A 571A 581A 591A 5A1A "
     "671A 681A 691A 6A1A 781A 791A 7A1A 891A 8A1A ",
     "09 0A 37"},
    {"3738",
     "1A17 2317 2417 2517 2617 291A 2A1A 3417 3517 3617 391A 3A1A "
     "4517 4717 4817 491A 4A1A 5617 5717 5817 591A 5A1A 6717 6817 "
     "691A 6A1A 7817 791A 7A1A 891A 8A1A ",
     "09 0A 17 18 28"},
    {"17182838",
     "1A78 2324 2426 251A 2624 291A 2A1A 341A 351A 361A 391A 3A1A "
     "451A 471A 481A 491A 4A1A 561A 571A 581A 591A 5A1A 671A 681A "
     "691A 6A1A 781A 791A 7A1A 891A 8A1A ",
     "09 0A 37"},
    {"17183738",
     "1A28 2324 241A 251A 261A 291A 2A1A 341A 351A 361A 391A 3A1A "
     "451A 471A 481A 491A 4A1A 561A 571A 581A 591A 5A1A 671A 681A "
     "691A 6A1A 781A 791A 7A1A 891A 8A1A ",
     "09 0A 28"},
    {"17183837",
     "1A78 2334 241A 251A 261A 291A 2A1A 3436 351A 3634 391A 3A1A "
     "451A 471A 481A 491A 4A1A 561A 571A 581A 591A 5A1A 671A 681A "
     "691A 6A1A 781A 791A 7A1A 891A 8A1A ",
     "09 0A 28"},
    {"18173738",
     "1A78 2334 241A 251A 261A 291A 2A1A 3436 351A 3634 391A 3A1A "
     "451A 471A 481A 491A 4A1A 561A 571A 581A 591A 5A1A 671A 681A "
     "691A 6A1A 781A 791A 7A1A 891A 8A1A ",
     "09 0A 28"},
    {"37382823",
     "2417 2517 2617 291A 2A1A 3417 3517 3617 391A 3A1A 4517 4717 "
     "4817 491A 4A1A 5617 5717 5817 591A 5A1A 6717 6817 691A 6A1A "
     "7817 791A 7A1A 891A 8A1A ",
     "09 0A 17 18 1A"},
    {"171837382823",
     "241A 251A 261A 291A 2A1A 341A 351A 361A 391A 3A1A 451A 471A "
     "481A 491A 4A1A 561A 571A 581A 591A 5A1A 671A 681A 691A 6A1A "
     "781A 791A 7A1A 891A 8A1A ",
     "09 0A 1A"},
    {"171838372823",
     "241A 251A 261A 291A 2A1A 341A 351A 361A 391A 3A1A 451A 471A "
     "481A 491A 4A1A 561A 571A 581A 591A 5A1A 671A 681A 691A 6A1A "
     "781A 791A 7A1A 891A 8A1A ",
     "09 0A 1A"},
    {"181737382823",
     "241A 251A 261A 291A 2A1A 341A 351A 361A 391A 3A1A 451A 471A "
     "481A 491A 4A1A 561A 571A 581A 591A 5A1A 671A 681A 691A 6A1A "
     "781A 791A 7A1A 891A 8A1A ",
     "09 0A 1A"},
};
const string exceptional[] = {
    "0978 0A78 2578 3578",
    "",
    "",
    "0978 0A78 3478 3578 3678 3978 3A78 497A 5978 697A 897A",
    "347A 357A 367A 397A 3A47 497A 597A 697A 797A 897A",
    "",
    "0978 0A7A 3467 3547 3647 3978 3A7A 4A79 5A79 6A79 8A79",
    "",
    "3479 3579 3679 397A 3A79 4A79 5A79 6A79 7A79 8A79",
    "0979 0A78 2478 2547 2647 2979 2A78 497A 5979 697A 897A",
    "247A 257A 267A 297A 2A79 497A 597A 697A 797A 897A",
    "",
    "097A 0A67 247A 257A 267A 347A 357A 367A 457A 478A 487A 497A 4A7A 567A "
    "578A 587A 597A 5A67 674A 687A 697A 6A47 787A 797A 897A 8A7A",
    "247A 257A 267A 347A 357A 367A 457A 476A 487A 497A 4A7A 567A 576A 587A "
    "597A 5A7A 674A 687A 697A 6A7A 786A 796A 7A8A 897A 8A7A",
    "",
    "0978 0A78",
    "",
    "",
    "0978 0A7A 2467 2547 2647 2978 2A7A 4A79 5A7A 6A79 8A79",
    "",
    "2479 2579 2679 297A 2A79 4A79 5A79 6A79 7A79 8A79",
    "0978 0A78",
    "",
    "",
    "0947 0A79 2479 2579 2679 3479 3579 3679 4579 4789 4879 4967 4A79 5679 "
    "5789 5879 5947 5A79 6749 6879 6947 6A79 7879 7A79 8979 8A79",
    "",
    "2479 2579 2679 3479 3579 3679 4579 4789 4879 4979 4A79 5679 5789 5879 "
    "5979 5A79 6789 6879 6979 6A79 7849 7989 7A89 8979 8A79",
    "097A 0A78 2478 2567 2678 297A 2A78 3478 3578 3678 397A 3A78 4567 5678 "
    "597A 5A78",
    "247A 257A 267A 297A 2A7A 347A 357A 367A 397A 3A78 457A 567A 578A 587A "
    "597A 5A7A 697A 797A 897A",
    "",
    "097A 0A7A 247A 257A 267A 347A 357A 367A 397A 3A78 457A 478A 487A 567A "
    "578A 587A 597A 5A7A 687A 697A 6A78 797A 897A",
    "247A 257A 267A 347A 357A 367A 397A 3A7A 457A 476A 487A 567A 576A 587A "
    "597A 5A7A 678A 687A 697A 6A7A 786A 796A 897A 8A7A",
    "",
    "0978 0A78",
    "",
    "",
    "097A 0A78 247A 257A 267A 297A 2A78 347A 357A 367A 457A 478A 487A 567A "
    "578A 587A 597A 5A67 687A 697A 6A78 797A 897A",
    "247A 257A 267A 297A 2A7A 347A 357A 367A 457A 476A 487A 567A 576A 587A "
    "597A 5A7A 678A 687A 697A 6A7A 786A 796A 897A 8A7A",
    "",
    "097A 0A7A 247A 257A 267A 347A 357A 367A 457A 470A 487A 567A 570A 587A "
    "597A 5A7A 670A 687A 697A 6A7A 780A 790A 897A 8A7A",
    "5979 5A7A 6979 6A7A 7969 7A6A 8979 8A7A",
    "597A 697A 798A 897A",
    "0978 0A78 5967 6978",
    "597A 697A 796A 897A",
    "",
    "0978 0A78",
    "",
    "",
    "0978 0A78 5978 6978",
    "597A 697A 796A 897A",
    "",
    "0978 0A78 5A78 6A78 8A79",
    "",
    "5A79 6A79 7A69 8A79",
    "0978 0A79 2467 2567 2678 2978 2A79 3467 3567 3678 3978 3A78 4579 5678 "
    "5978 5A79 6A78",
    "",
    "2479 2579 2679 2978 2A79 3479 3579 3679 3967 3A79 4579 5679 5789 5879 "
    "5978 5A79 6A79 7A79 8A79",
    "0978 0A78",
    "",
    "",
    "0967 0A79 2479 2579 2679 3479 3579 3679 3978 3A79 4579 4789 4879 5679 "
    "5789 5879 5967 5A79 6879 6978 6A79 7A79 8A79",
    "",
    "2479 2579 2679 3479 3579 3679 3979 3A79 4579 4789 4879 5679 5789 5879 "
    "5979 5A79 6789 6879 6979 6A79 7869 7A89 8979 8A79",
    "0978 0A78",
    "",
    "",
    "0978 0A78 5978 6978 897A",
    "597A 697A 796A 897A",
    "",
    "0978 0A78 5A78 6A78 8A79",
    "",
    "5A79 6A79 7A69 8A79",
    "0967 0A79 2479 2579 2679 2978 2A79 3479 3579 3679 4579 4789 4879 5679 "
    "5789 5879 5967 5A79 6879 6978 6A79 7A79 8A79",
    "",
    "2479 2579 2679 2979 2A79 3479 3579 3679 4579 4789 4879 5679 5789 5879 "
    "5979 5A79 6789 6879 6979 6A79 7869 7A89 8979 8A79",
    "0978 0A78 5A78 6A78 8A79",
    "",
    "5A79 6A79 7A69 8A79",
    "0979 0A79 2479 2579 2679 3479 3579 3679 4579 4709 4879 5679 5709 5879 "
    "5979 5A79 6709 6879 6979 6A79 7809 7A09 8979 8A79",
    "5A79 6A79 7A69 8A79",
    "5979 5A7A 6979 6A7A 7969 7A6A 8979 8A7A",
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
  round317(x, "1516");
  round317(x, "4627");
  for (int i = 0; i < int(moves.size()); i += 4)
    round317(x, moves.substr(i, 4));
  return x;
}

bool both(const Board &b, bool quick = false) {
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
    if (hi + lo <= 0 || goal(b, 2) || goal(b, 4)) {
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
      if (d >= 3)
        return 40000;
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
        ok = both(y, pass == 0);
      }
    if (!ok) {
      seen[k] = Unknown;
      return false;
    }
  }
  seen[k] = Passed;
  return true;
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
  auto split = [](Board y, int code) {
    for (int j : {0, 2, 3, 4}) {
      int state = code % 3;
      code /= 3;
      if (state) {
        y.play(j, 9, state == 1 ? 1 : -1);
        y.play(j, 10, state == 1 ? -1 : 1);
      }
    }
    return y;
  };
  for (int i = 9; i <= 11; i++)
    for (int c = 0; c < 81; c++) {
      Board x = split(initial(stages[i].history), c);
      round317(x, i == 9 ? "1A68" : "1A67");
      assert(finish317(project(x, 0, 1)));
    }
  printf("Three groups entries %zu calls %lld fixed replies %lld\n",
         seen.size(), trials, fixedResponses);
  fflush(stdout);
  static_assert(sizeof(exceptional) / sizeof(exceptional[0]) == 81);
  int direct = 0, removed = 0, transpose = 0;
  for (int c = 0; c < 81; c++) {
    Board x = split(initial("373828231A17"), c);
    bool used[11][11] = {};
    istringstream input(exceptional[c]);
    string word;
    while (input >> word) {
      int i = digit(word[0]), j = digit(word[1]);
      assert(!used[i][j] && !(i == 1 && j == 8));
      used[i][j] = true;
      Board y = x;
      round317(y, word);
      assert(finish317(project(y, 0, 1)));
      ++removed;
    }
    for (int i = 0; i < 11; i++)
      for (int j = i + 1; j < 11; j++) {
        if (!x.freeMove(i, j) || used[i][j])
          continue;
        Board y = x;
        y.play(i, j, 1);
        if (i == 1 && j == 8) {
          Board z = split(initial("181737382823"), c);
          z.play(1, 10, 1);
          for (int k = 0; k < 11; k++)
            assert(y.s[k] == z.s[k] && y.a[k] == z.a[k]);
          ++transpose;
          continue;
        }
        if (i == 7 && (j == 9 || j == 10) && x.s[j] == -3)
          y.play(8, 19 - j, -1);
        else
          y.play(1, 8, -1);
        assert(y.n == 11 && both(y));
        ++direct;
      }
  }
  printf("Direct %d removed %d transposed %d entries %zu calls %lld fixed "
         "replies %lld\n",
         direct, removed, transpose, seen.size(), trials, fixedResponses);
}

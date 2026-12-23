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
  if (u != 0 || (v != 1 && v != 2))
    assert(upper <= 0);
  else {
    assert(!x.freeMove(u, v));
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
    {"1315",
     "0925 0A25 2356 2416 2617 2716 2816 2916 2A16 3416 3617 3716 "
     "3816 3916 3A16 4516 4616 4716 4816 4916 4A16 5916 5A16 6718 "
     "6817 6916 6A16 7816 7916 7A16 8916 8A16 ",
     "16 17 18 19 1A 25 35 56 57 58"},
    {"13155617",
     "1618 1918 1A18 2418 2518 2618 2723 2823 2918 2A18 3418 3518 "
     "3618 3723 3823 3918 3A18 4518 4618 4723 4823 4916 4A16 5723 "
     "5823 5918 5A18 6723 6823 6918 6A18 7823 7923 7A23 8923 8A23 ",
     "09 0A 18 23"},
    {"131556172327",
     "0918 0A18 1618 1834 1916 1A16 2418 2518 2618 2824 2918 2A18 "
     "3435 3536 3634 3834 3934 3A34 4518 4618 4725 4824 4916 4A16 "
     "5734 5824 5918 5A18 6725 6824 6918 6A18 7825 7925 7A25 8924 "
     "8A24 ",
     "37"},
    {"1315561723273738",
     "0918 0A18 1618 1835 1916 1A16 2418 2518 2618 2918 2A18 3435 "
     "3536 3634 3934 3A34 4518 4618 4728 4825 4916 4A16 5734 5834 "
     "5918 5A18 6728 6824 6918 6A18 7834 7925 7A25 8924 8A24 ",
     "28"},
    {"13152516",
     "0926 0A26 1718 1817 1917 1A17 2426 2726 2826 2926 2A26 3417 "
     "3517 3623 3718 3817 3917 3A17 4517 4623 4718 4817 4917 4A17 "
     "5623 5718 5817 5917 5A17 6723 6823 6917 6A17 7823 7917 7A17 "
     "8917 8A17 ",
     "23 26"},
    {"131525162627",
     "0957 0A57 1817 1917 1A17 2428 2928 2A28 3417 3517 3617 3723 "
     "3817 3917 3A17 4517 4617 4723 4817 4917 4A17 5617 5723 5817 "
     "5917 5A17 6723 6817 6917 6A17 7823 7917 7A17 8917 8A17 ",
     "17 23 28"},
    {"1315251626271718",
     "0928 0A28 1928 1A28 2428 2928 2A28 3423 3523 3623 3723 3823 "
     "3923 3A23 4523 4623 4723 4823 4923 4A23 5623 5723 5823 5923 "
     "5A23 6723 6823 6923 6A23 7823 7923 7A23 8923 8A23 ",
     "23 28"},
    {"1315251626272823",
     "1817 1917 1A17 3417 3517 3617 3724 3817 3917 3A17 4517 4617 "
     "4724 4817 4917 4A17 5617 5724 5817 5917 5A17 6724 6817 6917 "
     "6A17 7824 7924 7A24 8917 8A17 ",
     "09 0A 17 24 29 2A"},
    {"1315251626272328",
     "0924 0A24 1738 1837 1917 1A17 2435 2924 2A24 3435 3537 3637 "
     "3738 3837 3934 3A34 4517 4617 4717 4818 4917 4A17 5624 5724 "
     "5824 5917 5A17 6724 6824 6917 6A17 7917 7A17 8918 8A18 ",
     "78"},
    {"13152516262723287835",
     "0924 0A24 1718 1817 1917 1A17 2456 2924 2A24 3436 3724 3824 "
     "3924 3A24 4524 4617 4717 4817 4917 4A17 5624 5724 5824 5924 "
     "5A24 6724 6824 6917 6A17 7917 7A17 8917 8A17 ",
     "36"},
    {"131525162627232878353624",
     "0934 0A34 1718 1817 1917 1A17 2934 2A34 3734 3834 3934 3A34 "
     "4534 4617 4717 4818 4917 4A17 5634 5734 5834 5934 5A34 6717 "
     "6817 6917 6A17 7917 7A17 8917 8A17 ",
     "34"},
    {"1315251626272328783536243437",
     "0917 0A17 1817 1917 1A17 2917 2A17 3857 3938 3A38 4517 4617 "
     "4717 4817 4917 4A17 5617 5738 5817 5917 5A17 6717 6817 6917 "
     "6A17 7917 7A17 8917 8A17 ",
     "17"},
    {"13152516262717182328",
     "0924 0A24 1924 1A24 2438 2924 2A24 3435 3536 3635 3735 3934 "
     "3A34 4524 4624 4724 4824 4924 4A24 5624 5724 5824 5924 5A24 "
     "6724 6824 6924 6A24 7824 7924 7A24 8924 8A24 ",
     "38"},
    {"131525162627171823283835",
     "0924 0A24 1924 1A24 2436 2924 2A24 3436 3658 3758 3934 3A34 "
     "4524 4624 4724 4824 4924 4A24 5624 5724 5924 5A24 6724 6824 "
     "6924 6A24 7824 7924 7A24 8924 8A24 ",
     "58"},
    {"1315251626271718232838355836",
     "0924 0A24 1924 1A24 2467 2924 2A24 3437 3924 3A24 4524 4624 "
     "4724 4824 4924 4A24 5624 5724 5924 5A24 6724 6824 6924 6A24 "
     "7824 7924 7A24 8924 8A24 ",
     "37"},
    {"131525162326",
     "0924 0A24 1718 1817 1917 1A17 2427 2736 2836 2924 2A24 3427 "
     "3536 3735 3835 3927 3A27 4517 4624 4718 4817 4917 4A17 5624 "
     "5718 5817 5917 5A17 6728 6827 6924 6A24 7824 7918 7A18 8917 "
     "8A17 ",
     "36"},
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
      assert(w[3] < '9');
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
  auto same = [](Board x, Board y, string p) {
    for (int i = 0; i < 11; i++) {
      assert(x.s[i] == y.s[digit(p[i])]);
      for (int j = 0; j < 11; j++)
        assert(x.freeMove(i, j) == y.freeMove(digit(p[i]), digit(p[j])));
    }
  };
  same(initial("13151617"), initial("15161317"), "0123465789A");
  same(initial("131556171816"), initial("151613176718"), "0123467859A");
  same(initial("13152516262717182823"), initial("24152526161727281813"),
       "0124356789A");
  auto split = [](Board y, int code) {
    for (int j : {0, 2}) {
      int t = code % 3;
      code /= 3;
      if (t) {
        y.play(j, 9, t == 1 ? 1 : -1);
        y.play(j, 10, t == 1 ? -1 : 1);
      }
    }
    return y;
  };
  for (int c = 0; c < 3; c++) {
    Board s = split(initial(stages[3].history), c);
    round317(s, "2824");
    assert(solve(project(s, 5, 6)));
    ++count;
    if (c) {
      Board a = split(initial(stages[15].history), c);
      round317(a, c == 1 ? "363A" : "3639");
      assert(solve(project(a, 7, 8)));
      ++count;
    }
    Board b = split(initial(stages[7].history + "2429"), c);
    for (int i = 1; i < 11; i++)
      for (int j = i + 1; j < 11; j++) {
        if (!b.freeMove(i, j) || (i == 2 && j == 10))
          continue;
        Board y = b;
        y.play(i, j, 1);
        y.play(2, 10, -1);
        int u = 9, v = 10;
        if (i == 1) {
          assert(j >= 7 && j <= 10);
          u = j <= 8 ? 6 : 5;
          v = u + 1;
        }
        assert(solve(project(y, u, v)));
        ++count;
      }
  }
  printf("Ordinary %d entries %zu calls %lld\n", count, seen.size(), trials);
  fflush(stdout);
  seen.clear();
  for (int c = 0; c < 3; c++) {
    Board y = split(initial(stages[7].history + "2429"), c);
    Board r = split(initial(stages[7].history), c + 6);
    y.play(2, 10, 1);
    r.play(2, 4, 1);
    same(y, r, "0123456789A");
    if (c == 0)
      y.play(3, 5, -1);
    else
      y.play(1, 7, -1);
    assert(finish317(project(y, 0, 2)));
    y = split(initial(stages[11].history), c);
    round317(y, c == 0 ? "1745" : c == 1 ? "172A" : "1729");
    assert(finish317(project(y, 0, 2)));
    y = split(initial(stages[14].history), c);
    round317(y, c == 0 ? "3746" : c == 1 ? "371A" : "3719");
    assert(finish317(project(y, 0, 1)));
  }
  printf("Strong 9 entries %zu calls %lld fixed replies %lld\n", seen.size(),
         trials, fixedResponses);
}

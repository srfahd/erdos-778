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

// Optional rejection only. Test if Alice can commit to one or two high
// scores and a strict floor. The reader never accepts an exit on this basis.
bool reject213(Board b) {
  for (int t : {4, 6}) {
    Board a = b;
    bool ok = true;
    for (int j = 0; j < a.n; ++j) {
      a.s[j] += t - 2;
      if (a.s[j] < 0)
        ok = false;
    }
    if (!ok)
      continue;
    for (int i = 0; i < a.n; ++i) {
      if (b.s[i] >= t) {
        Board h = a;
        h.s[i] -= 2 * t - 2;
        if (h.fixed())
          return true;
      }
      for (int j = 0; j < i; ++j) {
        int slack = b.s[i] + b.s[j] - 2 * t + 2 - 2 * b.freeMove(i, j);
        if (slack < 0)
          continue;
        Board h = a;
        h.s[i] = slack;
        if (h.freeMove(i, j))
          h.flip(i, j);
        for (int u = 0; u < h.n; ++u)
          if (h.a[j] >> u & 1)
            h.flip(i, u);
        h.forget(j);
        if (h.fixed())
          return true;
      }
    }
  }
  return false;
}

bool verify213(const Board &b, bool quick = false) {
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
    if (hi + lo <= 0 || goal(b, 4) || goal(b, 2)) {
      seen[k] = Passed;
      return true;
    }
    seen[k] = NeedPlay;
  }
  if (quick || *max_element(b.s, b.s + b.n) > 4)
    return false;
  Option rs[Board::maxMoves], bs[Board::maxMoves];
  int n = choices(b, rs, false);
  for (int i = 0; i < n; i++) {
    Board x = b;
    x.play(rs[i].i, rs[i].j, 1);
    if (reject213(x)) {
      seen[k] = Unknown;
      return false;
    }
  }
  if (!n)
    return false;
  for (int i = 0; i < n; i++) {
    Board x = b;
    x.play(rs[i].i, rs[i].j, 1);
    int m = choices(x, bs, true);
    bool ok = false;
    for (int pass = 0; pass < 2 && !ok; pass++)
      for (int j = 0; j < m && !ok; j++) {
        Board y = x;
        y.play(bs[j].i, bs[j].j, -1);
        ok = verify213(y, pass == 0);
      }
    if (!ok) {
      seen[k] = Unknown;
      return false;
    }
  }
  seen[k] = Passed;
  return true;
}

struct Line213 {
  string history, exits, exceptions;
};

const Line213 parts213[] = {
    {"",
     "0807 0907 0A07 2325 2425 2625 2725 2825 2925 2A25 3425 3518 3625 "
     "3725 3825 3925 3A25 4518 4625 4725 4825 4925 4A25 5618 5718 5818 "
     "5918 5A18 6725 6825 6925 6A25 7825 7925 7A25 8925 8A25",
     "07 18 19 1A 25"},
    {"0708",
     "0918 0A18 1918 1A18 2325 2425 2625 2725 2825 2925 2A25 3418 3518 "
     "3618 3718 3825 3918 3A18 4518 4618 4718 4825 4918 4A18 5618 5718 "
     "5818 5918 5A18 6718 6825 6918 6A18 7825 7918 7A18 8925 8A25",
     "18 25"},
    {"2518",
     "3427 3527 3627 3728 3827 3927 3A27 4527 4627 4728 4827 4927 4A27 "
     "5627 5728 5827 5927 5A27 6728 6827 6927 6A27 7826 7928 7A28 8927 "
     "8A27",
     "07 08 09 0A 19 1A 23 24 26 27 28 29 2A"},
    {"25180708",
     "0928 0A28 1928 1A28 2328 2428 2628 2728 2928 2A28 3428 3528 3628 "
     "3728 3828 3928 3A28 4528 4628 4728 4828 4928 4A28 5628 5728 5828 "
     "5928 5A28 6728 6828 6928 6A28 7828 7928 7A28 8928 8A28",
     "28"},
    {"25182324",
     "3427 3527 3627 3728 3827 3927 3A27 4527 4627 4728 4827 4927 4A27 "
     "5627 5728 5827 5927 5A27 6728 6827 6927 6A27 7826 7928 7A28 8927 "
     "8A27",
     "07 08 09 0A 19 1A 26 27 28 29 2A"},
    {"251823240708",
     "0928 0A28 1928 1A28 2628 2728 2928 2A28 3428 3528 3628 3728 3828 "
     "3928 3A28 4528 4628 4728 4828 4928 4A28 5628 5728 5828 5928 5A28 "
     "6728 6828 6928 6A28 7828 7928 7A28 8928 8A28",
     "28"},
    {"25182728",
     "0708 0908 0A08 1958 1A58 3408 3508 3608 3708 3824 3908 3A08 4508 "
     "4608 4708 4823 4908 4A08 5608 5708 5823 5908 5A08 6708 6823 6908 "
     "6A08 7823 7908 7A08 8923 8A23",
     "08 23 24 26 29 2A"},
    {"251827280807",
     "3426 3524 3624 3724 3824 3924 3A24 4523 4623 4723 4823 4923 4A23 "
     "5623 5723 5823 5923 5A23 6723 6823 6923 6A23 7823 7923 7A23 8923 "
     "8A23",
     "09 0A 19 1A 23 24 26 29 2A"},
    {"251823242627",
     "0807 0907 0A07 1928 1A28 2928 2A28 3407 3507 3607 3728 3807 3907 "
     "3A07 4507 4607 4728 4807 4907 4A07 5607 5728 5807 5907 5A07 6728 "
     "6807 6907 6A07 7828 7928 7A28 8907 8A07",
     "07 28"},
    {"2518232426270708",
     "0928 0A28 1928 1A28 2928 2A28 3428 3528 3628 3728 3828 3928 3A28 "
     "4528 4628 4728 4828 4928 4A28 5628 5728 5828 5928 5A28 6728 6828 "
     "6928 6A28 7828 7928 7A28 8928 8A28",
     "28"},
    {"251823242728",
     "0708 0908 0A08 3408 3508 3608 3708 3826 3908 3A08 4508 4608 4708 "
     "4826 4908 4A08 5608 5708 5826 5908 5A08 6708 6826 6908 6A08 7826 "
     "7908 7A08 8926 8A26",
     "08 19 1A 26 29 2A"},
    {"2518232427280807",
     "3426 3526 3634 3726 3826 3926 3A26 4526 4626 4726 4826 4926 4A26 "
     "5626 5726 5826 5926 5A26 6726 6826 6926 6A26 7826 7926 7A26 8926 "
     "8A26",
     "09 0A 19 1A 26 29 2A"},
    {"251807082823",
     "3426 3524 3624 3724 3824 3924 3A24 4526 4627 4726 4826 4926 4A26 "
     "5624 5724 5824 5924 5A24 6724 6824 6924 6A24 7824 7924 7A24 8924 "
     "8A24",
     "09 0A 19 1A 24 26 27 29 2A"},
    {"2518070828232426",
     "3427 3527 3627 3727 3827 3927 3A27 4527 4627 4734 4827 4927 4A27 "
     "5627 5727 5827 5927 5A27 6727 6827 6927 6A27 7827 7927 7A27 8927 "
     "8A27",
     "09 0A 19 1A 27 29 2A"},
    {"2518232426272829",
     "072A47 08079A 09079A 0A079A 1A1945 2A7945 34079A 35079A 36079A "
     "372A9A 38079A 39079A 3A079A 45079A 46079A 472A9A 482A9A 492A9A "
     "4A2A9A 56079A 572A9A 58079A 59079A 5A079A 672A9A 68079A 69079A "
     "6A079A 782A9A 792A9A 7A2A9A 89079A 8A079A",
     "19"},
    {"2518232426272829191A",
     "072A45 08079A 09079A 0A079A 342A9A 352A9A 362A9A 372A9A 382A9A "
     "392A9A 3A079A 452A9A 462A9A 472A9A 482A9A 492A9A 4A079A 562A9A "
     "572A9A 582A9A 592A9A 5A079A 672A9A 682A9A 692A9A 6A079A 782A9A "
     "792A9A 7A2A9A 892A9A 8A079A",
     "2A"},
    {"25182324262728291A19",
     "070945 08079A 09079A 0A079A 2A0945 34079A 35079A 36079A 372A9A "
     "38079A 39079A 3A079A 45079A 46079A 472A9A 48079A 49079A 4A079A "
     "56079A 572A9A 58079A 59079A 5A079A 672A9A 68079A 69079A 6A079A "
     "782A9A 792A9A 7A2A9A 89079A 8A079A",
     ""},
    {"2518232426272829090A",
     "072A45 08079A 191A45 1A1945 342A9A 352A9A 362A9A 372A9A 382A9A "
     "392A9A 3A079A 452A9A 462A9A 472A9A 482A9A 492A9A 4A079A 562A9A "
     "572A9A 582A9A 592A9A 5A079A 672A9A 682A9A 692A9A 6A079A 782A9A "
     "792A9A 7A2A9A 892A9A 8A079A",
     "2A"},
    {"2518232426272829090A191A",
     "072A45 08079A 2A7A45 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A "
     "3A2A9A 452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A "
     "582A9A 592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A "
     "7A2A9A 892A9A 8A2A9A",
     ""},
    {"2518232426272829090A1A19",
     "072A45 08079A 2A7945 34079A 35079A 36079A 372A9A 38079A 39079A "
     "3A079A 45079A 46079A 472A9A 48079A 49079A 4A079A 56079A 572A9A "
     "58079A 59079A 5A079A 672A9A 68079A 69079A 6A079A 782A9A 792A9A "
     "7A2A9A 89079A 8A079A",
     ""},
    {"25182324262728290A09",
     "071945 08079A 191A45 1A1945 2A1945 34079A 35079A 36079A 372A9A "
     "38079A 39079A 3A079A 45079A 46079A 472A9A 48079A 49079A 4A079A "
     "56079A 572A9A 58079A 59079A 5A079A 672A9A 68079A 69079A 6A079A "
     "782A9A 792A9A 7A2A9A 89079A 8A079A",
     ""},
    {"25182324262728290A09191A",
     "072A45 08079A 2A7945 34079A 35079A 36079A 372A9A 38079A 39079A "
     "3A079A 45079A 46079A 472A9A 48079A 49079A 4A079A 56079A 572A9A "
     "58079A 59079A 5A079A 672A9A 68079A 69079A 6A079A 782A9A 792A9A "
     "7A2A9A 89079A 8A079A",
     ""},
    {"25182324262728290A091A19",
     "076945 08079A 2A3945 34079A 35079A 36079A 372A9A 38079A 39079A "
     "3A079A 45079A 46079A 472A9A 48079A 49079A 4A079A 56079A 572A9A "
     "58079A 59079A 5A079A 672A9A 68079A 69079A 6A079A 782A9A 792A9A "
     "7A2A9A 89079A 8A079A",
     ""},
    {"25182324262728290708",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A "
     "472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A "
     "672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     "09 0A 19 1A 2A"},
    {"25182324262728290708191A",
     "0A5847 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A "
     "462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A "
     "5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A "
     "8A2A9A",
     "09 2A"},
    {"251823242627282907081A19",
     "0A0945 2A0945 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A349A "
     "452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A "
     "592A9A 5A2A9A 672A9A 682A9A 692A9A 6A689A 782A9A 792A9A 7A2A9A "
     "892A9A 8A2A9A",
     "09"},
    {"25182324262728290708090A",
     "1A5748 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A "
     "462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A "
     "5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A "
     "8A2A9A",
     "19 2A"},
    {"25182324262728290708090A191A",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A "
     "472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A "
     "672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     "2A"},
    {"25182324262728290708090A1A19",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A "
     "472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A "
     "672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     "2A"},
    {"251823242627282907080A09",
     "1A1945 2A1945 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A349A "
     "452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A "
     "592A9A 5A2A9A 672A9A 682A9A 692A9A 6A689A 782A9A 792A9A 7A2A9A "
     "892A9A 8A2A9A",
     "19"},
    {"251823242627282907080A09191A",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A "
     "472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A "
     "672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     "2A"},
    {"251823242627282907080A091A19",
     "2A6945 342A9A 352A9A 36349A 372A9A 382A9A 39349A 3A349A 452A9A "
     "462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A "
     "5A2A9A 672A9A 682A9A 69689A 6A679A 782A9A 792A9A 7A2A9A 892A9A "
     "8A2A9A",
     ""},
};

bool cap213(const Board &b, bool quick = false) {
  ++trials;
  Key k = b.key(true);
  auto it = seen.find(k);
  if (it != seen.end() && (it->second != NeedPlay || quick))
    return it->second == Passed;
  if (it == seen.end()) {
    if (goal(b, 4)) {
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
  for (int i = 0; i < n; ++i) {
    Board x = b;
    x.play(rs[i].i, rs[i].j, 1);
    int m = choices(x, bs, true);
    auto weight = [&](int v) {
      int d = x.s[v], low = 0, tight = 0;
      for (int u = 0; u < x.n; ++u)
        if (x.freeMove(u, v)) {
          low += x.s[u] == -1;
          tight += x.s[u] == -2;
        }
      if (d >= 5)
        return 500000;
      if (d <= -3)
        return 300000;
      if (d == -2)
        return 100000 + 100 * countBits(x.a[v]);
      if (d == -1)
        return 20000 + 2000 * tight + low;
      if (d == 0)
        return 8000 + 2000 * tight + low;
      return 400 * d;
    };
    for (int j = 0; j < m; ++j)
      bs[j].priority = weight(bs[j].i) + weight(bs[j].j);
    sort(bs, bs + m);
    bool ok = false;
    for (int pass = 0; pass < 2 && !ok; ++pass)
      for (int j = 0; j < (pass ? min(m, 3) : m) && !ok; ++j) {
        Board y = x;
        y.play(bs[j].i, bs[j].j, -1);
        ok = cap213(y, !pass);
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
  int exits = 0, mixed = 0, full = 0;
  string root = "139A14151617";
  for (auto &row : parts213) {
    Board x = start213(root + row.history);
    bool flexible = row.history.find("2518232426272829") == 0;
    bool covered[11][11] = {};
    auto mark = [&](const string &w) {
      int i = label(w[0]), j = label(w[1]);
      assert(i < j && x.freeMove(i, j) && !covered[i][j]);
      covered[i][j] = true;
    };
    string w;
    istringstream words(row.exits);
    while (words >> w) {
      assert(w.size() == (flexible ? 6 : 4) && w[2] < w[3]);
      assert(flexible || w[3] < '9');
      mark(w);
      Board y = x;
      y.play(label(w[0]), label(w[1]), 1);
      y.play(label(w[2]), label(w[3]), -1);
      int u = flexible ? label(w[4]) : 9, v = flexible ? label(w[5]) : 10;
      assert(u < v && verify213(project(y, u, v)));
      exits += !flexible;
      mixed += flexible;
    }
    istringstream others(row.exceptions);
    while (others >> w) {
      assert(w.size() == 2);
      mark(w);
    }
    for (int i = 0; i < 11; i++)
      for (int j = i + 1; j < 11; j++)
        assert(covered[i][j] == x.freeMove(i, j));
    printf("After %s exits %d flexible %d entries %zu calls %lld fixed replies "
           "%lld\n",
           row.history.c_str(), exits, mixed, seen.size(), trials,
           fixedResponses);
    fflush(stdout);
  }
  size_t before = seen.size();
  seen.clear();
  root += "251823242627";
  for (string row0 : {"", "090A", "0A09"})
    for (string row1 : {"", "191A", "1A19"})
      for (string row2 : {"292A", "2A29"})
        for (string pair : {"", "0708"}) {
          string path = root + pair + row0 + row1 + row2 + "2845";
          assert(cap213(start213(path)));
          ++full;
        }
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, mixed, full, before + seen.size(), trials, fixedResponses);
}

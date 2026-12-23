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

struct Stage213 {
  string history, exits, exceptions;
};

const Stage213 stages[] = {
    {"",
     "2325 2425 2625 2725 2825 2925 2A25 3416 3516 3616 3725 3825 3925 "
     "3A16 4516 4616 4725 4825 4916 4A16 5817 5916 5A16 6725 6825 6916 "
     "6A16 7816 7916 7A16 8916 8A16",
     "07 08 09 0A 16 17 18 19 1A 25 56 57"},
    {"1716",
     "0756 0807 0918 0A18 1856 1956 1A56 2325 2425 2526 2625 2725 2825 "
     "2925 2A25 3425 3526 3625 3725 3825 3925 3A25 4526 4625 4725 4825 "
     "4925 4A25 5718 5926 5A26 6718 6925 6A25 7825 7925 7A25 8925 8A25",
     "56 58 68"},
    {"5617",
     "0708 0908 0A08 1618 1918 1A18 2327 2427 2527 2625 2725 2825 2925 "
     "2A25 3407 3527 3625 3716 3825 3916 3A25 4527 4625 4716 4825 4925 "
     "4A07 5716 5827 5927 5A27 6725 6825 6907 6A07 7825 7925 7A25 8928 "
     "8A28",
     "08 18"},
    {"5717",
     "0708 0908 0A08 1618 1918 1A18 2326 2426 2526 2625 2725 2825 2925 "
     "2A25 3416 3526 3607 3725 3825 3916 3A16 4526 4607 4725 4825 4916 "
     "4A16 5607 5826 5916 5A16 6725 6825 6925 6A25 7825 7916 7A16 8925 "
     "8A25",
     "08 18"},
    {"56170807",
     "1627 1927 1A27 2327 2427 2527 2627 2725 2827 2927 2A27 3427 3527 "
     "3627 3725 3827 3927 3A27 4527 4627 4725 4827 4927 4A27 5727 5827 "
     "5927 5A27 6725 6827 6927 6A27 7825 7925 7A25 8927 8A27",
     "09 0A 18"},
    {"57170807",
     "1618 1918 1A18 2325 2425 2527 2625 2725 2825 2925 2A25 3416 3516 "
     "3625 3716 3825 3916 3A16 4516 4625 4716 4825 4916 4A16 5627 5827 "
     "5916 5A16 6725 6825 6925 6A25 7825 7916 7A16 8925 8A25",
     "09 0A 18"},
    {"17165618",
     "0807 0907 0A07 2325 2425 2526 2625 2725 2825 2925 2A25 3408 3508 "
     "3608 3725 3825 3908 3A08 4508 4608 4725 4825 4908 4A08 5726 5826 "
     "5908 5A08 6725 6825 6908 6A08 7825 7925 7A25 8925 8A25",
     "07 19 1A"},
    {"17165818",
     "0826 0926 0A26 2326 2426 2526 2625 2726 2826 2926 2A26 3426 3526 "
     "3625 3726 3826 3926 3A26 4526 4625 4726 4826 4926 4A26 5626 5726 "
     "5926 5A26 6725 6825 6925 6A25 7826 7926 7A26 8926 8A26",
     "07 19 1A"},
    {"171656180708",
     "2328 2428 2528 2628 2825 2928 2A28 3428 3528 3628 3778 3825 3928 "
     "3A28 4528 4628 4778 4825 4928 4A28 5778 5826 5928 5A28 6778 6825 "
     "6928 6A28 7857 7978 7A78 8925 8A25",
     "09 0A 19 1A 27"},
    {"171658180708",
     "2326 2426 2526 2625 2826 2926 2A26 3426 3526 3625 3767 3826 3926 "
     "3A26 4526 4625 4767 4826 4926 4A26 5626 5767 5926 5A26 6757 6825 "
     "6925 6A25 7867 7967 7A67 8926 8A26",
     "09 0A 19 1A 27"},
    {"1716561807082728",
     "0978 0A78 1978 1A78 2378 2478 2578 2678 2978 2A78 3478 3578 3678 "
     "3778 3878 3978 3A78 4578 4678 4778 4878 4978 4A78 5778 5878 5978 "
     "5A78 6778 6878 6978 6A78 7978 7A78 8978 8A78",
     "78"},
    {"1716581807082728",
     "0978 0A78 1978 1A78 2326 2426 2526 2678 2926 2A26 3478 3578 3678 "
     "3778 3867 3978 3A78 4578 4678 4778 4867 4978 4A78 5678 5778 5978 "
     "5A78 6778 6878 6978 6A78 7978 7A78 8967 8A67",
     "78"},
    {"17165618070827287857",
     "0925 0A25 1925 1A25 2325 2425 2625 2925 2A25 3425 3567 3625 3767 "
     "3825 3925 3A25 4567 4625 4767 4825 4925 4A25 5867 5967 5A67 6737 "
     "6825 6925 6A25 7967 7A67 8925 8A25",
     "25"},
    {"17165818070827287867",
     "0926 0A26 1926 1A26 2326 2426 2526 2926 2A26 3426 3526 3626 3757 "
     "3826 3926 3A26 4526 4626 4757 4826 4926 4A26 5626 5726 5926 5A26 "
     "6826 6926 6A26 7957 7A57 8926 8A26",
     "26"},
    {"1916",
     "0708 0807 1756 1856 1A17 2325 2425 2526 2625 2725 2825 291A 2A1A "
     "3423 3526 3625 3725 3826 391A 3A1A 4526 4625 4725 4825 491A 4A1A "
     "5726 5826 591A 5A1A 6725 6825 691A 6A1A 7825 791A 7A1A 891A 8A1A",
     "09 0A 56"},
    {"1916561A",
     "2325 2425 2526 2625 2725 2825 2925 2A25 3427 3578 3678 3707 3808 "
     "3925 3A25 4578 4678 4707 4808 4925 4A25 5726 5826 5926 5A26 6725 "
     "6825 6925 6A25 7825 7925 7A25 8925 8A25",
     "07 08 09 0A 17 18"},
    {"1916561A0708",
     "1817 2325 2425 2526 2625 2725 2825 2925 2A25 3418 3518 3618 3725 "
     "3825 3918 3A18 4518 4618 4725 4825 4918 4A18 5726 5826 5918 5A18 "
     "6725 6825 6918 6A18 7825 7925 7A25 8925 8A25",
     "09 0A 17"},
};

int main() {
  int exits = 0, full = 0;
  for (auto &row : stages) {
    Board x = start213("139A1415" + row.history);
    bool covered[11][11] = {};
    auto mark = [&](const string &w) {
      int i = label(w[0]), j = label(w[1]);
      assert(i < j && x.freeMove(i, j) && !covered[i][j]);
      covered[i][j] = true;
    };
    string w;
    istringstream words(row.exits);
    while (words >> w) {
      assert(w.size() == 4 && w[2] < w[3] &&
             (w[3] < '9' || (row.history == "1916" && w.substr(2) == "1A")));
      mark(w);
      Board y = x;
      y.play(label(w[0]), label(w[1]), 1);
      y.play(label(w[2]), label(w[3]), -1);
      assert(verify213(project(y, 9, 10)));
      ++exits;
    }
    istringstream others(row.exceptions);
    while (others >> w) {
      assert(w.size() == 2);
      mark(w);
    }
    for (int i = 0; i < 11; i++)
      for (int j = i + 1; j < 11; j++)
        assert(covered[i][j] == x.freeMove(i, j));
    printf("After %s exits %d entries %zu calls %lld fixed replies %lld\n",
           row.history.c_str(), exits, seen.size(), trials, fixedResponses);
    fflush(stdout);
  }
  for (string line : {"56180708272878572558", "58180708272878672668"})
    for (string top : {"", "090A", "0A09"})
      for (string one : {"", "191A", "1A19"}) {
        Board x = start213("139A14151716" + line + top + one);
        assert(verify213(x));
        ++full;
      }
  printf("Exits %d full %d entries %zu calls %lld fixed replies %lld\n", exits,
         full, seen.size(), trials, fixedResponses);
}

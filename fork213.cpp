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
     "0726 0826 0926 0A26 1726 1826 1926 1A26 2326 2426 2726 2826 2926 "
     "2A26 3426 3526 3623 3726 3826 3926 3A26 4526 4624 4726 4826 4926 "
     "4A26 5623 5726 5826 5926 5A26 6727 6828 6926 6A26 7826 7926 7A26 "
     "8926 8A26",
     "26"},
    {"2627",
     "3424 3524 3624 3723 3828 3928 3A28 4523 4623 4723 4828 4928 4A28 "
     "5623 5723 5828 5923 5A23 6723 6828 6923 6A23 7828 7924 7A23 8928 "
     "8A28",
     "07 08 09 0A 17 18 19 1A 23 24 28 29 2A"},
    {"26270708",
     "3428 3528 3628 3728 3824 3928 3A28 4528 4628 4728 4823 4928 4A28 "
     "5628 5728 5823 5928 5A28 6728 6823 6928 6A28 7823 7928 7A28 8923 "
     "8A23",
     "09 0A 17 18 19 1A 23 24 28 29 2A"},
    {"26270807",
     "1817 1917 1A17 3417 3517 3617 3724 3817 3917 3A17 4517 4617 4723 "
     "4817 4917 4A17 5617 5723 5817 5917 5A17 6723 6817 6917 6A17 7828 "
     "7923 7A23 8917 8A17",
     "09 0A 17 23 24 28 29 2A"},
    {"262707081718",
     "0928 0A28 1928 1A28 2328 2428 2928 2A28 3428 3528 3628 3728 3828 "
     "3928 3A28 4528 4628 4728 4828 4928 4A28 5628 5728 5828 5928 5A28 "
     "6728 6828 6928 6A28 7828 7928 7A28 8928 8A28",
     "28"},
    {"262707081817",
     "3428 3524 3624 3724 3824 3924 3A24 4523 4623 4723 4823 4923 4A23 "
     "5623 5723 5823 5923 5A23 6723 6823 6923 6A23 7823 7923 7A23 8923 "
     "8A23",
     "09 0A 19 1A 23 24 28 29 2A"},
    {"26272324",
     "3428 3528 3628 3728 3828 3928 3A28 4528 4628 4728 4828 4928 4A28 "
     "5628 5728 5828 5928 5A28 6728 6828 6928 6A28 7828 7928 7A28 8928 "
     "8A28",
     "07 08 09 0A 17 18 19 1A 28 29 2A"},
    {"262723240708",
     "3428 3528 3628 3728 3828 3928 3A28 4528 4628 4728 4828 4928 4A28 "
     "5628 5728 5828 5928 5A28 6728 6828 6928 6A28 7828 7928 7A28 8928 "
     "8A28",
     "09 0A 17 18 19 1A 28 29 2A"},
    {"262723240807",
     "0947 0A47 1817 1917 1A17 2847 2947 2A47 3417 3517 3617 3717 3817 "
     "3917 3A17 4517 4617 4728 4817 4917 4A17 5617 5728 5817 5917 5A17 "
     "6728 6817 6917 6A17 7817 7917 7A17 8917 8A17",
     "17"},
    {"2627232407081718",
     "0928 0A28 1928 1A28 2928 2A28 3428 3528 3628 3728 3828 3928 3A28 "
     "4528 4628 4728 4828 4928 4A28 5628 5728 5828 5928 5A28 6728 6828 "
     "6928 6A28 7828 7928 7A28 8928 8A28",
     "28"},
    {"2627232407081817",
     "3428 3528 3628 3728 3834 3928 3A28 4528 4628 4728 4828 4928 4A28 "
     "5628 5728 5828 5928 5A28 6728 6828 6928 6A28 7828 7928 7A28 8928 "
     "8A28",
     "09 0A 19 1A 28 29 2A"},
    {"26272823",
     "3424 3524 3624 3724 3924 3A24 4524 4624 4724 4924 4A24 5624 5724 "
     "5924 5A24 6724 6924 6A24 7924 7A24 8924 8A24",
     "07 08 09 0A 17 18 19 1A 24 29 2A 38 48 58 68 78"},
    {"262728230708",
     "3424 3524 3624 3724 3824 3924 3A24 4524 4624 4724 4824 4924 4A24 "
     "5624 5724 5824 5924 5A24 6724 6824 6924 6A24 7824 7924 7A24 8924 "
     "8A24",
     "09 0A 17 18 19 1A 24 29 2A"},
    {"262728230807",
     "0917 0A17 1878 1917 1A17 2437 2937 2A37 3417 3517 3617 3724 3878 "
     "3917 3A17 4517 4617 4717 4878 4917 4A17 5617 5724 5878 5917 5A17 "
     "6724 6878 6917 6A17 7838 7917 7A17 8978 8A78",
     "17"},
    {"2627282307081718",
     "3424 3524 3624 3724 3824 3924 3A24 4524 4624 4737 4824 4924 4A24 "
     "5624 5724 5824 5924 5A24 6724 6824 6924 6A24 7824 7924 7A24 8924 "
     "8A24",
     "09 0A 19 1A 24 29 2A"},
    {"2627282307081817",
     "3424 3524 3624 3724 3824 3924 3A24 4524 4624 4724 4838 4924 4A24 "
     "5624 5724 5824 5924 5A24 6724 6824 6924 6A24 7824 7924 7A24 8924 "
     "8A24",
     "09 0A 19 1A 24 29 2A"},
    {"262728233824",
     "0708 0907 0A07 1718 1917 1A17 3407 3507 3607 3748 3907 3A07 4507 "
     "4607 4758 4858 4907 4A07 5607 5748 5848 5907 5A07 6748 6848 6907 "
     "6A07 7948 7A48 8948 8A48",
     "08 18 29 2A 78"},
    {"2627282338240807",
     "0978 0A78 1748 1878 1917 1A17 2978 2A78 3478 3578 3678 3748 3978 "
     "3A78 4578 4678 4758 4878 4978 4A78 5678 5748 5878 5978 5A78 6748 "
     "6878 6978 6A78 7948 7A48 8978 8A78",
     "78"},
    {"262728237824",
     "0738 0907 0A07 1738 1917 1A17 3458 3548 3648 3748 3948 3A48 4538 "
     "4638 4738 4938 4A38 5638 5738 5938 5A38 6738 6938 6A38 7938 7A38 "
     "8938 8A38",
     "08 18 29 2A 38 48 58 68"},
    {"2627282378240807",
     "0938 0A38 1738 1917 1A17 2938 2A38 3458 3548 3648 3748 3948 3A48 "
     "4538 4638 4738 4938 4A38 5638 5738 5938 5A38 6738 6938 6A38 7938 "
     "7A38 8938 8A38",
     "18 38 48 58 68"},
    {"26272823782408071838",
     "0917 0A17 1734 1917 1A17 2917 2A17 3417 3517 3617 3748 3917 3A17 "
     "4517 4617 4758 4917 4A17 5617 5748 5917 5A17 6748 6917 6A17 7948 "
     "7A48 8948 8A48",
     "48 58 68"},
    {"2627282338247848",
     "0747 0907 0A07 1747 1917 1A17 3458 3534 3634 3734 3934 3A34 4568 "
     "4658 4758 4958 4A58 5607 5747 5868 5968 5A68 6747 6858 6958 6A58 "
     "7947 7A47 8958 8A58",
     "08 18 29 2A"},
    {"26272823382478480807",
     "0918 0A18 1758 1917 1A17 2918 2A18 3458 3568 3658 3758 3958 3A58 "
     "4568 4658 4758 4958 4A58 5617 5768 5868 5968 5A68 6758 6858 6958 "
     "6A58 7958 7A58 8958 8A58",
     "18"},
    {"262728233824784808071858",
     "0917 0A17 1746 1917 1A17 2917 2A17 3417 3517 3617 3768 3917 3A17 "
     "4617 4768 4917 4A17 5617 5768 5917 5A17 6717 6847 6917 6A17 7968 "
     "7A68 8968 8A68",
     "45"},
    {"2627282338247848080718584517",
     "0968 0A68 1968 1A68 2968 2A68 3468 3568 3668 3768 3968 3A68 4668 "
     "4768 4968 4A68 5668 5768 5968 5A68 6768 6968 6A68 7968 7A68 8968 "
     "8A68",
     "68"},
    {"262723242829",
     "072A56 080945 172A45 181945 340956 350946 360945 372A45 382A45 "
     "392A56 3A2A45 452A45 462A46 472A56 482A56 492A9A 4A2A9A 562A9A "
     "572A46 582A46 592A9A 5A2A9A 672A45 682A45 692A9A 6A2A9A 782A45 "
     "792A46 7A2A9A 892A45 8A2A45",
     "09 0A 19 1A 2A"},
    {"262723242829191A",
     "072A45 082A45 172A45 182A45 342A56 352A46 362A9A 372A45 382A45 "
     "392A45 3A2A9A 452A9A 462A9A 472A56 482A56 492A9A 4A2A9A 562A9A "
     "572A46 582A46 592A9A 5A2A9A 672A45 682A45 692A9A 6A2A9A 782A45 "
     "792A9A 7A2A9A 892A45 8A2A45",
     "09 0A 2A"},
    {"2627232428291A19",
     "070945 080945 0A0945 170945 180945 2A0945 342A9A 352A9A 362A9A "
     "370945 380945 392A9A 3A2A9A 452A9A 462A9A 470956 480956 492A9A "
     "4A2A9A 562A9A 570946 580946 592A9A 5A2A9A 670945 680945 692A9A "
     "6A2A9A 780945 792A9A 7A2A9A 892A45 8A0945",
     "09"},
    {"262723242829090A",
     "072A45 082A45 172A45 182A45 342A9A 352A9A 362A9A 372A45 382A45 "
     "392A9A 3A2A9A 452A9A 462A9A 472A56 482A56 492A9A 4A2A9A 562A9A "
     "572A46 582A46 592A9A 5A2A9A 672A45 682A45 692A9A 6A2A9A 782A45 "
     "792A9A 7A2A9A 892A45 8A2A45",
     "19 1A 2A"},
    {"262723242829090A191A",
     "072A45 082A45 172A45 182A45 342A9A 352A9A 362A9A 372A45 382A45 "
     "392A9A 3A2A9A 452A9A 462A9A 472A56 482A56 492A9A 4A2A9A 562A9A "
     "572A46 582A46 592A9A 5A2A9A 672A45 682A45 692A9A 6A2A9A 782A45 "
     "792A9A 7A2A9A 892A45 8A2A45",
     "2A"},
    {"262723242829090A1A19",
     "072A45 080745 172A45 182A46 342A9A 352A9A 362A9A 372A45 382A45 "
     "392A9A 3A2A9A 452A9A 462A9A 472A56 482A56 492A9A 4A2A9A 562A9A "
     "572A46 582A46 592A9A 5A2A9A 672A45 682A45 692A9A 6A2A9A 782A45 "
     "792A9A 7A2A9A 892A46 8A8956",
     "2A"},
    {"2627232428290A09",
     "071945 081945 171945 181945 1A1945 2A1945 342A9A 352A9A 362A9A "
     "371945 381945 392A9A 3A2A9A 452A9A 462A9A 471956 481956 492A9A "
     "4A2A9A 562A9A 571946 581946 592A9A 5A2A9A 671945 681945 692A9A "
     "6A2A9A 781945 792A9A 7A2A9A 892A45 8A1945",
     "19"},
    {"2627232428290A09191A",
     "072A45 080745 172A45 182A45 342A9A 352A9A 362A9A 372A45 382A45 "
     "392A9A 3A2A9A 452A9A 462A9A 472A56 482A56 492A9A 4A2A9A 562A9A "
     "572A46 582A46 592A9A 5A2A9A 672A45 682A45 692A9A 6A2A9A 782A45 "
     "792A9A 7A2A9A 892A45 8A8945",
     "2A"},
    {"2627232428290A091A19",
     "073945 088945 173945 188945 2A3945 342A9A 352A9A 362A9A 373945 "
     "383945 392A9A 3A2A9A 452A9A 462A9A 473956 488956 492A9A 4A2A9A "
     "562A9A 573946 588946 592A9A 5A2A9A 673945 688945 692A9A 6A2A9A "
     "788945 792A9A 7A2A9A 893945 8A8945",
     ""},
    {"2627232428290708",
     "0A0945 172A45 182A45 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A "
     "3A2A9A 452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A "
     "582A9A 592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A "
     "7A2A9A 892A9A 8A2A9A",
     "09 19 1A 2A"},
    {"2627232428290708191A",
     "172A45 182A45 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A "
     "452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A "
     "592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A "
     "892A9A 8A2A9A",
     "09 0A 2A"},
    {"26272324282907081A19",
     "0A0945 170945 180945 2A0945 342A9A 352A9A 362A9A 372A9A 382A9A "
     "392A9A 3A2A9A 452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A "
     "572A9A 582A9A 592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A "
     "792A9A 7A2A9A 892A9A 8A2A9A",
     "09"},
    {"2627232428290708090A",
     "172A45 182A45 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A "
     "452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A "
     "592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A "
     "892A9A 8A2A9A",
     "19 1A 2A"},
    {"2627232428290708090A191A",
     "172A45 182A45 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A "
     "452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A "
     "592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A "
     "892A9A 8A2A9A",
     "2A"},
    {"2627232428290708090A1A19",
     "172A45 182A45 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A "
     "452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A "
     "592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A "
     "892A9A 8A2A9A",
     "2A"},
    {"26272324282907080A09",
     "171945 181945 194956 1A1945 2A1945 342A9A 352A9A 362A9A 372A9A "
     "382A9A 392A9A 3A2A9A 452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A "
     "562A9A 572A9A 582A9A 592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A "
     "782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     ""},
    {"26272324282907080A09191A",
     "172A45 182A45 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A "
     "452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A "
     "592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A "
     "892A9A 8A2A9A",
     "2A"},
    {"26272324282907080A091A19",
     "177945 188945 2A3945 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A "
     "3A2A9A 452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A "
     "582A9A 592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A "
     "7A2A9A 892A9A 8A2A9A",
     ""},
    {"26272324282907081718",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A "
     "472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A "
     "672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     "09 0A 19 1A 2A"},
    {"26272324282907081718191A",
     "0A5648 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A "
     "462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A "
     "5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A "
     "8A2A9A",
     "09 2A"},
    {"262723242829070817181A19",
     "0A0945 2A0945 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A349A "
     "452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A "
     "592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A789A "
     "892A9A 8A2A9A",
     "09"},
    {"26272324282907081718090A",
     "1A5648 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A "
     "462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A "
     "5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A "
     "8A2A9A",
     "19 2A"},
    {"26272324282907081718090A191A",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A "
     "472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A "
     "672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     "2A"},
    {"26272324282907081718090A1A19",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A "
     "472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A "
     "672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     "2A"},
    {"262723242829070817180A09",
     "1A1945 2A1945 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A349A "
     "452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A "
     "592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A789A "
     "892A9A 8A2A9A",
     "19"},
    {"262723242829070817180A09191A",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A "
     "472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A "
     "672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     "2A"},
    {"262723242829070817180A091A19",
     "2A7945 342A9A 352A9A 362A9A 37349A 382A9A 39349A 3A349A 452A9A "
     "462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A "
     "5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 79479A 7A579A 892A9A "
     "8A2A9A",
     ""},
    {"26272324282907081817",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A "
     "472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A "
     "672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     "09 0A 19 1A 2A"},
    {"26272324282907081817191A",
     "0A5746 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A "
     "462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A "
     "5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A "
     "8A2A9A",
     "09 2A"},
    {"262723242829070818171A19",
     "0A0945 2A0945 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A349A "
     "452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A "
     "592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A "
     "892A9A 8A789A",
     "09"},
    {"26272324282907081817090A",
     "1A5746 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A "
     "462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A "
     "5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A "
     "8A2A9A",
     "19 2A"},
    {"26272324282907081817090A191A",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A "
     "472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A "
     "672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     "2A"},
    {"26272324282907081817090A1A19",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A "
     "472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A "
     "672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     "2A"},
    {"262723242829070818170A09",
     "1A1945 2A1945 342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A349A "
     "452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A "
     "592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A "
     "892A9A 8A789A",
     "19"},
    {"262723242829070818170A09191A",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A "
     "472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A "
     "672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     "2A"},
    {"262723242829070818170A091A19",
     "2A8945 342A9A 352A9A 362A9A 372A9A 38689A 39349A 3A349A 452A9A "
     "462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A "
     "5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A 792A9A 7A2A9A 89489A "
     "8A5A9A",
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
  string root = "139A14152516";
  for (auto &row : parts213) {
    Board x = start213(root + row.history);
    bool flexible = row.history.find("262723242829") == 0;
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
  root += "2627";
  for (string row0 : {"", "090A", "0A09"})
    for (string row1 : {"", "191A", "1A19"})
      for (string row2 : {"", "292A", "2A29"}) {
        string splits = row0 + row1 + row2;
        Board b = start213(root + "282338247848080718584517" + splits + "68");
        if (abs(b.s[9] - b.s[10]) == 2)
          b.play(7, b.s[9] < b.s[10] ? 9 : 10, -1);
        else
          b.play(4, 7, -1);
        assert(cap213(b));
        ++full;
        if (row2.empty())
          continue;
        for (string a : {"", "0708", "0807"})
          for (string c : {"", "1718", "1817"}) {
            string path = root + "2324" + a + c + splits + "2845";
            if (!cap213(start213(path))) {
              fprintf(stderr, "Failed %s\n", path.c_str());
              abort();
            }
            ++full;
          }
      }
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, mixed, full, before + seen.size(), trials, fixedResponses);
}

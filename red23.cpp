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
     "0724 0824 0946 0A24 1524 1624 1746 1824 1924 "
     "1A24 2524 2624 2724 2824 2924 2A24 3426 3524 "
     "3624 3724 3824 3946 3A24 4524 4624 4726 4826 "
     "4924 4A24 5624 5724 5824 5924 5A24 6724 6824 "
     "6924 6A24 7824 7924 7A24 8924 8A24",
     "24"},
    {"2425",
     "0726 0826 0926 0A26 1615 1745 1845 1956 1A56 "
     "2726 2826 2926 2A26 3426 3526 3626 3715 3815 "
     "3915 3A15 4526 4626 4715 4815 4926 4A26 5626 "
     "5727 5826 5926 5A26 6715 6815 6926 6A26 7826 "
     "7926 7A26 8926 8A26",
     "15 26"},
    {"24251516",
     "0726 0826 0926 0A26 1726 1826 1926 1A26 2726 "
     "2826 2926 2A26 3426 3526 3626 3726 3826 3926 "
     "3A26 4526 4626 4726 4826 4926 4A26 5626 5726 "
     "5826 5926 5A26 6726 6826 6926 6A26 7826 7926 "
     "7A26 8926 8A26",
     "26"},
    {"24252627",
     "0807 0957 0A07 1615 1715 1815 1915 1A15 3407 "
     "3528 3635 3715 3815 3915 3A15 4528 4615 4715 "
     "4815 4915 4A15 5628 5728 5828 5928 5A28 6728 "
     "6815 6915 6A15 7815 7915 7A15 8915 8A15",
     "07 15 28 29 2A"},
    {"242526270708",
     "0928 0A28 1615 1715 1815 1915 1A15 2928 2A28 "
     "3428 3528 3628 3728 3815 3928 3A28 4528 4628 "
     "4728 4815 4928 4A28 5628 5728 5828 5928 5A28 "
     "6728 6815 6928 6A28 7815 7928 7A28 8915 8A15",
     "15 28"},
    {"242526272829",
     "072A56 080956 151945 162A57 172A56 181956 342A56 352A79 36579A "
     "372A56 382A56 39579A 3A579A 452A45 46079A 472A56 482A56 492A9A "
     "4A2A9A 562A56 572A57 582A7A 592A59 5A2A9A 67159A 685A79 69159A "
     "6A159A 782A56 792A9A 7A2A9A 898A89 8A2A9A",
     "09 0A 19 1A 2A"},
    {"2425262707082829",
     "0A0956 152A45 16159A 17159A 18159A 19159A 1A159A 342A9A 352A9A "
     "362A9A 372A9A 382A9A 392A9A 3A159A 452A9A 462A9A 472A9A 482A9A "
     "492A9A 4A159A 562A9A 572A9A 582A9A 592A9A 5A2A9A 672A9A 682A9A "
     "692A9A 6A2A9A 782A9A 792A9A 7A159A 892A9A 8A159A",
     "09 2A"},
    {"24252627090A2829",
     "072A56 082A56 152A45 162A57 172A56 186A69 342A56 356A69 363414 "
     "372A56 382A56 392A56 3A2A56 452A45 462A57 472A56 482A56 492A56 "
     "4A2A9A 562A56 572A57 586A69 592A59 5A2A59 672A45 687878 69459A "
     "6A159A 782A56 792A56 7A2A56 892A56 8A2A56",
     "19 1A 2A"},
    {"242526270A092829",
     "071945 081945 151945 161945 171945 181945 1A1945 2A1945 341956 "
     "351535 361945 371945 381945 39579A 3A579A 451945 461957 471956 "
     "481956 492A9A 4A2A9A 561956 571957 587878 592A5A 5A2A5A 671945 "
     "681945 69159A 6A159A 781945 791956 7A159A 892A56 8A1945",
     "19"},
    {"24252627191A2829",
     "072A56 082A45 094A49 152A45 16159A 172A56 182A56 342A9A 352A9A "
     "36579A 372A9A 382A9A 39579A 3A579A 452A45 462A9A 472A56 482A56 "
     "492A9A 4A2A9A 562A9A 572A57 592A9A 5A2A9A 672A9A 682A9A 692A9A "
     "6A2A9A 782A56 792A9A 7A2A9A 892A9A 8A2A9A",
     "0A 2A 58"},
    {"242526271A192829",
     "070945 080945 0A0945 150945 16159A 170945 180945 2A0945 340956 "
     "350767 36579A 370945 380945 39579A 3A579A 450945 460957 470956 "
     "480956 492A9A 4A2A9A 560956 570957 580858 592A9A 5A2A9A 670945 "
     "680945 69159A 6A159A 780945 79159A 7A159A 892A56 8A0945",
     "09"},
    {"242526270708090A2829",
     "152A45 16159A 17159A 18159A 19159A 1A159A 342A9A 352A9A 362A9A "
     "372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A 472A9A 482A9A 492A9A "
     "4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A 672A9A 682A9A 692A9A "
     "6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     "2A"},
    {"2425262707080A092829",
     "151945 161945 17159A 18159A 19159A 1A159A 2A1945 342A9A 352A9A "
     "36159A 37159A 38159A 39359A 3A359A 452A9A 46159A 47159A 48159A "
     "49159A 4A159A 562A9A 572A9A 582A9A 592A9A 5A2A9A 672A9A 682A9A "
     "692A9A 6A2A9A 782A9A 792A9A 7A159A 89159A 8A159A",
     ""},
    {"242526270708191A2829",
     "152A45 16159A 17159A 18159A 342A9A 352A9A 362A9A 372A9A 382A9A "
     "392A9A 3A2A9A 452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A "
     "572A9A 582A9A 592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A "
     "792A9A 7A2A9A 892A9A 8A2A9A",
     "09 0A 2A"},
    {"2425262707081A192829",
     "0A0945 150945 16159A 17159A 18159A 2A0945 342A9A 352A9A 36159A "
     "37159A 38159A 39159A 3A159A 452A9A 46159A 47159A 48159A 49159A "
     "4A159A 562A9A 572A9A 582A9A 592A9A 5A2A9A 672A9A 68159A 69159A "
     "6A159A 78159A 79159A 7A159A 89159A 8A159A",
     "09"},
    {"24252627090A191A2829",
     "072A45 082A45 152A45 16159A 172A45 182A45 342A56 354A49 36579A "
     "372A45 382A45 39579A 3A579A 452A45 46079A 472A56 482A56 492A9A "
     "4A2A9A 562A56 572A57 584A49 592A9A 5A2A9A 672A45 682A45 69159A "
     "6A159A 782A45 79159A 7A2A9A 892A9A 8A2A9A",
     "2A"},
    {"24252627090A1A192829",
     "072A56 080745 152A45 16159A 172A56 181756 342A9A 352A9A 36579A "
     "372A9A 382A9A 39579A 3A579A 452A45 462A9A 472A56 482A56 492A9A "
     "4A2A9A 562A9A 572A57 582A4A 592A9A 5A2A9A 672A9A 682A9A 692A9A "
     "6A2A9A 788956 792A9A 7A2A9A 892A9A 8A2A9A",
     "2A"},
    {"242526270A09191A2829",
     "072A56 080745 152A45 16159A 172A56 182A56 342A9A 352A9A 36579A "
     "372A9A 382A9A 39579A 3A579A 452A45 462A9A 472A56 482A56 492A9A "
     "4A2A9A 562A9A 572A57 582A49 592A9A 5A2A9A 672A9A 682A9A 692A9A "
     "6A2A9A 782A56 792A9A 7A2A9A 892A9A 8A2A9A",
     "2A"},
    {"242526270A091A192829",
     "073945 088945 153945 16159A 171535 188945 2A3945 342A9A 352A9A "
     "36579A 373945 383945 39579A 3A579A 453945 46079A 473956 488956 "
     "49159A 4A159A 563956 573957 580747 592A9A 5A2A9A 67159A 688945 "
     "69159A 6A159A 788945 79159A 7A159A 892A9A 8A2A9A",
     ""},
    {"24252627191A2829582A",
     "074A49 084A49 090747 0A0858 150747 160747 177A79 184A49 340767 "
     "351747 361545 373434 384A49 390767 3A7878 450767 460757 470747 "
     "486856 49189A 4A089A 560747 570757 59189A 5A189A 674845 684A49 "
     "690757 6A089A 786856 79189A 7A189A 896856 8A6856",
     ""},
    {"242526270708090A191A2829",
     "152A45 16159A 17159A 18159A 342A9A 352A9A 362A9A 372A9A 382A9A "
     "392A9A 3A2A9A 452A9A 462A9A 472A9A 482A9A 492A9A 4A2A9A 562A9A "
     "572A9A 582A9A 592A9A 5A2A9A 672A9A 682A9A 692A9A 6A2A9A 782A9A "
     "792A9A 7A2A9A 892A9A 8A2A9A",
     "2A"},
    {"242526270708090A1A192829",
     "152A45 16159A 17159A 18159A 342A9A 352A9A 362A9A 372A9A 382A9A "
     "392A9A 3A159A 452A9A 462A9A 472A9A 482A9A 492A9A 4A159A 562A9A "
     "572A9A 582A9A 592A9A 5A2A9A 672A9A 682A9A 692A9A 6A159A 782A9A "
     "792A9A 7A159A 892A9A 8A159A",
     "2A"},
    {"2425262707080A09191A2829",
     "152A45 16159A 17159A 18159A 342A9A 352A9A 362A9A 372A9A 382A9A "
     "392A9A 3A159A 452A9A 462A9A 472A9A 482A9A 492A9A 4A159A 562A9A "
     "572A9A 582A9A 592A9A 5A2A9A 672A9A 682A9A 692A9A 6A159A 782A9A "
     "792A9A 7A159A 892A9A 8A159A",
     "2A"},
    {"2425262707080A091A192829",
     "153945 16159A 17159A 18159A 2A3945 342A9A 352A9A 36159A 37159A "
     "38159A 39159A 3A159A 452A9A 46159A 47159A 48159A 49159A 4A159A "
     "562A9A 572A9A 582A9A 592A9A 5A2A9A 67159A 68159A 69159A 6A159A "
     "78159A 79159A 7A159A 89159A 8A159A",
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
  string root = "139A2314";
  for (auto &row : parts213) {
    Board x = start213(root + row.history);
    bool flexible = row.history.find("2829") != string::npos;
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
  root += "24252627";
  for (string row0 : {"", "090A", "0A09"})
    for (string row1 : {"", "191A", "1A19"})
      for (string row2 : {"292A", "2A29"})
        for (string a : {"", "0708"}) {
          string path = root + a + row0 + row1 + row2 + "2845";
          if (!cap213(start213(path))) {
            fprintf(stderr, "Failed %s\n", path.c_str());
            abort();
          }
          ++full;
        }
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, mixed, full, before + seen.size(), trials, fixedResponses);
}

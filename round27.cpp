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

Board project(const Board &x, int u, int v, bool strong = false) {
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
  if (strong) {
    for (int w : {u, v})
      assert(x.s[w] + countBits(x.a[w]) <= 4);
  } else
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
    {"1716",
     "0767 0867 0967 0A67 1867 1967 1A67 2367 2867 2967 "
     "2A67 3467 3567 3667 3767 3867 3967 3A67 4567 4667 "
     "4767 4867 4967 4A67 5667 5767 5867 5967 5A67 6867 "
     "6967 6A67 7867 7967 7A67 8967 8A67",
     "67"},
    {"6816",
     "0767 0807 0967 0A67 1767 1817 1967 1A67 2367 2823 "
     "2967 2A67 3467 3536 3648 3767 3867 3967 3A36 4567 "
     "4618 4767 4858 4967 4A67 5608 5767 5848 5967 5A67 "
     "6907 6A07 7867 7967 7A67 8948 8A48",
     "67"},
    {"17166718",
     "0847 0947 0A47 1968 1A46 2347 2836 2947 2A47 3457 "
     "3547 3647 3747 3847 3947 3A47 4578 4657 4757 4857 "
     "4957 4A57 5647 5747 5847 5947 5A47 6847 6947 6A47 "
     "7847 7947 7A47 8947 8A47",
     "07"},
    {"68166707",
     "0848 0923 0A23 1718 1918 1A18 2328 2823 2923 2A23 "
     "3436 3536 3634 3747 3818 3936 3A36 4523 4623 4757 "
     "4818 4923 4A23 5623 5747 5818 5923 5A23 6923 6A23 "
     "7848 7957 7A47 8958 8A48",
     "18"},
    {"681667071817",
     "0848 0948 0A48 2328 2923 2A23 3458 3548 3648 3748 "
     "3848 3948 3A48 4523 4658 4758 4828 4958 4A58 5648 "
     "5748 5828 5948 5A48 6948 6A48 7848 7948 7A48 8948 "
     "8A48",
     "19 1A 28"},
    {"68166707181728485823",
     "0838 0938 0A38 1938 1A38 2938 2A38 3438 3538 3638 "
     "3738 3938 3A38 4538 4638 4738 4938 4A38 5638 5738 "
     "5938 5A38 6938 6A38 7838 7938 7A38 8938 8A38",
     "38"},
    {"171667180768",
     "0878 0908 0A08 1978 1A78 2378 2878 2978 2A78 3478 "
     "3578 3678 3778 3847 3978 3A78 4578 4656 4778 4846 "
     "4978 4A78 5646 5778 5856 5978 5A78 6978 6A78 7978 "
     "7A78 8947 8A47",
     "78"},
    {"1716671807687847",
     "0857 0908 0A08 1957 1A57 2357 2857 2957 2A57 3436 "
     "3536 3646 3757 3857 3957 3A57 4508 4836 4908 4A08 "
     "5646 5856 5937 5A08 6936 6A37 7957 7A57 8957 8A57",
     "46 57"},
    {"17166718076878474657",
     "08569A 09569A 0A569A 19459A 1A459A 23089A 28569A 29089A 2A089A 34089A "
     "354524 360846 37459A 38099A 39089A 3A089A 455625 487A9A 49089A 4A089A "
     "694524 6A4524 79459A 7A459A 890A9A 8A099A",
     "56 58 59 5A"},
    {"171667180768784746570A09191A",
     "08569A 23089A 28569A 29089A 2A089A 34089A 354524 360846 37459A 38089A "
     "39089A 3A089A 455625 487A9A 49089A 4A089A 585667 694524 6A4524 79459A "
     "7A459A 897A9A 8A799A",
     "56 59 5A"},
    {"171667180768784746575608",
     "09379A 0A379A 19379A 1A379A 23289A 29289A 2A289A 34289A 35289A 36289A "
     "377A46 387A9A 39289A 3A289A 45289A 487A9A 49289A 4A289A 587A9A 59289A "
     "5A289A 69289A 6A289A 79379A 7A379A 897A9A 8A799A",
     "28"},
    {"1716671807687847465756080A09191A",
     "23289A 29289A 2A289A 34289A 35289A 36289A 377945 38799A 39289A 3A289A "
     "45289A 48799A 49289A 4A289A 58799A 59289A 5A289A 69289A 6A289A 79379A "
     "7A379A 897A9A 8A799A",
     "28"},
    {"1716671807687847465756082823",
     "09379A 0A379A 19379A 1A379A 29379A 2A379A 347A9A 357A9A 367A9A 387A9A "
     "397A9A 3A799A 45379A 48379A 49379A 4A379A 58379A 59379A 5A379A 69379A "
     "6A379A 79379A 7A379A 89379A 8A379A",
     "37"},
    {"17166718076878474657560828230A09191A",
     "29379A 2A379A 34799A 35799A 36799A 38799A 397A9A 3A799A 45379A 48379A "
     "49379A 4A379A 58379A 59379A 5A379A 69379A 6A379A 79379A 7A379A 89379A "
     "8A379A",
     "37"},
    {"17166718076878474657560828233779",
     "347A9A 357A9A 367A9A 387A9A 397A9A 3A7A9A 457A9A 487A9A 497A9A 4A7A9A "
     "587A9A 597A9A 5A7A9A 697A9A 6A7A9A 897A9A 8A7A9A",
     "09 0A 19 1A 29 2A 7A"},
    {"171667180768784746575608282337790A09191A",
     "2A2945 347A9A 357A9A 367A9A 387A9A 397A9A 3A7A9A 457A9A 487A9A 497A9A "
     "4A7A9A 587A9A 597A9A 5A7A9A 697A9A 6A7A9A 897A9A 8A7A9A",
     "29 7A"},
    {"6816670718172848",
     "08589A 092A9A 0A299A 19239A 1A239A 232967 29239A 2A239A 34239A 35299A "
     "36299A 37299A 38589A 392A9A 3A299A 45299A 46299A 47299A 492A9A 4A299A "
     "56299A 57299A 592A9A 5A299A 692A9A 6A299A 78589A 792A9A 7A299A 89589A "
     "8A589A",
     "58"},
    {"090A6816670718172848",
     "08589A 19239A 1A239A 232A67 29239A 2A239A 34239A 352A9A 362A9A 372A9A "
     "38589A 392A9A 3A2A9A 452A9A 462A9A 472A9A 492A9A 4A2A9A 562A9A 572A9A "
     "582A67 592A9A 5A2A9A 692A9A 6A2A9A 78589A 792A9A 7A2A9A 89589A 8A589A",
     ""},
    {"191A6816670718172848",
     "08589A 092A9A 0A2A9A 232A67 29239A 2A239A 34239A 352A9A 362A9A 372A9A "
     "38589A 392A9A 3A2A9A 452A9A 462A9A 472A9A 492A9A 4A2A9A 562A9A 572A9A "
     "582A67 592A9A 5A2A9A 692A9A 6A2A9A 78589A 792A9A 7A2A9A 89589A 8A589A",
     ""},
    {"090A191A6816670718172848",
     "08589A 232A45 29239A 2A239A 34239A 352A9A 362A9A 372A9A 38589A 392A9A "
     "3A2A9A 452A9A 462A9A 472A9A 492A9A 4A2A9A 562A9A 572A9A 582A45 592A9A "
     "5A2A9A 692A9A 6A2A9A 78589A 792A9A 7A2A9A 89589A 8A589A",
     ""},
    {"0A09191A6816670718172848",
     "08589A 232967 29239A 2A239A 34239A 35299A 36299A 37299A 38589A 392A9A "
     "3A299A 45299A 46299A 47299A 492A9A 4A299A 56299A 57299A 592A9A 5A299A "
     "692A9A 6A299A 78589A 792A9A 7A299A 89589A 8A589A",
     "58"},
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
      bs[j].priority =
          weight(bs[j].i) + (bs[j].i == bs[j].j ? 0 : weight(bs[j].j));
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
  int exits = 0, flexible = 0, full = 0;
  string root = "139A271424251526";
  for (auto &row : parts213) {
    Board x = start213(root + row.history);

    bool covered[11][11] = {};
    auto mark = [&](const string &w) {
      int i = label(w[0]), j = label(w[1]);
      assert(i < j && x.freeMove(i, j) && !covered[i][j]);
      covered[i][j] = true;
    };
    string w;
    istringstream words(row.exits);
    while (words >> w) {
      if (w.size() == 4) {
        assert(w[3] < '9');
        w += "9A";
      } else {
        assert(w.size() == 6);
        ++flexible;
      }
      assert(w[2] < w[3]);
      mark(w);
      Board y = x;
      y.play(label(w[0]), label(w[1]), 1);
      y.play(label(w[2]), label(w[3]), -1);
      int u = label(w[4]), v = label(w[5]);
      assert(u < v && verify213(project(y, u, v)));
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
  size_t before = seen.size();
  seen.clear();
  string t = "1716671807687847";
  auto direct = [&](string line) {
    if (!cap213(start213(root + t + line))) {
      fprintf(stderr, "Failed at %s\n", line.c_str());
      abort();
    }
    ++full;
  };
  int strong = 0;
  for (string split : {"", "090A", "191A", "090A191A", "0A09191A"}) {
    direct(split + "5737");
    if (split != "" && split != "0A09191A") {
      direct(split + "4657");
      continue;
    }
    for (string w : {"5956", "5A56", "5608282337792939", "5608282337797A39"})
      direct(split + "4657" + w);
    Board x = start213(root + split + "681667071817284858233846");
    assert(cap213(project(x, 1, 2, true)));
    ++strong;
  }
  for (string w : {"5856", "5608282337790939", "5608282337790A39",
                   "5608282337791939", "5608282337791A39", "5608282337792A39"})
    direct("4657" + w);
  printf("Strong withdrawals %d\n", strong);
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, flexible, full, before + seen.size(), trials, fixedResponses);
}

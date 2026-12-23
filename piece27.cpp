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
    {"0845",
     "0757 0948 0A48 1648 1757 1848 1948 1A48 2335 2648 "
     "2848 2948 2A23 3435 3556 3635 3757 3848 3935 3A35 "
     "4657 4757 4857 4957 4A26 5756 5928 5A28 6757 6848 "
     "6948 6A48 7848 7957 7A57 8948 8A48",
     "56"},
    {"08455635",
     "0757 0923 0A23 1623 1757 1848 1923 1A23 2357 2623 "
     "2823 2923 2A23 3457 3657 3757 3848 3957 3A57 4657 "
     "4757 4857 4957 4A57 6757 6848 6923 6A23 7857 7957 "
     "7A57 8948 8A48",
     "57 59 5A"},
    {"5726",
     "0767 0868 0968 0A68 1767 1816 1967 1A16 2356 2823 "
     "2967 2A67 3467 3567 3607 3767 3867 3947 3A67 4567 "
     "4608 4767 4868 4968 4A67 5647 5916 5A16 6707 6808 "
     "6947 6A47 7867 7946 7A47 8946 8A67",
     "16"},
    {"2623",
     "1657 1757 1848 1957 1A57 3457 3528 3656 3757 3848 "
     "3957 3A57 4528 4656 4757 4838 4957 4A57 5628 5928 "
     "5A28 6757 6856 6956 6A56 7857 7957 7A57 8938 8A38",
     "07 08 09 0A 28 29 2A 57"},
    {"26230708",
     "1657 1757 1857 1957 1A57 3457 3528 3657 3757 3857 "
     "3957 3A57 4528 4657 4757 4857 4957 4A57 5628 5928 "
     "5A28 6757 6857 6957 6A57 7857 7957 7A57 8957 8A57",
     "09 0A 28 29 2A 57"},
    {"26230807",
     "1656 1757 1838 1938 1A38 3435 3528 3656 3757 3848 "
     "3948 3A48 4528 4656 4757 4838 4938 4A38 5628 5728 "
     "5928 5A28 6756 6838 6956 6A56 7838 7957 7A57 8938 "
     "8A38",
     "09 0A 28 29 2A"},
    {"26232835",
     "0757 0838 0938 0A38 1656 1757 1838 1938 1A38 3457 "
     "3656 3757 3857 3957 3A57 4656 4757 4838 4938 4A38 "
     "5645 5745 5945 5A45 6757 6838 6956 6A56 7838 7957 "
     "7A57 8938 8A38",
     "29 2A 45"},
    {"262307082835",
     "0957 0A57 1657 1757 1857 1957 1A57 3457 3657 3757 "
     "3857 3957 3A57 4657 4757 4857 4957 4A57 5645 5745 "
     "5945 5A45 6757 6857 6957 6A57 7857 7957 7A57 8957 "
     "8A57",
     "29 2A 45"},
    {"262308072835",
     "0938 0A38 1638 1738 1838 1938 1A38 3445 3656 3757 "
     "3856 3956 3A56 4638 4738 4838 4938 4A38 5645 5745 "
     "5945 5A45 6738 6838 6938 6A38 7838 7938 7A38 8938 "
     "8A38",
     "29 2A 45"},
    {"262328354534",
     "07389A 08389A 09389A 0A389A 16389A 17389A 18389A 19389A 1A389A 362914 "
     "373914 382914 392A14 3A2914 46389A 47389A 48389A 49389A 4A389A 56389A "
     "57379A 59389A 5A389A 67379A 68389A 69389A 6A389A 78389A 79379A 7A379A "
     "89389A 8A389A",
     "29 2A"},
    {"2623070828354529",
     "093414 0A0913 162A34 177934 182A15 192A9A 1A579A 2A5913 342A9A 362A9A "
     "372A15 382A15 392A9A 3A579A 462A9A 47579A 482A9A 492A9A 4A579A 562A9A "
     "572A13 592A9A 5A379A 67379A 682A9A 692A9A 6A579A 785713 79579A 7A579A "
     "892A9A 8A389A",
     ""},
    {"262307080A09191A28354529",
     "162A34 175734 182A34 2A5934 342A9A 362A9A 377945 382A45 392A9A 3A579A "
     "462A9A 47579A 482A9A 492A9A 4A579A 562A9A 577934 592A9A 5A379A 67379A "
     "682A9A 692A9A 6A579A 785734 79579A 7A579A 892A9A 8A389A",
     ""},
    {"2623080728354529",
     "0A0913 165934 178934 183915 193845 1A3845 2A3414 348913 362A15 372A15 "
     "463815 473815 483915 493815 4A3815 562A13 572A13 59389A 5A389A 67389A "
     "683915 69389A 6A389A 783414 79389A 7A389A 8A3915",
     "09 38 39 3A 89"},
    {"262308070A09191A28354529",
     "168934 178934 188945 2A5934 348934 368945 378945 395A39 3A8935 463838 "
     "473838 488945 495949 4A3838 568934 578934 59389A 5A389A 67389A 688A34 "
     "69389A 6A389A 788A34 79389A 7A389A 893845 8A3945",
     "38"},
    {"2623080728354529392A",
     "090A15 16569A 17579A 188A15 19389A 1A389A 34899A 368A9A 378A9A 3A8A9A "
     "468A9A 478A9A 488A15 498A9A 4A389A 56389A 57389A 598A9A 5A389A 678A9A "
     "688A15 698A9A 6A389A 788A15 798A9A 7A389A 89389A 8A389A",
     "0A 38"},
    {"2623080728354529392A0A09",
     "16569A 17579A 188915 19389A 1A389A 348A9A 36899A 37899A 388915 3A899A "
     "46899A 47899A 488915 49389A 4A899A 56389A 57389A 59899A 5A899A 67899A "
     "688915 69899A 6A899A 788915 79899A 7A899A 89389A 8A389A",
     ""},
    {"2623080728354529392A388A",
     "090A15 16569A 17579A 180A15 19789A 1A789A 34689A 36489A 37489A 3A899A "
     "46569A 47579A 480A15 49899A 4A899A 56789A 57689A 59899A 5A899A 67569A "
     "680A15 69899A 6A899A 780A15 79899A 7A899A 890A15",
     "0A"},
    {"26230A09191A28354529",
     "072A34 085934 162A34 175934 188A34 2A5934 342A34 365636 372A45 382A45 "
     "392A39 3A2A3A 463838 473838 488945 495636 4A3445 562A34 572A34 592A9A "
     "5A2A9A 672A34 688934 692A9A 6A2A9A 788934 792A34 7A5734 892A45 8A2A45",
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
  string root = "139A271424255815";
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
  auto direct = [&](string line) {
    if (!cap213(start213(root + line))) {
      fprintf(stderr, "Failed at %s\n", line.c_str());
      abort();
    }
    ++full;
  };
  auto split = [](int code) {
    string s;
    for (int i = 0; i < 3; i++, code /= 3) {
      int digit = code % 3;
      if (digit) {
        s += char('0' + i);
        s += digit == 1 ? '9' : 'A';
        s += char('0' + i);
        s += digit == 1 ? 'A' : '9';
      }
    }
    return s;
  };
  for (int i = 0; i < 9; i++) {
    string x = "08455635" + split(i);
    direct(x + "5746");
    direct(x + (i == 2 || i == 6 ? "5934" : "595A"));
    direct(x + (i == 1 || i == 3 ? "5A34" : "5A59"));
  }
  for (string p : {"", "0708", "0807"}) {
    string moves = "--5A595A34--59--34"
                   "343434343434343434"
                   "343434343434343434";
    if (p == "0708")
      moves = "--5A595A5A--59--59"
              "563434343456345656"
              "563434345656345634";
    if (p == "0807")
      moves = "--5A595A34--59--34"
              "343434343434343434"
              "343434343434343434";
    for (int i = 0; i < 27; ++i) {
      string w = moves.substr(2 * i, 2);
      if (w != "--")
        direct("2623" + p + split(i) + "283545" + w);
    }
  }
  int strong = 0;
  auto finish = [&](string s) {
    Board x = start213(root + "26230807" + s);
    assert(cap213(project(x, 0, 2, true)));
    ++strong;
  };
  for (string w : {"0934", "3889", "3A59", "8938", "392A388A0A5A"})
    finish("28354529" + w);
  finish("0A09191A283545293889");
  printf("Strong withdrawals %d\n", strong);
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, flexible, full, before + seen.size(), trials, fixedResponses);
}

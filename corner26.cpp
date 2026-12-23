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
    {"2623",
     "1635 1815 1935 1A15 3415 3528 3615 3728 3815 3915 "
     "3A15 4528 4615 4728 4815 4915 4A15 5628 5928 5A28 "
     "6715 6815 6915 6A15 7915 7A15 8928 8A15",
     "07 08 09 0A 15 17 28 29 2A 57 58 78"},
    {"26230708",
     "0935 0A35 1615 1735 1815 1928 1A15 3428 3528 3628 "
     "3757 3815 3928 3A28 4528 4628 4757 4815 4928 4A28 "
     "5628 5928 5A28 6757 6815 6928 6A28 7957 7A57 8915 "
     "8A15",
     "15 28 29 2A 57 58 78"},
    {"26230807",
     "1615 1715 1815 1915 1A15 3415 3528 3615 3715 3815 "
     "3915 3A15 4528 4615 4715 4815 4915 4A15 5628 5728 "
     "5828 5928 5A28 6715 6815 6915 6A15 7815 7915 7A15 "
     "8915 8A15",
     "09 0A 15 28 29 2A"},
    {"26232835",
     "0715 0815 0915 0A15 1534 1615 1715 1815 1915 1A15 "
     "3415 3615 3715 3815 3915 3A15 4615 4715 4815 4915 "
     "4A15 5634 5734 5834 5934 5A34 6715 6815 6915 6A15 "
     "7815 7915 7A15 8915 8A15",
     "29 2A 45"},
    {"262307082835",
     "0915 0A15 1534 1615 1715 1815 1915 1A15 3415 3615 "
     "3757 3815 3915 3A15 4615 4757 4815 4915 4A15 5634 "
     "5745 5834 5934 5A34 6757 6815 6915 6A15 7857 7957 "
     "7A57 8915 8A15",
     "29 2A 45"},
    {"262308072835",
     "0915 0A15 1534 1615 1715 1815 1915 1A15 3415 3615 "
     "3715 3858 3915 3A15 4615 4715 4858 4915 4A15 5634 "
     "5734 5845 5934 5A34 6715 6858 6915 6A15 7858 7915 "
     "7A15 8958 8A58",
     "29 2A 45"},
    {"26237835",
     "0757 0815 0915 0A15 1528 1615 1715 1815 1915 1A15 "
     "2815 2915 2A15 3415 3615 3757 3815 3915 3A15 4615 "
     "4757 4815 4915 4A15 5615 5737 5815 5915 5A15 6757 "
     "6815 6915 6A15 7957 7A57 8915 8A15",
     "45"},
    {"262307087835",
     "0957 0A57 1534 1615 1757 1815 1915 1A15 2857 2957 "
     "2A57 3457 3657 3757 3857 3957 3A57 4657 4757 4857 "
     "4957 4A57 5637 5737 5857 5937 5A37 6757 6857 6957 "
     "6A57 7957 7A57 8957 8A57",
     "45"},
    {"262307080A09191A28354529",
     "152A45 161534 171534 181534 2A5934 342A34 362A35 377935 382A35 392A35 "
     "3A7935 462A9A 475757 482A9A 492A9A 4A379A 562A9A 577934 582A9A 592A9A "
     "5A379A 677934 682A9A 692A9A 6A159A 787934 793745 7A5734 892A9A 8A159A",
     ""},
    {"262328354534",
     "07379A 08389A 09159A 0A159A 15379A 16159A 17159A 18159A 19159A 1A159A "
     "362A03 46159A 47379A 48389A 49159A 4A159A 56369A 57379A 58389A 59379A "
     "5A379A 67379A 68389A 69159A 6A159A 78389A 79379A 7A379A 89389A 8A389A",
     "29 2A 37 38 39 3A"},
    {"262328354534392A",
     "073A45 083A45 093A45 153A45 163A45 173A45 183A45 191513 293A45 361514 "
     "371514 381514 3A1514 46159A 471513 481513 49299A 4A299A 56299A 573A45 "
     "583A45 59299A 5A299A 671514 681514 69299A 6A299A 781513 791513 7A1514 "
     "891513 8A299A",
     "0A 1A"},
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
  string root = "139A27142425";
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
  root += "2623";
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
  for (string line : {"283545343736", "28354534392A0A3A", "28354534392A1A3A"})
    direct(line);
  int codes[] = {0, 1, 3, 4, 5, 9, 10, 11, 12, 13, 14, 15, 16, 17};
  auto check = [&](string p, string z, string answers) {
    assert(answers.size() == 28);
    for (int i = 0; i < 14; ++i) {
      string w = answers.substr(2 * i, 2);
      if (w != "--")
        direct(p + split(codes[i]) + z + "3545" + w);
    }
  };
  check("", "28", "--5A5A3459343434343434343434");
  check("0708", "28", "595A5A56--343434343456345656");
  check("", "78", "3456563434563434343456345656");
  check("0708", "78", "5757573457573457343457345757");
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, flexible, full, before + seen.size(), trials, fixedResponses);
}

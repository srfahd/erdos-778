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
    {"19",
     "231A56 241A35 261A35 271A45 281A35 341A56 351A35 361A45 371A45 "
     "381A45 391A45 3A1A45 451A45 461A35 471A35 481A35 491A35 4A1A35 "
     "561A56 571A57 671A35 681A35 691A35 6A1A35 781A35 791A56 7A2579 "
     "891A35 8A1A35",
     "07 08 09 0A 1A 25 29 2A 58 59 5A"},
    {"190A09",
     "072935 088935 1A2935 232945 242935 262935 272935 282935 2A2935 "
     "342956 352935 362945 372945 388945 392956 3A2945 452945 462935 "
     "472935 482935 492935 4A2935 562956 572957 582424 591A5A 5A0747 "
     "672935 688935 692935 6A2935 788935 792626 7A2935 891A35 8A8935",
     "25 29"},
    {"19091A",
     "0A079A 230A45 240A35 260A35 270A35 280A35 290A35 2A259A 340A56 "
     "350A35 360A45 370A45 380A45 39259A 3A259A 450A45 46079A 47259A "
     "48259A 49079A 4A079A 56089A 57089A 58089A 59089A 5A089A 67259A "
     "68259A 69079A 6A079A 78259A 79259A 7A259A 89259A 8A259A",
     "07 08 25"},
    {"19251A",
     "080747 232445 242335 262335 272335 282335 342A79 358A89 36297A "
     "372445 382656 392445 3A2445 452A79 46297A 472335 482335 492335 "
     "4A279A 562A79 572757 582879 59249A 5A239A 672335 682445 69279A "
     "6A279A 782335 79289A 7A289A 892445 8A2656",
     "07 09 0A 29 2A"},
    {"19291A",
     "07259A 08259A 09259A 0A259A 232A45 242A35 262A35 272A35 282A35 "
     "342525 352A35 36079A 37259A 38259A 39079A 3A279A 452A45 46079A "
     "47259A 48259A 49279A 4A259A 562A2A 572A2A 58287A 59289A 5A259A "
     "67259A 68259A 69259A 6A259A 78259A 79259A 7A259A 89259A 8A259A",
     "25 2A"},
    {"19581A",
     "07089A 080737 09089A 0A089A 236856 24297A 252A79 26297A 273835 "
     "286856 29289A 2A289A 340A79 35297A 36097A 370737 388A79 397878 "
     "3A7878 450A79 46097A 472525 48897A 49259A 4A259A 56097A 572626 "
     "59289A 5A789A 672525 68897A 69259A 6A259A 786856 79289A 7A089A "
     "898A8A 8A8989",
     ""},
    {"19591A",
     "07089A 080A59 09089A 0A089A 23289A 24289A 25279A 26289A 27259A "
     "28259A 29259A 2A259A 34789A 35789A 36789A 37289A 38259A 39259A "
     "3A079A 45789A 46259A 47089A 48259A 49079A 4A079A 56239A 57259A "
     "58789A 5A079A 67279A 68259A 69079A 6A079A 78259A 79259A 7A259A "
     "89259A 8A259A",
     ""},
    {"195A1A",
     "07089A 08095A 09089A 0A089A 23259A 24259A 25279A 26259A 27259A "
     "28259A 29259A 2A259A 34259A 35079A 36259A 37259A 38259A 39079A "
     "3A079A 45079A 46259A 47259A 48259A 49079A 4A079A 56079A 57259A "
     "58789A 59079A 67259A 68259A 69079A 6A079A 78259A 79259A 7A259A "
     "89259A 8A259A",
     ""},
    {"19091A0708",
     "23259A 24259A 26259A 27259A 28259A 29259A 2A259A 340A9A 350A9A "
     "360A9A 370A9A 380A9A 390A9A 3A0A9A 450A9A 460A9A 470A9A 480A9A "
     "490A9A 4A0A9A 560A9A 570A9A 580A9A 590A9A 5A0A9A 670A9A 680A9A "
     "690A9A 6A0A9A 780A9A 790A9A 7A0A9A 890A9A 8A0A9A",
     "0A 25"},
    {"19091A0807",
     "0A579A 230A9A 240A9A 250A37 260A9A 270A35 28579A 290A9A 2A259A "
     "340A9A 350A35 360A9A 370A37 380A9A 390A9A 3A0A9A 450A37 460A9A "
     "470A35 480A9A 490A9A 4A0A9A 560A37 570A57 580A37 590A37 5A0A59 "
     "670A35 680A9A 690A9A 6A0A9A 780A35 790A35 7A0A79 890A9A 8A789A",
     ""},
    {"19251A090A",
     "073A39 080737 232445 242335 262335 272335 282335 292A2A 342757 "
     "356A69 362757 372A2A 382656 39279A 3A279A 452A2A 462A2A 472A2A "
     "482656 49279A 4A279A 56289A 57289A 58289A 59279A 5A279A 672A2A "
     "684A49 69279A 6A279A 78289A 79289A 7A289A 89289A 8A289A",
     "2A"},
    {"19251A292A",
     "070A2A 080A2A 090A2A 0A5A2A 232445 242335 262335 272335 282335 "
     "34249A 35269A 36269A 37289A 38289A 39279A 3A279A 45269A 46269A "
     "47289A 48289A 49279A 4A279A 56249A 57289A 58289A 59279A 5A279A "
     "67289A 68289A 69279A 6A279A 78289A 79289A 7A289A 89289A 8A289A",
     ""},
    {"19291A2A25",
     "07099A 08589A 09079A 0A099A 23279A 24279A 26279A 27239A 28279A "
     "34279A 35279A 36569A 37359A 38589A 39279A 3A279A 45279A 46279A "
     "47459A 48589A 49459A 4A279A 56279A 57239A 58279A 59279A 5A279A "
     "67569A 68589A 69279A 6A569A 78589A 79589A 7A589A 89589A 8A589A",
     ""},
    {"19251A090A2A29",
     "075A2A 080737 232445 242335 262335 272335 282335 34249A 35249A "
     "36269A 37289A 38289A 39279A 3A279A 45239A 46269A 47289A 48289A "
     "49279A 4A279A 56239A 57289A 58289A 59279A 5A279A 67289A 68289A "
     "69279A 6A279A 78289A 79289A 7A289A 89289A 8A289A",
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
  int exits = 0, full = 0;
  string root = "139A1415161718";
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
      assert(w.size() == 6 && w[2] < w[3]);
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
  string pre = root.substr(0, root.size() - 2);
  for (string line : {"191A180A", "191A090A1807", "191A0A091857", "18190807",
                      "18190A092529", "18190A092925", "1819091A07080A25"}) {
    Board x = start213(pre + line);
    if (!cap213(project(x, 0, 1, true))) {
      fprintf(stderr, "Failed at %s\n", line.c_str());
      abort();
    }
    ++full;
  }
  printf("Exits %d full %d entries %zu calls %lld fixed replies %lld\n", exits,
         full, before + seen.size(), trials, fixedResponses);
}

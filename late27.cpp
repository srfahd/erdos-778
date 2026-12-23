#define ELEVEN_BOUND
#define ORDER_19_TIES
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
    {"",
     "0745 0824 0924 0A24 1624 1824 1924 1A24 2324 2425 2524 "
     "2624 2824 2924 2A24 3425 3524 3624 3724 3824 3924 3A24 "
     "4525 4625 4825 4925 4A25 5624 5824 5924 5A24 6724 6824 "
     "6924 6A24 7824 7924 7A24 8924 8A24",
     "47 57"},
    {"4725",
     "0757 0857 0957 0A57 1657 1857 1957 1A57 2357 2457 2657 "
     "2857 2957 2A57 3457 3557 3657 3757 3857 3957 3A57 4557 "
     "4657 4857 4957 4A57 5607 5857 5957 5A57 6757 6857 6957 "
     "6A57 7857 7957 7A57 8957 8A57",
     "57"},
    {"47255767",
     "0756 0816 0916 0A16 1816 1916 1A16 2326 2426 2624 2856 "
     "2926 2A26 3416 3578 3616 3756 3816 3916 3A16 4507 4607 "
     "4816 4916 4A16 5607 5807 5926 5A16 6824 6958 6A24 7807 "
     "7956 7A07 8916 8A16",
     "16"},
    {"472557671618",
     "0824 0924 0A78 1907 1A07 2324 2426 2624 2824 2924 2A24 "
     "3478 3578 3678 3778 3824 3978 3A78 4578 4678 4826 4978 "
     "4A78 5678 5807 5978 5A78 6824 6978 6A78 7837 7978 7A78 "
     "8924 8A24",
     "07"},
    {"4725576716180778",
     "0845 0908 0A08 1908 1A08 2308 2408 2608 2845 2908 2A08 "
     "3408 3508 3608 3724 3808 3908 3A08 4508 4608 4808 4908 "
     "4A08 5608 5908 5A08 6808 6908 6A08 7937 7A37 8908 8A08",
     "58"},
    {"47255767161807785808",
     "09379A 0A379A 19379A 1A379A 23289A 24289A 26289A 29289A 2A289A "
     "347A9A 35289A 367A9A 387A9A 39289A 3A289A 45289A 46289A 487A9A "
     "49289A 4A289A 56289A 59289A 5A289A 687A9A 69289A 6A289A 79379A "
     "7A379A 897A9A 8A799A",
     "28 37"},
    {"472557671618077858082845",
     "09249A 0A249A 19249A 1A249A 23249A 29249A 2A249A 34269A 35249A "
     "36249A 37569A 38249A 39249A 3A249A 462425 48269A 49249A 4A249A "
     "56249A 59249A 5A249A 68249A 69249A 6A249A 79379A 7A379A 89249A "
     "8A249A",
     "24 26"},
    {"4725576716180778580828452426",
     "09239A 0A239A 19239A 1A239A 23469A 29239A 2A239A 347A9A 355648 "
     "363748 37469A 38299A 392A9A 3A299A 465625 48299A 492A9A 4A299A "
     "685625 695625 6A5625 79379A 7A379A 892A9A 8A299A",
     "56 59 5A"},
    {"47255767161807785808284524265623",
     "09379A 0A379A 19379A 1A379A 29379A 2A379A 347A9A 357A9A 367A9A "
     "387A9A 397A9A 3A799A 46379A 48379A 49379A 4A379A 59379A 5A379A "
     "68379A 69379A 6A379A 79379A 7A379A 89379A 8A379A",
     "37"},
    {"472557671618077858082845242656233779",
     "347A9A 357A9A 367A9A 387A9A 397A9A 3A7A9A 467A9A 487A9A 497A9A "
     "4A7A9A 597A9A 5A7A9A 687A9A 697A9A 6A7A9A 897A9A 8A7A9A",
     "09 0A 19 1A 29 2A 7A"},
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
  string root = "139A17142715";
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
  root += "4725576716180778";
  auto strong = [&](string line, int u = 0, int v = 1) {
    Board x = start213(root + line);
    if (!cap213(project(x, u, v, true))) {
      fprintf(stderr, "Failed at %s\n", line.c_str());
      abort();
    }
    ++full;
  };
  auto split = [](int code) {
    string s;
    assert(0 <= code && code < 27);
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
  string table = "--1A19080845084508";
  for (int i = 1; i < 9; i++)
    strong(split(i) + "58" + table.substr(2 * i, 2));
  root += "5808";
  strong("3745");
  strong("28452623");
  strong("284524265936");
  strong("284524265A36");
  root += "2845242656233779";
  strong("0939");
  strong("0A34");
  strong("7A34");
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, flexible, full, before + seen.size(), trials, fixedResponses);
}

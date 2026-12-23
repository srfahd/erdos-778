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
    {"28154856",
     "0725 0825 0925 0A25 1625 1825 1925 1A25 2325 2425 2545 "
     "2625 2725 2925 2A25 3425 3545 3625 3725 3825 3925 3A25 "
     "4625 4725 4925 4A25 5745 5845 5958 5A25 6725 6825 6925 "
     "6A25 7825 7925 7A25 8925 8A25",
     "45"},
    {"48157856",
     "0757 0858 0925 0A25 1625 1858 1916 1A16 2325 2425 2545 "
     "2625 2725 2825 2925 2A25 3425 3545 3625 3757 3858 3925 "
     "3A25 4625 4757 4925 4A25 5745 5845 5957 5A16 6757 6858 "
     "6925 6A25 7957 7A57 8958 8A58",
     "45"},
    {"281548564525",
     "0757 0858 0958 0A58 1658 1858 1916 1A16 2326 2426 2658 "
     "2726 2926 2A26 3458 3516 3658 3757 3858 3958 3A58 4658 "
     "4757 4958 4A58 5868 5916 5A16 6757 6858 6958 6A58 7858 "
     "7957 7A57 8958 8A58",
     "57"},
    {"481578564525",
     "0757 0858 0957 0A57 1657 1858 1916 1A16 2357 2457 2657 "
     "2757 2858 2957 2A57 3457 3516 3657 3757 3858 3957 3A57 "
     "4657 4757 4957 4A57 5868 5916 5A16 6757 6858 6957 6A57 "
     "7957 7A57 8958 8A58",
     "57"},
    {"2815485645255707",
     "0858 0916 0A16 1658 1816 1916 1A16 2326 2426 2623 2726 "
     "2926 2A26 3416 3516 3658 3716 3868 3916 3A16 4658 4716 "
     "4916 4A16 5868 5916 5A16 6758 6858 6958 6A58 7916 7A16 "
     "8958 8A58",
     "78"},
    {"4815785645255707",
     "0858 0916 0A16 1658 1816 1916 1A16 2316 2416 2658 2767 "
     "2916 2A16 3416 3516 3658 3767 3868 3916 3A16 4658 4767 "
     "4916 4A16 5868 5916 5A16 6737 6858 6958 6A58 7967 7A67 "
     "8958 8A58",
     "28"},
    {"28154856452557077867",
     "0868 0968 0A68 1658 1868 1916 1A16 2326 2426 2726 2926 "
     "2A26 3468 3568 3658 3768 3868 3968 3A68 4658 4768 4968 "
     "4A68 5868 5968 5A68 6858 6958 6A58 7968 7A68 8968 8A68",
     "26"},
    {"281548564525570778672623",
     "0858 0958 0A58 1658 1868 1916 1A16 2468 2768 2968 2A68 "
     "3458 3568 3658 3858 3958 3A58 4658 4758 4958 4A58 5868 "
     "5968 5A68 6858 6958 6A58 7958 7A58 8958 8A58",
     "37"},
    {"2815485645255707786726233718",
     "0858 0958 0A58 1658 1916 1A16 2458 2958 2A58 3458 3568 "
     "3658 3858 3958 3A58 4658 4758 4958 4A58 5868 5968 5A68 "
     "6858 6958 6A58 7958 7A58 8958 8A58",
     "27"},
    {"28154856452557077867262337182724",
     "0858 0947 0A47 1647 1916 1A16 2947 2A47 3458 3547 3647 "
     "3858 3947 3A47 4658 4958 4A58 5868 5947 5A47 6858 6947 "
     "6A47 7947 7A47 8958 8A58",
     "47"},
    {"281548564525570778672623371827244779",
     "08589A 097A9A 0A589A 16589A 19169A 1A169A 2A2905 34589A 357A9A 36589A "
     "38589A "
     "39589A 3A589A 46589A 497A9A 4A589A 58689A 597A9A 5A689A 68589A 69589A "
     "6A589A "
     "7A6905 89589A 8A589A",
     "29"},
    {"28154856452557077867262337182724090A1A194779",
     "08589A 167A9A 2A2945 347A9A 357A9A 367A9A 38589A 397A9A 3A589A 467A9A "
     "497A9A "
     "4A589A 58689A 597A9A 5A689A 68589A 697A9A 6A589A 7A6945 89589A 8A589A",
     "29"},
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
  string root = "139A1714";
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
  root += "28154856452557077867262337182724";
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
  string table = "--5A595A2A--59--29";
  for (int i = 1; i < 9; i++)
    if (i != 5 && i != 7)
      strong(split(i) + "47" + table.substr(2 * i, 2));
  strong("47792916");
  strong("090A1A1947792916");
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, flexible, full, before + seen.size(), trials, fixedResponses);
}

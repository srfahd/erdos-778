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
    {"5728",
     "0807 0907 0A07 1647 1747 1837 1937 1A37 3408 3547 "
     "3647 3707 3847 3947 3A47 4537 4637 4707 4837 4937 "
     "4A37 5637 5937 5A37 6737 6837 6937 6A37 7837 7937 "
     "7A37 8937 8A37",
     "07 29 2A"},
    {"07085728",
     "1637 1837 1937 1A37 3478 3547 3647 3847 3947 3A47 "
     "4537 4637 4837 4937 4A37 5637 5937 5A37 6737 6837 "
     "6937 6A37 7978 7A37 8937 8A37",
     "09 0A 17 29 2A 37 47 78"},
    {"070857283747",
     "1678 1867 1978 1A78 3478 3578 3678 3834 3978 3A78 "
     "4578 4678 4878 4978 4A78 5678 5978 5A78 6778 6878 "
     "6978 6A78 7978 7A78 8978 8A78",
     "09 0A 17 29 2A 78"},
    {"070857281737",
     "0947 0A47 1618 1847 1918 1A18 2947 2A47 3478 3547 "
     "3647 3847 3947 3A47 4578 4678 4847 4978 4A78 5647 "
     "5947 5A47 6747 6847 6947 6A47 7847 7947 7A47 8947 "
     "8A47",
     "47"},
    {"070857287837",
     "0947 0A47 1647 1747 1847 1947 1A47 2947 2A47 3447 "
     "3547 3647 3847 3947 3A47 4547 4647 4838 4947 4A47 "
     "5647 5947 5A47 6747 6847 6947 6A47 7947 7A47 8947 "
     "8A47",
     "47"},
    {"0708572817374778",
     "0967 0A67 1618 1918 1A18 2967 2A67 3418 3518 3618 "
     "3867 3918 3A18 4518 4618 4818 4918 4A18 5618 5918 "
     "5A18 6738 6818 6918 6A18 7967 7A67 8918 8A18",
     "18"},
    {"0708572878374767",
     "090A58 0A0958 16349A 177958 187A9A 197A9A 1A799A 292A58 2A2958 347A9A "
     "357A9A 367A9A 387A9A 397A9A 3A799A 45799A 46799A 487A9A 497A9A 4A799A "
     "567A9A 597A9A 5A799A 687A9A 697A9A 6A799A 797A58 7A7958 897A9A 8A799A",
     ""},
    {"07085728090A78374767",
     "16349A 177A58 187A9A 197A9A 1A7A9A 292A58 2A7A58 347A9A 357A9A 367A9A "
     "387A9A 397A9A 3A7A9A 457A9A 467A9A 487A9A 497A9A 4A7A9A 567A9A 597A9A "
     "5A7A9A 687A9A 697A9A 6A7A9A 797A58 7A7958 897A9A 8A7A9A",
     ""},
    {"070857280A0978374767",
     "16349A 177958 18799A 19799A 1A799A 297958 2A2958 34799A 35799A 36799A "
     "38799A 39799A 3A799A 45799A 46799A 48799A 49799A 4A799A 56799A 59799A "
     "5A799A 68799A 69799A 6A799A 797A58 7A7958 89799A 8A799A",
     ""},
    {"07085728191A78374767",
     "090A58 0A0958 16349A 177A58 187A9A 292A58 2A2958 347A9A 357A9A 367A9A "
     "387A9A 397A9A 3A7A9A 457A9A 467A9A 487A9A 497A9A 4A7A9A 567A9A 597A9A "
     "5A7A9A 687A9A 697A9A 6A7A9A 797A58 7A7958 897A9A 8A7A9A",
     ""},
    {"07085728090A191A78374767",
     "16399A 177A34 187A9A 292A34 2A7A34 347A9A 357A9A 367A9A 387A9A 397A9A "
     "3A7A9A 457A9A 467A9A 487A9A 497A9A 4A7A9A 567A9A 597A9A 5A7A9A 687A9A "
     "697A9A 6A7A9A 797A34 7A7958 897A9A 8A7A9A",
     ""},
    {"070857280A09191A78374767",
     "16349A 177A58 187A9A 292A58 2A2958 347A9A 357A9A 367A9A 387A9A 397A9A "
     "3A799A 457A9A 467A9A 487A9A 497A9A 4A799A 567A9A 597A9A 5A799A 687A9A "
     "697A9A 6A799A 797A58 7A7958 897A9A 8A799A",
     ""},
    {"070857281A1978374767",
     "090A58 0A0958 16349A 177958 18799A 292A58 2A2958 34799A 35799A 36799A "
     "38799A 39799A 3A799A 45799A 46799A 48799A 49799A 4A799A 56799A 59799A "
     "5A799A 68799A 69799A 6A799A 797A58 7A7958 89799A 8A799A",
     ""},
    {"07085728090A1A1978374767",
     "16349A 177A58 187A9A 292A58 2A2958 347A9A 357A9A 367A9A 387A9A 397A9A "
     "3A799A 457A9A 467A9A 487A9A 497A9A 4A799A 567A9A 597A9A 5A799A 687A9A "
     "697A9A 6A799A 797A58 7A7958 897A9A 8A799A",
     ""},
    {"070857280A091A1978374767",
     "163A9A 177934 18799A 297934 2A2934 34799A 35799A 36799A 38799A 39799A "
     "3A799A 45799A 46799A 48799A 49799A 4A799A 56799A 59799A 5A799A 68799A "
     "69799A 6A799A 797A58 7A7934 89799A 8A799A",
     ""},
    {"07085728292A78374767",
     "090A58 0A7A58 16349A 177A58 187A9A 197A9A 1A7A9A 347A9A 357A9A 367A9A "
     "387A9A 397A9A 3A7A9A 457A9A 467A9A 487A9A 497A9A 4A7A9A 567A9A 597A9A "
     "5A7A9A 687A9A 697A9A 6A7A9A 797A58 7A7958 897A9A 8A7A9A",
     ""},
    {"07085728090A292A78374767",
     "16399A 177A34 187A9A 197A9A 1A7A9A 347A9A 357A9A 367A9A 387A9A 397A9A "
     "3A7A9A 457A9A 467A9A 487A9A 497A9A 4A7A9A 567A9A 597A9A 5A7A9A 687A9A "
     "697A9A 6A7A9A 797A34 7A1758 897A9A 8A7A9A",
     ""},
    {"070857280A09292A78374767",
     "16349A 177A58 187A9A 197A9A 1A799A 347A9A 357A9A 367A9A 38799A 397A9A "
     "3A799A 457A9A 467A9A 487A9A 497A9A 4A799A 567A9A 597A9A 5A799A 687A9A "
     "697A9A 6A799A 797A58 7A7958 897A9A 8A799A",
     ""},
    {"07085728191A292A78374767",
     "090A34 0A7A34 16399A 177A34 187A9A 347A9A 357A9A 367A9A 387A9A 397A9A "
     "3A7A9A 457A9A 467A9A 487A9A 497A9A 4A7A9A 567A9A 597A9A 5A7A9A 687A9A "
     "697A9A 6A7A9A 797A34 7A7958 897A9A 8A7A9A",
     ""},
    {"07085728090A191A292A78374767",
     "16399A 177A34 187A9A 347A9A 357A9A 367A9A 387A9A 397A9A 3A7A9A 457A9A "
     "467A9A 487A9A 497A9A 4A7A9A 567A9A 597A9A 5A7A9A 687A9A 697A9A 6A7A9A "
     "797A34 7A3958 897A9A 8A7A9A",
     ""},
    {"070857280A09191A292A78374767",
     "16349A 177A34 187A9A 347A9A 357A9A 367A9A 387A9A 397A9A 3A7A9A 457A9A "
     "467A9A 487A9A 497A9A 4A7A9A 567A9A 597A9A 5A7A9A 687A9A 697A9A 6A7A9A "
     "797A34 7A7958 897A9A 8A7A9A",
     ""},
    {"070857281A19292A78374767",
     "090A58 0A0958 16349A 177A58 187A9A 347A9A 357A9A 367A9A 387A9A 397A9A "
     "3A799A 457A9A 467A9A 487A9A 497A9A 4A799A 567A9A 597A9A 5A799A 687A9A "
     "697A9A 6A799A 797A58 7A7958 897A9A 8A799A",
     ""},
    {"07085728090A1A19292A78374767",
     "16349A 177A34 187A9A 347A9A 357A9A 367A9A 387A9A 397A9A 3A7A9A 457A9A "
     "467A9A 487A9A 497A9A 4A7A9A 567A9A 597A9A 5A7A9A 687A9A 697A9A 6A7A9A "
     "797A34 7A7958 897A9A 8A7A9A",
     ""},
    {"070857280A091A19292A78374767",
     "16349A 177934 18799A 34799A 35799A 36799A 38799A 39799A 3A799A 45799A "
     "46799A 48799A 49799A 4A799A 56799A 59799A 5A799A 68799A 69799A 6A799A "
     "797A58 7A7934 89799A 8A799A",
     ""},
    {"070857282A2978374767",
     "097958 0A0958 16349A 177958 18799A 19799A 1A799A 34799A 35799A 36799A "
     "38799A 39799A 3A799A 45799A 46799A 48799A 49799A 4A799A 56799A 59799A "
     "5A799A 68799A 69799A 6A799A 797A58 7A7958 89799A 8A799A",
     ""},
    {"07085728090A2A2978374767",
     "16349A 177A58 187A9A 197A9A 1A799A 347A9A 357A9A 367A9A 38799A 397A9A "
     "3A799A 457A9A 467A9A 487A9A 497A9A 4A799A 567A9A 597A9A 5A799A 687A9A "
     "697A9A 6A799A 797A58 7A7958 897A9A 8A799A",
     ""},
    {"070857280A092A2978374767",
     "163A9A 177934 18799A 19799A 1A799A 34799A 35799A 36799A 38799A 39799A "
     "3A799A 45799A 46799A 48799A 49799A 4A799A 56799A 59799A 5A799A 68799A "
     "69799A 6A799A 791758 7A7934 89799A 8A799A",
     ""},
    {"07085728191A2A2978374767",
     "090A58 0A0958 16349A 177A58 187A9A 347A9A 357A9A 367A9A 387A9A 397A9A "
     "3A799A 457A9A 467A9A 487A9A 497A9A 4A799A 567A9A 597A9A 5A799A 687A9A "
     "697A9A 6A799A 797A58 7A7958 897A9A 8A799A",
     ""},
    {"07085728090A191A2A2978374767",
     "16349A 177A34 187A9A 347A9A 357A9A 367A9A 387A9A 397A9A 3A7A9A 457A9A "
     "467A9A 487A9A 497A9A 4A7A9A 567A9A 597A9A 5A7A9A 687A9A 697A9A 6A7A9A "
     "797A34 7A7958 897A9A 8A7A9A",
     ""},
    {"070857280A09191A2A2978374767",
     "16349A 177934 18799A 34799A 35799A 36799A 38799A 39799A 3A799A 45799A "
     "46799A 48799A 49799A 4A799A 56799A 59799A 5A799A 68799A 69799A 6A799A "
     "797A58 7A7934 89799A 8A799A",
     ""},
    {"070857281A192A2978374767",
     "097934 0A0934 163A9A 177934 18799A 34799A 35799A 36799A 38799A 39799A "
     "3A799A 45799A 46799A 48799A 49799A 4A799A 56799A 59799A 5A799A 68799A "
     "69799A 6A799A 797A58 7A7934 89799A 8A799A",
     ""},
    {"07085728090A1A192A2978374767",
     "16349A 177934 18799A 34799A 35799A 36799A 38799A 39799A 3A799A 45799A "
     "46799A 48799A 49799A 4A799A 56799A 59799A 5A799A 68799A 69799A 6A799A "
     "797A58 7A7934 89799A 8A799A",
     ""},
    {"070857280A091A192A2978374767",
     "163A9A 177934 18799A 34799A 35799A 36799A 38799A 39799A 3A799A 45799A "
     "46799A 48799A 49799A 4A799A 56799A 59799A 5A799A 68799A 69799A 6A799A "
     "793A58 7A7934 89799A 8A799A",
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
  string root = "139A2714242558152623";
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
  root += "07085728";
  for (string a : {"", "090A", "0A09"})
    for (string b : {"", "191A", "1A19"})
      for (string c : {"", "292A", "2A29"}) {
        string line = a + b + c + "173747781834";
        if (!cap213(start213(root + line))) {
          fprintf(stderr, "Failed at %s\n", line.c_str());
          abort();
        }
        ++full;
      }
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, flexible, full, before + seen.size(), trials, fixedResponses);
}

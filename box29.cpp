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

const string base29 = "139A2914242515162623";
int ordinary, strong;
void test(string path, string item, bool requireFour = false) {
  assert(path.size() % 4 == 0 && item.size() == 6);
  Board x = start213(base29 + path + item.substr(0, 4));
  Board y = project(x, label(item[4]), label(item[5]), requireFour);
  if (!(requireFour ? cap213(y) : verify213(y))) {
    fprintf(stderr, "Failed %s/%s\n", path.c_str(), item.c_str());
    abort();
  }
  if (requireFour)
    ++strong;
  else
    ++ordinary;
}
struct Stage {
  string path, exits, others;
};
const Stage branch[] = {
    {"",
     "342A9A 352A9A 362A9A 37279A 38289A 392A9A 3A2A9A 452A9A 462A9A 47279A "
     "48289A 492A9A 4A2A9A 562A9A 57279A 58289A 592A9A 5A2A9A 67279A 68289A "
     "692A9A 6A2A9A 78689A 792A9A 7A2A9A 892A9A 8A2A9A",
     ""},
    {"2728",
     "342A9A 352A9A 362A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A 482A9A 492A9A "
     "4A2A9A 562A9A 582A9A 592A9A 5A2A9A 682A9A 692A9A 6A2A9A 792A9A 7A2A9A "
     "892A9A 8A2A9A",
     "37 47 57 67 78"},
    {"1718",
     "34289A 35289A 36289A 37289A 382A9A 392A9A 3A2A9A 45289A 46289A 47289A "
     "482A9A 492A9A 4A2A9A 56289A 57289A 582A9A 592A9A 5A2A9A 67289A 682A9A "
     "692A9A 6A2A9A 78289A 792A9A 7A2A9A 892A9A 8A2A9A",
     ""},
    {"17182728",
     "34089A 35089A 36089A 37789A 382A9A 392A9A 3A2A9A 45089A 46089A 47789A "
     "482A9A 492A9A 4A2A9A 56089A 57789A 582A9A 592A9A 5A2A9A 67789A 682A9A "
     "692A9A 6A2A9A 78479A 792A9A 7A2A9A 892A9A 8A2A9A",
     ""},
    {"17182827",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A 472A9A "
     "482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A 672A9A 682A9A "
     "692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     ""},
    {"07081718",
     "34289A 35289A 36289A 37289A 38289A 392A9A 3A2A9A 45289A 46289A 47289A "
     "48289A 492A9A 4A2A9A 56289A 57289A 58289A 592A9A 5A2A9A 67289A 68289A "
     "692A9A 6A2A9A 78289A 792A9A 7A2A9A 892A9A 8A2A9A",
     ""},
    {"070817182728",
     "34789A 35789A 36789A 37789A 38789A 392A9A 3A2A9A 45789A 46789A 47789A "
     "48789A 492A9A 4A2A9A 56789A 57789A 58789A 592A9A 5A2A9A 67789A 68789A "
     "692A9A 6A2A9A 78479A 797A9A 7A799A 892A9A 8A2A9A",
     ""},
    {"070817182827",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A 472A9A "
     "482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A 672A9A 682A9A "
     "692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     ""},
    {"07081817",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A 472A9A "
     "482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A 672A9A 682A9A "
     "692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     ""},
    {"070818172728",
     "342A9A 352A9A 362A9A 372A9A 382A9A 392A9A 3A2A9A 452A9A 462A9A 472A9A "
     "482A9A 492A9A 4A2A9A 562A9A 572A9A 582A9A 592A9A 5A2A9A 672A9A 682A9A "
     "692A9A 6A2A9A 782A9A 792A9A 7A2A9A 892A9A 8A2A9A",
     ""},
    {"27280A09372A",
     "08079A 171845 18179A 19179A 1A189A 34089A 35089A 36089A 38679A 39089A "
     "3A089A 45089A 46089A 47679A 48579A 49089A 4A089A 56089A 57679A 58679A "
     "59089A 5A089A 67579A 68479A 69089A 6A089A 787A45 79679A 7A579A 89579A "
     "8A679A",
     "07"},
    {"27280A09782A",
     "08379A 18379A 19189A 1A189A 34679A 35799A 367A9A 377A45 38479A 39579A "
     "3A479A 457A9A 467A9A 477A35 48379A 497A9A 4A799A 567A9A 577A34 58379A "
     "597A9A 5A799A 677A34 68379A 697A9A 6A799A 79379A 7A379A 89379A 8A379A",
     "07 17"},
    {"27280A09372A0708",
     "17789A 18579A 19189A 1A189A 34789A 35789A 36789A 38579A 39789A 3A789A "
     "45789A 46789A 47789A 48789A 49789A 4A789A 56789A 57789A 58679A 59789A "
     "5A789A 67789A 68479A 69789A 6A789A 787A45 79789A 7A789A 89479A 8A799A",
     ""},
};

int main() {
  int stages = 0;
  for (auto line : branch) {
    Board x = start213(base29 + line.path);
    bool covered[11][11] = {};
    auto mark = [&](string e) {
      int a = label(e[0]), b = label(e[1]);
      assert(a < b && x.freeMove(a, b) && !covered[a][b]);
      covered[a][b] = true;
    };
    istringstream moves(line.exits), remaining(line.others);
    string w;
    while (moves >> w) {
      mark(w);
      if (stages < 10)
        assert(w.substr(4) == "9A" && (w[2] >= '2' || w[3] < '9'));
      test(line.path, w);
    }
    while (remaining >> w) {
      assert(w.size() == 2);
      mark(w);
    }
    for (int i = 0; i < 11; ++i)
      for (int j = i + 1; j < 11; ++j)
        assert((x.freeMove(i, j) && (stages >= 10 || i >= 3)) == covered[i][j]);
    ++stages;
  }
  assert(stages == 13);
  string v = "2728";
  test(v, "372A56");
  test(v, "782A35");
  for (string p : {"090A", "090A191A"}) {
    test(v + p, "372A45");
    test(v + p, "782A34");
  }
  test(v + "090A1A19", "372A46");
  test(v + "090A1A19", "782A45");
  test(v + "0A091A19", "377945");
  test(v + "0A091A19", "787934");

  for (string a : {"", "0708", "0807"})
    for (string b : {"", "1718", "1817"})
      for (string c : {"", "090A", "0A09"})
        for (string d : {"", "191A", "1A19"}) {
          string p = a + b + c + d + "2A27";
          for (int i = 3; i < 11; ++i)
            for (int j = i + 1; j < 11; ++j) {
              if (i == 9)
                continue;
              string item;
              item += "0123456789A"[i];
              item += "0123456789A"[j];
              test(p, item + "28" + (j <= 8 ? "9A" : i <= 6 ? "78" : "34"));
            }
        }
  printf("Ordinary %d entries %zu calls %lld fixed replies %lld\n", ordinary,
         seen.size(), trials, fixedResponses);
  fflush(stdout);
  seen.clear();
  test(v + "0A09782A", "073602", true);
  test(v + "0A09782A", "173502", true);
  for (string a : {"", "0708", "0807"})
    for (string b : {"", "1718", "1817"})
      for (string c : {"", "090A", "0A09"})
        for (string d : {"", "191A", "1A19"})
          assert(cap213(start213(base29 + v + a + b + c + d + "2A34")));
  printf("Strong %d direct 81 entries %zu calls %lld fixed replies %lld\n",
         strong, seen.size(), trials, fixedResponses);
}

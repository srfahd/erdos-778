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

const string base29 = "139A291424252623";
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
     "16159A 17159A 18159A 342A9A 35279A 36159A 37159A 38159A 392A9A 3A2A9A "
     "45279A 46159A 47159A 48159A 492A9A 4A2A9A 56279A 592A9A 5A2A9A 67359A "
     "68159A 692A9A 6A2A9A 78159A 792A9A 7A2A9A 892A9A 8A2A9A",
     "07 08 09 0A 15 19 1A 27 28 2A 57 58"},
    {"0708",
     "16159A 17159A 18159A 2A289A 34289A 35289A 36289A 37289A 38159A 392A9A "
     "3A2A9A 45289A 46289A 47289A 482A9A 492A9A 4A2A9A 56289A 57289A 58279A "
     "592A9A 5A2A9A 67289A 68159A 692A9A 6A2A9A 78159A 792A9A 7A2A9A 892A9A "
     "8A2A9A",
     "09 0A 15 19 1A 27 28"},
    {"5728",
     "07089A 08079A 15189A 16159A 17189A 18159A 2A279A 34159A 35089A 36089A "
     "37479A 38159A 392A9A 3A2A9A 45089A 46089A 47379A 48159A 492A9A 4A2A9A "
     "56189A 58079A 592A9A 5A2A9A 67089A 68179A 692A9A 6A2A9A 78379A 892A9A "
     "8A2A9A",
     "09 0A 19 1A 27 79 7A"},
    {"2A27",
     "08079A 16159A 17159A 18159A 28459A 34159A 35289A 36159A 37159A 38159A "
     "45289A 46159A 47159A 48159A 56289A 57289A 58079A 67159A 68159A 78159A",
     "07 09 0A 15 19 1A 39 3A 49 4A 59 5A 69 6A 79 7A 89 8A"},
    {"2A270708",
     "15459A 16159A 17159A 18159A 34289A 35289A 36289A 37289A 38159A 45289A "
     "46289A 47289A 48159A 56289A 57289A 58289A 67289A 68159A 78159A",
     "09 0A 19 1A 28 39 3A 49 4A 59 5A 69 6A 79 7A 89 8A"},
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
      assert(w.substr(4) == "9A" && (w[2] >= '2' || w[3] < '9'));
      test(line.path, w);
    }
    while (remaining >> w) {
      assert(w.size() == 2);
      mark(w);
    }
    for (int i = 0; i < 11; ++i)
      for (int j = i + 1; j < 11; ++j)
        assert((x.freeMove(i, j)) == covered[i][j]);
    ++stages;
  }
  assert(stages == 5);
  string table[][2] = {
      {"797A7A", "7A3414"}, {"797A34", "7A3413"}, {"793414", "7A3413"},
      {"790A34", "7A0A34"}, {"792A34", "7A2A34"}, {"792A34", "7A6756"},
      {"797834", "7A2734"}, {"792A34", "7A6756"}, {"797834", "7A2A34"}};
  int index = 0;
  for (string one : {"", "191A", "1A19"})
    for (string zero : {"", "090A", "0A09"}) {
      string p = zero + one;
      test("5728" + p, table[index][0]);
      test("5728" + p, table[index][1]);
      ++index;
      for (string q : {"", "0708"})
        for (char i : string("345678"))
          for (char j : string("9A")) {
            string item;
            item += i;
            item += j;
            test("2A27" + q + p, item + (i <= '6' ? "2878" : "2834"));
          }
    }
  printf("Ordinary %d entries %zu calls %lld fixed replies %lld\n", ordinary,
         seen.size(), trials, fixedResponses);
  fflush(stdout);
  seen.clear();
  for (string one : {"", "191A", "1A19"})
    for (string zero : {"", "090A", "0A09"}) {
      string p = "2A270708" + zero + one;
      assert(cap213(start213(base29 + p + "2835")));
    }
  printf("Direct 9 entries %zu calls %lld fixed replies %lld\n", seen.size(),
         trials, fixedResponses);
}

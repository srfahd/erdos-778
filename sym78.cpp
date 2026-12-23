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

const string base29 = "139A7814242515162623";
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
     "09379A 0A379A 19379A 1A379A 29379A 2A379A 34089A 35079A 36079A 39679A "
     "3A479A 45079A 46079A 49379A 4A379A 56079A 59379A 5A379A 69379A 6A379A "
     "79179A 7A079A 89089A 8A389A",
     "07 08 17 18 27 28 37 38 47 48 57 58 67 68"},
    {"0708",
     "18379A 19189A 1A189A 28379A 29289A 2A289A 34579A 35479A 36479A 38479A "
     "39479A 3A479A 45379A 46379A 48379A 49379A 4A379A 56379A 58379A 59379A "
     "5A379A 68379A 69379A 6A379A 79379A 7A379A 89379A 8A379A",
     "09 0A 17 27 37 47 57 67"},
    {"07081718",
     "09379A 0A379A 19379A 1A379A 28379A 29289A 2A289A 34579A 35479A 36479A "
     "38479A 39479A 3A479A 45379A 46379A 48379A 49379A 4A379A 56379A 58379A "
     "59379A 5A379A 68379A 69379A 6A379A 79379A 7A379A 89379A 8A379A",
     "27 37 47 57 67"},
    {"070817182737",
     "09289A 0A289A 19289A 1A289A 28349A 29289A 2A289A 34289A 35289A 36289A "
     "38479A 39289A 3A289A 45289A 46289A 48579A 49289A 4A289A 56289A 58479A "
     "59289A 5A289A 68479A 69289A 6A289A 79479A 7A479A 89479A 8A479A",
     "47 57 67"},
    {"090A1A193727",
     "28489A 29479A 2A479A 34369A 35349A 36349A 38589A 39369A 3A349A 45679A "
     "46579A 47679A 48589A 49679A 4A679A 56479A 57679A 58689A 59679A 5A479A "
     "67579A 68589A 697A9A 6A479A 79679A 7A579A 89689A 8A689A",
     "07 08 17 18"},
    {"090A1A1937270708",
     "18179A 28679A 29579A 2A679A 34679A 35479A 36479A 387A9A 39579A 3A479A "
     "457A9A 467A9A 47679A 487A9A 49679A 4A579A 567A9A 57679A 58479A 597A9A "
     "5A799A 67479A 68479A 697A9A 6A799A 79579A 7A679A 89479A 8A479A",
     "17"},
    {"090A1A1937270807",
     "17189A 181737 28489A 29489A 2A489A 348A9A 35489A 36489A 38489A 39489A "
     "3A489A 458A9A 468A9A 47899A 48689A 498A9A 4A899A 568A9A 578A9A 58489A "
     "598A9A 5A489A 678A9A 68489A 698A9A 6A489A 798A9A 7A899A 89489A 8A489A",
     ""},
    {"090A1A19372707081718",
     "28479A 297A9A 2A479A 347A9A 357A9A 367A9A 387A9A 397A9A 3A799A 457A9A "
     "467A9A 487A9A 497A9A 4A799A 56479A 58479A 59479A 5A479A 68479A 69479A "
     "6A479A 79479A 7A479A 89479A 8A479A",
     "47 57 67"},
    {"090A1A193727070817184757",
     "287A9A 297A9A 2A799A 347A9A 357A9A 367A9A 387A9A 397A9A 3A799A 457A9A "
     "467A9A 487A9A 497A9A 4A799A 567A9A 587A9A 59679A 5A799A 687A9A 697A9A "
     "6A799A 79679A 7A679A 897A9A 8A799A",
     "67"},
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
      if (stages < 4)
        assert(w.substr(4) == "9A" && w[3] < '9');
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
  assert(stages == 9);
  string options[] = {
      "79467A4579457A452A45----7945----2945",
      "79467A4579457A457A457A4579457A4579457A457A457A457A457A457A457A457A457945"
      "79457A45794579457A457945794579457945",
      "7A467A4579457A457A457A4579457A4579457A457A457A457A457A457A457A457A457945"
      "79457A4579457A457A457945794579457945",
  };
  string high = "353534342835343528341A350A2834353434343519353434093428";
  auto splits = [](int code) {
    string s;
    for (char c : string("012")) {
      int r = code % 3;
      code /= 3;
      if (r) {
        s += c;
        s += r == 1 ? '9' : 'A';
        s += c;
        s += r == 1 ? 'A' : '9';
      }
    }
    return s;
  };
  string prefix[] = {"", "0708", "07081718"};
  for (int j = 0; j < 3; ++j) {
    for (int i = 0; i < (j ? 27 : 9); ++i) {
      string w = options[j].substr(4 * i, 4);
      if (j == 0 && (i == 5 || i == 7)) {
        assert(w == "----");
        continue;
      }
      test(prefix[j] + splits(i), "37" + w);
    }
  }
  printf("Ordinary %d entries %zu calls %lld fixed replies %lld\n", ordinary,
         seen.size(), trials, fixedResponses);
  fflush(stdout);
  seen.clear();
  test("090A1A193727070817184757", "675801", true);
  for (int i = 0; i < 27; ++i)
    test("070817182737" + splits(i), "47" + high.substr(2 * i, 2) + "01", true);
  printf("Strong %d entries %zu calls %lld fixed replies %lld\n", strong,
         seen.size(), trials, fixedResponses);
}

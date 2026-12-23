#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <string>

int label(char c) {
  assert(('0' <= c && c <= '9') || c == 'A');
  return c == 'A' ? 10 : c - '0';
}

Board start314(string s) {
  Board b(11);
  for (int i = 0; i < 11; i++)
    b.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 8; i++)
    b.play(0, i, i <= 3 ? 1 : -1);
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

int ordinary = 0, strong = 0;
void test(string path, string item, bool requireFour = false) {
  assert(path.size() % 4 == 0 && item.size() == 6);
  Board x = start314(path + item.substr(0, 4));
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
     "09589A 0A359A 14359A 16359A 17359A 18359A 19359A 1A359A 24259A 25239A "
     "26289A 27359A 28359A 29359A 2A359A 36359A 37359A 38359A 45359A 46359A "
     "47359A 48359A 49359A 4A359A 56359A 57359A 58359A 59359A 5A359A 67359A "
     "68359A 69359A 6A359A 78359A 79359A 7A359A 89359A 8A359A",
     "23 35"},
    {"2335",
     "09259A 0A259A 14259A 16259A 17259A 18259A 19259A 1A259A 24259A 26259A "
     "27259A 28259A 29259A 2A259A 36259A 37259A 38259A 45259A 46259A 47259A "
     "48259A 49259A 4A259A 56259A 57259A 58259A 59259A 5A259A 67259A 68259A "
     "69259A 6A259A 78259A 79259A 7A259A 89259A 8A259A",
     "25"},
    {"23352526",
     "09379A 0A379A 14369A 16569A 17369A 18369A 19369A 1A369A 24289A 27569A "
     "28569A 29289A 2A279A 37569A 38569A 45369A 46569A 47369A 48369A 49369A "
     "4A369A 57289A 58279A 59369A 5A369A 67589A 68379A 69369A 6A369A 78369A "
     "79369A 7A369A 89369A 8A369A",
     "36 56"},
    {"3536",
     "09269A 0A269A 14169A 17169A 18169A 19169A 1A169A 24259A 25689A 26239A "
     "27269A 28269A 29269A 2A269A 37389A 38379A 45379A 46239A 47389A 48379A "
     "49389A 4A379A 56389A 57389A 58379A 59379A 5A379A 67239A 68239A 69239A "
     "6A379A 78169A 79389A 7A389A 89379A 8A379A",
     "16 23"},
    {"35361617",
     "09379A 0A379A 14379A 18379A 19379A 1A379A 23789A 24379A 25379A 26379A "
     "27239A 28379A 29279A 2A379A 38379A 45379A 46379A 47379A 48379A 49379A "
     "4A379A 56379A 57379A 58379A 59379A 5A379A 67379A 68379A 69379A 6A379A "
     "78379A 79379A 7A379A 89379A 8A379A",
     "37"},
    {"353616173738",
     "09589A 0A589A 14189A 19189A 1A189A 23589A 24289A 25289A 26289A 27289A "
     "28259A 29289A 2A289A 45189A 46189A 47189A 48189A 49189A 4A189A 56189A "
     "57189A 58239A 59189A 5A189A 67189A 68239A 69189A 6A189A 78239A 79189A "
     "7A189A 89189A 8A189A",
     "18"},
    {"3536161737381856",
     "09259A 0A259A 14259A 19259A 1A259A 23259A 24259A 25679A 26579A 27259A "
     "28259A 29259A 2A259A 47149A 48149A 49259A 4A259A 59149A 5A149A 69149A "
     "6A149A 78149A 79259A 7A259A 89259A 8A259A",
     "45 46 57 58 67 68"},
};

int main() {
  string t = "349A393A1315";
  for (auto line : branch) {
    string pre = t + line.path;
    Board x = start314(pre);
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
      assert(w.substr(4) == "9A" && w[3] < '9');
      test(pre, w);
    }
    while (remaining >> w) {
      assert(w.size() == 2);
      mark(w);
    }
    for (int i = 0; i < 11; ++i)
      for (int j = i + 1; j < 11; ++j)
        assert(x.freeMove(i, j) == covered[i][j]);
  }
  test(t + "090A", "233567");
  test(t + "090A", "351A67");
  test(t + "0A09", "235678");
  test(t + "23352526", "365A78");
  test(t + "23352526", "568A56");
  test(t + "3536", "236A78");
  test(t + "35360A09", "235678");
  for (string p : {"", "0A09"}) {
    string lower = p.empty() ? "1A" : "19";
    for (string r : {"45", "46", "57", "58", "67", "68"})
      test(t + "3536161737381856" + p, r + lower + (r[0] == '4' ? "78" : r));
  }

  string a = "2516262728232429";
  string b = "1315";
  string c = "2516262723287824133436351517";
  string d = "251626272328783536243437";
  string e = "251626271718232838355836";
  string split[] = {"", "090A", "0A09"};
  for (int i = 0; i < 3; ++i) {
    string s = "149A191A" + split[i];
    test(s + b + "561723273738", "282A56");
    if (i < 2)
      test(s + b + "25162326", i == 0 ? "363A78" : "363A56");
    test(s + a, "13179A");
    test(s + a, "15179A");
    test(s + a, i == 2 ? "174967" : "172A67");
    test(s + a, "18179A");
    test(s + b + a, "172A56");
    test(s + b + a, "18179A");
  }
  string w = "149A191A0A0913152516232636376728";
  test(w + "1835", "175867");
  test(w + "3835", "272A67");
  printf("Ordinary %d entries %zu calls %lld fixed replies %lld\n", ordinary,
         seen.size(), trials, fixedResponses);
  fflush(stdout);
  seen.clear();
  string hits = "0A0939181838393838";
  string group = "371709091734173417341317";
  for (int i = 0; i < 3; ++i) {
    string s = "149A191A" + split[i];
    string two[] = {"", "292A", "2A29"};
    for (int j = 0; j < 3; ++j)
      test(s + two[j] + c, "37" + hits.substr(6 * i + 2 * j, 2) + "02", true);
    test(s + b + d, i == 0 ? "170A02" : i == 1 ? "171802" : "173902", true);
    test(s + b + e, i == 0 ? "370A01" : i == 1 ? "372401" : "374601", true);
    for (int j = 0; j < 2; ++j) {
      string f = (j ? "149A1A19" : "149A191A") + split[i];
      test(f + a, "2A" + group.substr(8 * i + 4 * j, 2) + "02", true);
      test(f + b + a, "2A" + group.substr(8 * i + 4 * j + 2, 2) + "02", true);
    }
  }
  test(w.substr(0, w.size() - 4), "276A01", true);
  test(w, "353801", true);
  test(w + "18353817", "274501", true);
  printf("Strong %d entries %zu calls %lld fixed replies %lld\n", strong,
         seen.size(), trials, fixedResponses);
}

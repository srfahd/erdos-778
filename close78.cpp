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

const string base78 = "139A781424251516";
int ordinary, strong;
void test(string path, string item, bool requireFour = false) {
  assert(path.size() % 4 == 0 && item.size() == 6);
  Board x = start213(base78 + path + item.substr(0, 4));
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
     "09269A 0A269A 19269A 1A269A 23269A 27269A 28269A 29269A 2A269A 34269A "
     "35269A 36269A 37269A 38269A 39569A 3A269A 45269A 46269A 47269A 48269A "
     "49269A 4A269A 56269A 57269A 58269A 59269A 5A269A 69269A 6A269A 79269A "
     "7A269A 89269A 8A269A",
     "07 08 17 18 26 67 68"},
    {"0708",
     "18269A 19269A 1A269A 23269A 26279A 27269A 28269A 29269A 2A269A 34269A "
     "35269A 36269A 37679A 38269A 39269A 3A269A 45269A 46269A 47679A 48269A "
     "49269A 4A269A 56269A 57679A 58269A 59269A 5A269A 67179A 68269A 69269A "
     "6A269A 79679A 7A679A 89269A 8A269A",
     "09 0A 17"},
    {"07081718",
     "09679A 0A679A 19679A 1A679A 23269A 26279A 28269A 29269A 2A269A 34679A "
     "35679A 36479A 37679A 38679A 39679A 3A679A 45679A 46579A 47679A 48679A "
     "49679A 4A679A 56479A 57679A 58679A 59679A 5A679A 68479A 69479A 6A479A "
     "79679A 7A679A 89679A 8A679A",
     "27 67"},
    {"070817182767",
     "09269A 0A269A 19269A 1A269A 23269A 28269A 29269A 2A269A 34269A 35269A "
     "36269A 37269A 38269A 39269A 3A269A 45269A 46269A 47269A 48269A 49269A "
     "4A269A 56269A 57269A 58269A 59269A 5A269A 68269A 69269A 6A269A 79269A "
     "7A269A 89269A 8A269A",
     "26"},
    {"6727",
     "09459A 0A459A 19459A 1A459A 23269A 26089A 28689A 29689A 2A269A 34089A "
     "35079A 36189A 37079A 38189A 39359A 3A349A 45079A 46089A 47079A 48089A "
     "49579A 4A579A 56079A 57079A 58089A 59479A 5A479A 68089A 69479A 6A479A "
     "79079A 7A579A 89089A 8A589A",
     "07 08 17 18"},
    {"67270708",
     "18179A 19189A 1A189A 23269A 26479A 28269A 29269A 2A269A 34579A 35479A "
     "36479A 37479A 38479A 39479A 3A479A 45189A 46579A 47579A 48579A 49579A "
     "4A579A 56479A 57479A 58479A 59479A 5A479A 68479A 69479A 6A479A 79479A "
     "7A479A 89479A 8A479A",
     "09 0A 17"},
    {"67270807",
     "17189A 19189A 1A189A 23269A 26489A 28489A 29269A 2A269A 34589A 35489A "
     "36489A 37489A 38489A 39489A 3A489A 45689A 46589A 47589A 48189A 49589A "
     "4A589A 56489A 57489A 58189A 59489A 5A489A 68489A 69489A 6A489A 79489A "
     "7A489A 89489A 8A489A",
     "09 0A 18"},
    {"672707081718",
     "09479A 0A479A 19479A 1A479A 23479A 26479A 28479A 29479A 2A479A 34579A "
     "35479A 36479A 38479A 39479A 3A479A 45479A 46579A 48579A 49579A 4A579A "
     "56479A 58479A 59479A 5A479A 68479A 69479A 6A479A 79479A 7A479A 89479A "
     "8A479A",
     "37 47 57"},
    {"6727070817183747",
     "09579A 0A579A 19579A 1A579A 23579A 26579A 28579A 29579A 2A579A 34579A "
     "35349A 36579A 38579A 39579A 3A579A 45579A 46579A 48579A 49579A 4A579A "
     "56579A 58579A 59579A 5A579A 68579A 69579A 6A579A 79579A 7A579A 89579A "
     "8A579A",
     "57"},
    {"6727070817184757",
     "09379A 0A379A 19379A 1A379A 23269A 26289A 28269A 29269A 2A269A 34459A "
     "35379A 36359A 38359A 39359A 3A359A 45379A 46379A 48379A 49379A 4A379A "
     "56379A 58379A 59379A 5A379A 68379A 69379A 6A379A 79379A 7A379A 89379A "
     "8A379A",
     "37"},
    {"672708071817",
     "23489A 26489A 29489A 2A489A 34589A 35489A 36489A 37489A 38489A 39489A "
     "3A489A 45689A 46589A 47589A 49589A 4A589A 56489A 57489A 59489A 5A489A "
     "69489A 6A489A 79489A 7A489A 89589A 8A489A",
     "09 0A 19 1A 28 48 58 68"},
    {"6727080718172848",
     "09589A 0A589A 19589A 1A589A 23269A 26589A 29269A 2A269A 34589A 35689A "
     "36589A 37589A 38589A 39589A 3A589A 45689A 46589A 47589A 49589A 4A589A "
     "56589A 57689A 59689A 5A689A 68589A 69589A 6A589A 79589A 7A589A 89589A "
     "8A589A",
     "58"},
    {"6727080718174858",
     "23689A 26389A 29689A 2A689A 34689A 35689A 36689A 37689A 38689A 39689A "
     "3A689A 45689A 46459A 47689A 49689A 4A689A 56689A 57689A 59689A 5A689A "
     "69689A 6A689A 79689A 7A689A 89689A 8A689A",
     "09 0A 19 1A 28 68"},
    {"6727080718176848",
     "09589A 0A589A 19589A 1A589A 23589A 26589A 28589A 29589A 2A589A 34589A "
     "35589A 36589A 37589A 38589A 39589A 3A589A 45589A 46589A 47589A 49589A "
     "4A589A 56469A 57589A 59589A 5A589A 69589A 6A589A 79589A 7A589A 89589A "
     "8A589A",
     "58"},
    {"67270807181728485868",
     "09389A 0A389A 19389A 1A389A 23269A 29269A 2A269A 34269A 35269A 36269A "
     "37269A 38469A 39269A 3A269A 45269A 46389A 47269A 49269A 4A269A 56269A "
     "57269A 59269A 5A269A 69269A 6A269A 79269A 7A269A 89389A 8A389A",
     "26"},
};

int main() {
  int stages = 0;
  for (auto line : branch) {
    Board x = start213(base78 + line.path);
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
      assert(w.substr(4) == "9A" && w[2] < w[3] && w[3] < '9');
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
  assert(stages == 15);
  auto splits = [](int code) {
    string s;
    for (char c : string("01")) {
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
  string a = "6727070817183747";
  string b = "6727080718176848";
  string c = "67270807181728485868";
  test(b, "588A67");
  for (int i : {5, 7})
    test(b + splits(i), "588967");
  printf("Ordinary %d entries %zu calls %lld fixed replies %lld\n", ordinary,
         seen.size(), trials, fixedResponses);
  fflush(stdout);
  seen.clear();
  string table[] = {"464646462646464626", "--4A494A2A--49--29",
                    "341A190A2334093423"};
  for (int i = 0; i < 9; ++i) {
    string p = splits(i);
    test(a + p, "57" + table[0].substr(2 * i, 2) + "01", true);
    if (i != 0 && i != 5 && i != 7)
      test(b + p, "58" + table[1].substr(2 * i, 2) + "01", true);
    test(c + p, "26" + table[2].substr(2 * i, 2) + "01", true);
  }
  printf("Strong %d entries %zu calls %lld fixed replies %lld\n", strong,
         seen.size(), trials, fixedResponses);
}

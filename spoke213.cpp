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
    if (max(hi, 2) + lo <= 0 || goal(b, 4) || goal(b, 2)) {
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
    {"0708",
     "09479A 0A249A 154A68 164A58 184A56 23249A 241658 25189A 26249A "
     "274A56 28249A 29249A 2A249A 34169A 35189A 36159A 37479A 38159A "
     "39159A 3A159A 471568 485A48 49159A 4A159A 56189A 57479A 58169A "
     "59169A 5A169A 67479A 68159A 69159A 6A159A 78479A 79479A 7A479A "
     "89159A 8A159A",
     "45 46"},
    {"0807",
     "090A56 15169A 16159A 184A56 23249A 25249A 26249A 27249A 28249A "
     "29249A 2A249A 34189A 35169A 36159A 37169A 38249A 39159A 3A159A "
     "45189A 46189A 47189A 48189A 49189A 4A169A 56249A 57169A 58249A "
     "59169A 5A169A 67159A 68159A 69159A 6A159A 78249A 79159A 7A159A "
     "89159A 8A159A",
     "0A 24"},
    {"090A0708",
     "151834 161834 181634 23249A 242A56 25189A 26249A 272A34 28249A "
     "29249A 2A249A 34159A 35189A 36189A 37479A 38169A 39169A 3A169A "
     "457A45 467A46 477A56 482A48 49169A 4A169A 56189A 57479A 58169A "
     "59169A 5A169A 67479A 68159A 69189A 6A189A 78479A 79479A 7A479A "
     "89169A 8A169A",
     ""},
    {"090A0807",
     "15169A 16159A 181534 23249A 242A56 25249A 26249A 27249A 28249A "
     "29249A 2A249A 34189A 35169A 36159A 37159A 38249A 39169A 3A169A "
     "45189A 46189A 47189A 48189A 49189A 4A159A 56249A 57169A 58249A "
     "59169A 5A169A 67159A 68159A 69159A 6A159A 78249A 79169A 7A169A "
     "89159A 8A169A",
     ""},
    {"0A090708",
     "23249A 25189A 26249A 274658 28249A 29249A 2A249A 34159A 35189A "
     "36189A 37479A 38169A 39159A 3A169A 452323 463737 482323 49159A "
     "4A159A 56189A 57479A 58169A 59169A 5A169A 67479A 68159A 69189A "
     "6A189A 78479A 79479A 7A479A 89169A 8A169A",
     "15 16 18 24 47"},
    {"0A090807",
     "15169A 16159A 23249A 25249A 26249A 27249A 28249A 29249A 2A249A "
     "34189A 35169A 36159A 37159A 38249A 39169A 3A169A 45189A 46189A "
     "47189A 48189A 49189A 4A169A 56249A 57169A 58249A 59169A 5A169A "
     "67159A 68159A 69159A 6A159A 78249A 79159A 7A169A 89169A 8A169A",
     "18 24"},
    {"07084516",
     "090A36 15189A 182A45 23269A 24269A 25269A 26249A 276A45 28269A "
     "29269A 2A269A 34679A 35269A 36269A 37679A 38679A 39269A 3A269A "
     "46269A 47679A 48679A 49269A 4A269A 56479A 57679A 58679A 59269A "
     "5A269A 67479A 68249A 69479A 6A249A 78679A 79679A 7A679A 89269A "
     "8A269A",
     "0A"},
    {"0A0907084516",
     "15189A 187878 23269A 24269A 25689A 26249A 272A45 28269A 29269A "
     "2A269A 34269A 35269A 36679A 37679A 38679A 39269A 3A269A 46289A "
     "47679A 48679A 49679A 4A679A 56269A 57679A 58679A 59269A 5A269A "
     "67479A 68249A 69249A 6A249A 78679A 79679A 7A679A 89269A 8A269A",
     ""},
    {"0A0907081516",
     "18469A 23249A 24269A 25249A 26249A 27469A 28249A 29269A 2A269A "
     "34189A 35189A 36189A 37479A 38269A 39189A 3A189A 45189A 47679A "
     "482525 49189A 4A189A 56189A 57679A 58249A 59189A 5A189A 67479A "
     "682323 69189A 6A189A 78679A 79679A 7A679A 89249A 8A249A",
     "46"},
    {"0A0908071815",
     "16459A 23249A 24259A 25249A 26249A 27249A 28459A 29249A 2A249A "
     "34169A 35169A 36589A 37169A 38589A 39169A 3A169A 467878 47169A "
     "48589A 49169A 4A169A 562727 57169A 58489A 59169A 5A169A 67589A "
     "68589A 69589A 6A249A 78589A 79169A 7A169A 89589A 8A589A",
     "45"},
    {"08072415",
     "090A35 16259A 18169A 23259A 26259A 27259A 28259A 29259A 2A259A "
     "34269A 35259A 36259A 37259A 38259A 39259A 3A259A 45259A 46259A "
     "47259A 48259A 49259A 4A259A 56259A 57259A 58259A 59259A 5A259A "
     "67259A 68259A 69259A 6A259A 78259A 79259A 7A259A 89259A 8A259A",
     "0A 25"},
    {"0A0908072415",
     "16259A 18259A 23259A 26259A 27259A 28259A 29259A 2A259A 34169A "
     "35259A 36259A 37259A 38259A 39259A 3A259A 45259A 46259A 47259A "
     "48259A 49259A 4A259A 56259A 57259A 58259A 59259A 5A259A 67259A "
     "68259A 69259A 6A259A 78259A 79259A 7A259A 89259A 8A259A",
     "25"},
    {"080724152526",
     "090A45 18169A 232A45 272A45 292A45 34169A 35169A 36239A 37169A "
     "38169A 39169A 3A169A 45169A 46239A 47169A 48169A 49169A 4A169A "
     "56239A 57169A 58169A 59169A 5A169A 67239A 68289A 69239A 6A239A "
     "78169A 79169A 7A169A 89169A 8A169A",
     "0A 16 28 2A"},
    {"0A09080724152526",
     "18169A 232945 272945 282945 292A45 2A2945 34169A 35169A 36239A "
     "37169A 38169A 39169A 3A169A 45169A 46239A 47169A 48169A 49169A "
     "4A169A 56239A 57169A 58169A 59169A 5A169A 67239A 68289A 69239A "
     "6A239A 78169A 79169A 7A169A 89169A 8A169A",
     "16"},
    {"0A0907082415",
     "16259A 18259A 23259A 252A68 26259A 28259A 29259A 2A259A 34259A "
     "35259A 36259A 37569A 38259A 39259A 3A259A 45259A 46259A 47789A "
     "48259A 49259A 4A259A 56259A 57279A 58259A 59259A 5A259A 67259A "
     "68259A 69259A 6A259A 78259A 79259A 7A259A 89259A 8A259A",
     "27"},
    {"0A09070824152726",
     "16459A 18169A 23579A 28569A 29259A 2A259A 34679A 35679A 36569A "
     "37579A 38679A 39679A 3A579A 45679A 46579A 47579A 48259A 49679A "
     "4A679A 564747 57679A 58679A 59679A 5A679A 68259A 69789A 6A289A "
     "78579A 79579A 7A579A 89679A 8A259A",
     "25 67"},
    {"0A090708241527262528",
     "16789A 18679A 23579A 29239A 2A239A 34679A 35679A 36789A 37789A "
     "38679A 39679A 3A789A 45789A 46789A 47789A 48679A 49789A 4A789A "
     "56789A 57789A 58679A 59789A 5A789A 67789A 685757 69789A 6A789A "
     "78679A 79789A 7A789A 89679A 8A679A",
     ""},
    {"0A090708241527266725",
     "16579A 18579A 23579A 28579A 29579A 2A579A 34579A 35579A 36579A "
     "37579A 38579A 39579A 3A579A 45579A 46579A 47579A 48579A 49579A "
     "4A579A 56579A 58579A 59579A 5A579A 68579A 69579A 6A579A 78579A "
     "79579A 7A579A 89579A 8A579A",
     "57"},
    {"0A0907082415272667255778",
     "16589A 23479A 29479A 2A479A 34479A 35479A 36479A 37479A 38479A "
     "39479A 3A479A 45379A 46379A 48379A 49479A 4A7A9A 567956 59479A "
     "5A479A 68479A 697A9A 6A799A 79479A 7A479A 89479A 8A479A",
     "18 28 47 58"},
    {"0A09070824152726672557785847",
     "18169A 23289A 282A58 29289A 2A289A 34379A 357A9A 367A9A 37469A "
     "38169A 397A9A 3A799A 457A9A 467A9A 487A9A 497A9A 4A799A 567A9A "
     "597A9A 5A799A 687A9A 697A9A 6A799A 79379A 7A379A 897A9A 8A799A",
     "16"},
    {"090A07084516",
     "15189A 182A36 23269A 24269A 25269A 26249A 277A36 28269A 29269A "
     "2A269A 34269A 35269A 36249A 37679A 38269A 39269A 3A269A 46679A "
     "47679A 48679A 49269A 4A269A 56249A 57679A 58269A 59269A 5A269A "
     "67479A 68679A 69479A 6A249A 78679A 79679A 7A679A 89699A 8A269A",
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
  string root = "139A1714191A";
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
  string pre = root;
  Board w = start213(root + "0A090807241525261618");
  for (int i : {0, 1})
    assert(w.s[i] == 2 && w.a[i] == 0);
  assert(verify213(project(w, 0, 1, true)));
  before += seen.size();
  seen.clear();
  for (string line :
       {"0807241525260A46", "0807241525261646", "080724152526282A",
        "0807241525262A46", "0A09070824152726672557781845",
        "0A09070824152726672557782845", "0A09070824152726672557784779",
        "0A090708241527266725577858471634"}) {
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

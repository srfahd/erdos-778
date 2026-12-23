// Three contacts with a blue triangle on thirteen vertices.
#define FIXED_SLOTS
#define ELEVEN_BOUND
#define main unused_fixed_main
#include "replay15.cpp"
#undef main

#include <iostream>
#include <map>
#include <string>

constexpr int c = 12;
const string letters = "0123456789abc";
map<string, string> proof;

long long visits[9], records[9], alone[9], nested[9], sums[9];

int label(char x) {
  size_t v = letters.find(x);
  assert(v != string::npos);
  return int(v);
}

struct Game {
  int d[13], initialSpokes;
  bool used[13][13] = {};
  bool live[13];
  string path;

  Game() {
    initialSpokes = 496; // 4 through 8
    for (int i = 0; i < c; ++i) {
      live[i] = true;
      bool fresh = (initialSpokes >> i) & 1;
      d[i] = i < 4 ? -1 : fresh ? 0 : 1;
      used[c][i] = used[i][c] = !fresh;
    }
    live[c] = true;
    d[c] = 3;
  }

  bool free(int i, int j) const { return i != j && !used[i][j]; }

  void play(int i, int j, int sign) {
    assert(i >= 0 && i <= c && j >= 0 && j <= c && free(i, j));
    used[i][j] = used[j][i] = true;
    d[i] += sign;
    d[j] += sign;
    path += letters[min(i, j)];
    path += letters[max(i, j)];
  }

  // Any consistent ordering suffices. All scores and edges are encoded.
  Key key() const {
    int p[12];
    long long w[12], z[12];
    int total = d[c];
    for (int i = 0; i < c; ++i) {
      int n = 0;
      for (int j = 0; j <= c; ++j)
        n += used[i][j];
      if (!(initialSpokes >> i & 1))
        --n;
      p[i] = i;
      total += d[i];
      w[i] = 325 * free(i, c) + 15 * d[i] + n;
    }
    assert(total == 4);
    for (int i = 0; i < c; ++i) {
      z[i] = w[i] * 7773141;
      for (int j = 0; j < c; ++j)
        if (!free(i, j))
          z[i] += w[j] * w[j];
    }
    sort(p, p + c,
         [&](int i, int j) { return z[i] != z[j] ? z[i] < z[j] : i < j; });
    Key k = 1;
    for (int i = 0; i < c; ++i) {
      int a = p[i];
      assert(-8 <= d[a] && d[a] <= 7);
      k = k * 32 + (d[a] + 8 + 16 * free(a, c));
      for (int j = 0; j < i; ++j)
        k = k * 2 + free(a, p[j]);
    }
    return k;
  }

  void drop(int x, int y, int bound) {
    assert(x != y && live[x] && live[y]);
    live[x] = live[y] = false;
    int h = 0;
    for (int i = 0; i <= c; ++i)
      if (live[i] && free(i, x) != free(i, y)) {
        ++d[i];
        ++h;
      }
    assert(d[x] + d[y] + 2 * free(x, y) + h % 2 <= bound);
  }

  void low(int v) {
    assert(live[v]);
    live[v] = false;
    int h = 0;
    for (int i = 0; i <= c; ++i)
      if (live[i] && free(i, v)) {
        ++d[i];
        ++h;
      }
    assert(d[v] + h % 2 <= -4);
  }

  // Pair x,y gives the minimum. The sum of the other pair i,j
  // is required to be nonpositive. Represent 1, 2 or both sums.
  void grouped(int x, int y, int i, int j, int mode) {
    assert(1 <= mode && mode <= 3);
    for (int a : {x, y, i, j}) {
      assert(a >= 0 && a < c && live[a]);
      live[a] = false;
    }
    int id[13], n = 0;
    for (int a = 0; a <= c; ++a)
      if (live[a])
        id[n++] = a;
    assert(n == 9);
    Board b(n + 1 + (mode == 3));
    for (int a = 0; a < n; ++a) {
      b.s[a] = 4 - d[id[a]];
      for (int t = 0; t < a; ++t)
        if (free(id[t], id[a]))
          b.flip(a, t);
    }
    int odd = (free(x, i) + free(x, j) + free(y, i) + free(y, j)) % 2;
    if (mode == 3 && odd)
      b.flip(n, n + 1);
    auto process = [&](int p, int q, int goal, int aux) {
      int slack = goal - d[p] - d[q] - 2 * free(p, q);
      if (mode != 3)
        slack -= odd;
      int left = 0;
      for (int a = 0; a < n; ++a)
        if (free(p, id[a]) != free(q, id[a])) {
          if (aux >= 0)
            b.flip(a, aux);
          else {
            --b.s[a];
            ++left;
          }
        }
      if (aux >= 0)
        b.s[aux] = slack;
      else
        assert(slack >= left % 2);
    };
    process(x, y, -6, (mode & 1) ? n : -1);
    process(i, j, 0, (mode & 2) ? n + (mode == 3) : -1);
    for (int a = 0; a < b.n; ++a)
      assert(!b.single(a));
    assert(b.fixed());
  }

  void visit(int depth = 0) {
    assert(depth < 24);
    ++visits[0];
    auto k = key();
    if (done.count(k))
      return;
    auto it = proof.find(path);
    if (it == proof.end())
      cerr << "missing " << path << endl;
    assert(it != proof.end());
    string s = it->second;
    proof.erase(it);
    if (s[0] == '+') {
      ++records[1];
      assert(s.size() == 3);
      play(label(s[1]), label(s[2]), -1);
      int children = 0;
      for (int j = 1; j <= c; ++j)
        for (int i = 0; i < j; ++i)
          if (free(i, j)) {
            Game g = *this;
            g.play(i, j, 1);
            g.visit(depth + 1);
            ++children;
          }
      assert(children);
      done.insert(k);
      return;
    }
    ++records[0];
    if (s[0] == 'm' || s[0] == 'z') {
      ++sums[2];
      int t = s[0] == 'z';
      assert(s.size() == 6 + t);
      play(label(s[2]), label(s[3]), -1);
      grouped(label(s[2]), label(s[3 + t]), label(s[4 + t]), label(s[5 + t]),
              label(s[1]));
      done.insert(k);
      return;
    }
    int t = 0;
    assert(s.size() == 6);
    int x = label(s[2]), y = label(s[3]);
    bool merged = s.substr(4, 2) == "**";
    int slack = 0;
    if (s[0] == 'p') {
      assert(!merged);
      ++alone[1];
      play(label(s[1]), x, -1);
      drop(label(s[1]), y, -6);
    } else if (s.substr(0, 2) == "--") {
      assert(!merged);
      ++alone[t];
      play(x, y, -1);
      drop(x, y, -6);
    } else {
      int v = label(s[0]);
      play(v, label(s[1]), -1);
      if (merged) {
        assert(x != y && v != x && v != y);
        live[x] = live[y] = false;
        int unmatched = free(v, x) != free(v, y);
        d[v] += unmatched;
        slack = -d[x] - d[y] - 2 * free(x, y) - unmatched;
      } else
        drop(x, y, 0);
      low(v);
    }
    if (!merged && s.substr(4, 2) != "--") {
      ++nested[t];
      drop(label(s[4]), label(s[5]), 0);
    }
    int id[13], n = 0;
    for (int i = 0; i <= c; ++i)
      if (live[i])
        id[n++] = i;
    Board b(n + merged);
    if (merged) {
      b.s[n] = slack;
      ++sums[t];
    }
    for (int i = 0; i < n; ++i) {
      b.s[i] = 4 - d[id[i]];
      if (merged && free(id[i], x) != free(id[i], y))
        b.flip(i, n);
      for (int j = 0; j < i; ++j)
        if (free(id[i], id[j]))
          b.flip(i, j);
    }
    for (int i = 0; i < b.n; ++i)
      assert(!b.single(i));
    assert(b.fixed());
    done.insert(k);
  }
};

int main() {
  string path, s;
  while (cin >> path) {
    assert(cin >> s);
    assert(proof.emplace(path, s).second);
  }
  assert(cin.eof());
  int cases = 0;
  for (int f : {0x9a, 0x39}) {
    int a = f >> 4, b = f & 15;
    for (int x = 3; x < 12; ++x)
      for (int y = x; y < 12; ++y)
        for (int z = y; z < 12; ++z) {
          if (a == 9 && x != 3)
            continue;
          int n[12] = {};
          ++n[x];
          ++n[y];
          ++n[z];
          if (n[9] == 3)
            continue;
          bool sorted = true;
          for (int i = 5; i <= 8; ++i)
            if (n[i] > n[i - 1])
              sorted = false;
          if (a == 9 ? n[10] > n[9] : n[11] > n[10])
            sorted = false;
          if (!sorted)
            continue;
          ++cases;
          Game g;
          for (int e : {1, 2, 18})
            g.play(e / 16, e % 16, -1);
          g.play(a, b, 1);
          g.play(0, x, 1);
          g.play(1, y, 1);
          g.play(2, z, 1);
          g.path = letters.substr(a, 1) + letters[b] + letters[x] + letters[y] +
                   letters[z];
          g.visit();
        }
  }
  assert(cases == 40 && proof.empty());
  printf("%d roots, %lld visits, %lld blue choices, %lld finishes\n", cases,
         visits[0], records[1], records[0]);
  printf("%lld direct pairs, %lld other pairs, %lld nested, %lld one sum, %lld "
         "coupled\n",
         alone[0], alone[1], nested[0], sums[0], sums[2]);
  printf("%lld replies %lld misses\n", fixedResponses, fixedMisses);
}

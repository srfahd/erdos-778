#define ELEVEN_BOUND
#define main unused_reader
#include "replay15.cpp"
#undef main
#include <array>
#include <bitset>
#include <map>
#include <vector>

using Scores = array<int, 8>;
const int high[] = {0, 1, 2, 4, 7, 8, 9, 10};
const int low[] = {3, 5, 6};
unordered_map<Key, bool, Hash> responses8;
int code[11][11];

Board root38() {
  Board b(11);
  for (int i = 0; i < 11; ++i)
    b.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 6; ++i)
    b.play(0, i, i <= 2 ? 1 : -1);
  b.s[0] = 2;
  b.play(1, 2, 1);
  b.play(9, 10, 1);
  b.play(5, 6, -1);
  b.play(5, 7, 1);
  b.play(3, 6, -1);
  b.play(4, 6, 1);
  b.play(3, 5, -1);
  b.play(3, 8, 1);
  return b;
}

Scores scores(const Board &b) {
  Scores s;
  for (int i = 0; i < 8; ++i)
    s[i] = b.s[high[i]];
  for (int i : {1, 4, 6})
    if (s[i] > s[i + 1])
      swap(s[i], s[i + 1]);
  return s;
}

// Bob next. Outside the chosen vertex or pair Alice needs a floor 2-t.
bool goal38(const Board &b) {
  for (int t : {4, 6, 8}) {
    Board a = b;
    for (int j = 0; j < 8; ++j)
      a.s[j] += t - 2;
    for (int i = 0; i < 8; ++i) {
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
        for (int u = 0; u < 8; ++u)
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

struct Option38 {
  int priority, i, j;
  bool operator<(const Option38 &x) const {
    if (priority != x.priority)
      return priority > x.priority;
    if (i != x.i)
      return i < x.i;
    return j < x.j;
  }
};

bool red(const Board &b, int depth = 0) {
  Key k = b.key(true);
  auto it = responses8.find(k);
  if (it != responses8.end())
    return it->second;
  int choices = 0;
  for (int i = 0; i < 8; ++i)
    for (int j = 0; j < i; ++j)
      if (b.freeMove(i, j)) {
        ++choices;
        Board u = b;
        u.play(i, j, -1);
        auto rank = [&](int v) {
          int x = u.s[v];
          return x <= -3   ? 500
                 : x >= 3  ? 200
                 : x == -2 ? 140
                 : x >= 2  ? 100
                           : 10;
        };
        Option38 options[28];
        int n = 0;
        for (int a = 0; a < 8; ++a)
          for (int c = 0; c < a; ++c)
            if (u.freeMove(a, c))
              options[n++] = {rank(a) + rank(c), a, c};
        sort(options, options + n);
        bool hit = false;
        for (int p = 0; p < n && !hit; ++p) {
          Board v = u;
          v.play(options[p].i, options[p].j, 1);
          hit = goal38(v);
        }
        if (depth < 3)
          for (int p = 0; p < min(10, n) && !hit; ++p) {
            Board v = u;
            v.play(options[p].i, options[p].j, 1);
            hit = red(v, depth + 1);
          }
        if (!hit)
          return responses8[k] = false;
      }
  assert(choices == 21 - 2 * depth);
  return responses8[k] = true;
}

constexpr int pending = 23 * 23;
using Result = bitset<pending + 1>;
map<Scores, Result> achieved;
vector<pair<int, int>> links;
int moves[8][23], id[729];
constexpr int twin[] = {1, 4, 6};

void prepare(const Board &b) {
  int index[8][8] = {};
  for (int i = 0; i < 8; ++i)
    for (int j = 0; j < i; ++j)
      if (b.freeMove(high[i], high[j])) {
        index[i][j] = index[j][i] = links.size();
        links.push_back({i, j});
      }
  assert(links.size() == 23);
  for (int mask = 0; mask < 8; ++mask) {
    int p[] = {0, 1, 2, 3, 4, 5, 6, 7};
    for (int k = 0; k < 3; ++k)
      if (mask >> k & 1)
        swap(p[twin[k]], p[twin[k] + 1]);
    for (int e = 0; e < 23; ++e) {
      auto [i, j] = links[e];
      assert(b.freeMove(high[p[i]], high[p[j]]));
      moves[mask][e] = index[p[i]][p[j]];
    }
  }
  for (int i : low) {
    int m = 1;
    for (int j : high)
      if (b.freeMove(i, j)) {
        code[i][j] = m;
        m *= 3;
      }
    assert(m == 729 && countBits(b.a[i]) == 6 && b.s[i] == -2);
  }
  int rows = 0;
  for (int u = 0; u < 729; ++u) {
    int bal = 0;
    for (int x = u; x; x /= 3)
      bal += (x % 3 == 1) - (x % 3 == 2);
    id[u] = bal ? -1 : rows++;
  }
  assert(rows == 141);
}

bool covered(const Result &r) {
  for (int i = 0; i < 23; ++i) {
    bool found = false;
    for (int j = 0; j < 23; ++j)
      found |= r[23 * i + j];
    if (!found)
      return false;
  }
  return true;
}

// The low moves are filled. Determine certified opening pairs on the eight.
Result final38(const Board &b) {
  Scores v = scores(b);
  int perm = 0;
  for (int k = 0; k < 3; ++k)
    if (b.s[high[twin[k]]] != v[twin[k]])
      perm |= 1 << k;
  if (!achieved.count(v)) {
    Board a(8);
    for (int i = 0; i < 8; ++i)
      a.s[i] = v[i];
    for (auto [i, j] : links)
      a.flip(i, j);
    for (int i = 0; i < 8; ++i)
      assert(!a.single(i));
    Result o;
    for (int x = 0; x < 23; ++x) {
      Board c = a;
      c.play(links[x].first, links[x].second, -1);
      for (int y = 0; y < 23; ++y)
        if (x != y) {
          Board d = c;
          d.play(links[y].first, links[y].second, 1);
          o[23 * x + y] = goal38(d) || red(d);
        }
    }
    achieved[v] = o;
  }
  const auto &o = achieved.at(v);
  Result r;
  for (int i = 0; i < 23; ++i)
    for (int j = 0; j < 23; ++j)
      r[23 * i + j] = o[23 * moves[perm][i] + moves[perm][j]];
  return r;
}

constexpr int capacity = 141 * 141 * 141;
Result states[capacity];
bool known[capacity];
int visited;

Result one(const Board &b, array<int, 3> a) {
  int ix = 0;
  for (int u : a) {
    assert(u >= 0 && u < 729 && id[u] >= 0);
    ix = 141 * ix + id[u];
  }
  if (known[ix])
    return states[ix];
  known[ix] = true;
  ++visited;
  Result r;
  r.set();
  bool leaf = true;
  for (int k = 0; k < 3; ++k) {
    int i = low[k];
    for (int j : high)
      if (b.freeMove(i, j)) {
        leaf = false;
        Result u;
        for (int y : high)
          if (y != j && b.freeMove(i, y)) {
            Board c = b;
            c.play(i, j, -1);
            c.play(i, y, 1);
            auto p = a;
            p[k] += code[i][j] + 2 * code[i][y];
            u |= one(c, p);
          }
        r &= u;
      }
  }
  if (leaf) {
    r = final38(b);
    r[pending] = true;
  }
  r[pending] = r[pending] && covered(r);
  return states[ix] = r;
}

int main() {
  Board b = root38();
  prepare(b);
  Result r = one(b, {});
  assert(r[pending] && visited == capacity);
  int good = 0;
  for (auto &entry : achieved)
    good += covered(entry.second);
  printf(
      "%zu profiles %d covered %zu opening pairs %d low %zu open %lld fixed\n",
      achieved.size(), good, r.count() - 1, visited, responses8.size(),
      fixedResponses);
}

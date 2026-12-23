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

constexpr int twin[] = {1, 4, 6};
int active;
Scores scores(const Board &b) {
  Scores s;
  for (int i = 0; i < 8; ++i)
    s[i] = b.s[high[i]];
  for (int k = 0; k < 3; ++k) {
    int i = twin[k];
    if ((active >> k & 1) && s[i] > s[i + 1])
      swap(s[i], s[i + 1]);
  }
  return s;
}

// Bob next. Outside the chosen vertex or pair Alice needs a floor 2-t.
bool goal38(const Board &b) {
  int top = *max_element(b.s, b.s + 8);
  for (int t : {4, 6, 8}) {
    if (top < t - 1)
      return false;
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
      if (top + b.s[i] < 2 * t - 2)
        continue;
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

bool red(const Board &b, int depth = 0, bool third = false) {
  Key k = 2 * b.key(true) + third;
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
          for (int p = 0; p < min(third ? 10 : 7, n) && !hit; ++p) {
            Board v = u;
            v.play(options[p].i, options[p].j, 1);
            hit = red(v, depth + 1, third);
          }
        if (!hit)
          return responses8[k] = false;
      }
  assert(choices == (third ? 17 : 19) - 2 * depth);
  return responses8[k] = true;
}

constexpr int pending = 21 * 21;
using Result = bitset<pending + 7>;
map<Scores, Result> achieved;
vector<pair<int, int>> links;
int moves[8][21], id[729];

void prepare(const Board &b) {
  int index[8][8] = {};
  for (int i = 0; i < 8; ++i)
    for (int j = 0; j < i; ++j)
      if (b.freeMove(high[i], high[j])) {
        index[i][j] = index[j][i] = links.size();
        links.push_back({i, j});
      }
  assert(links.size() == 21);
  for (int mask = 0; mask < 8; ++mask) {
    if (mask & ~active)
      continue;
    int p[] = {0, 1, 2, 3, 4, 5, 6, 7};
    for (int k = 0; k < 3; ++k)
      if (mask >> k & 1)
        swap(p[twin[k]], p[twin[k] + 1]);
    for (int e = 0; e < 21; ++e) {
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
  for (int i = 0; i < 21; ++i) {
    bool found = false;
    for (int j = 0; j < 21; ++j)
      found |= r[21 * i + j];
    if (!found)
      return false;
  }
  return true;
}

// The low moves are filled. Determine certified second rounds on the eight.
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
    for (int x = 0; x < 21; ++x) {
      Board c = a;
      c.play(links[x].first, links[x].second, -1);
      for (int y = 0; y < 21; ++y)
        if (x != y) {
          Board d = c;
          d.play(links[y].first, links[y].second, 1);
          o[21 * x + y] = goal38(d) || red(d);
        }
    }
    achieved[v] = o;
  }
  assert(!(perm & ~active));
  const auto &o = achieved.at(v);
  Result r;
  for (int i = 0; i < 21; ++i)
    for (int j = 0; j < 21; ++j)
      r[21 * i + j] = o[21 * moves[perm][i] + moves[perm][j]];
  return r;
}

// Only when the first two blue moves meet 4, allow a third there.
// Four remaining edges at 4 have six balanced colorings.
bool extra;
int star[4], assignment[21][21];
void prepareStar() {
  int n = 0;
  for (int i = 0; i < 21; ++i) {
    auto [x, y] = links[i];
    if (high[x] == 4 || high[y] == 4) {
      assert(n < 4);
      star[n++] = i;
    }
  }
  assert(n == 4);
  int bit = pending;
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < i; ++j)
      assignment[star[i]][star[j]] = assignment[star[j]][star[i]] = ++bit;
}

void atStar(Result &r, const Board &b) {
  Board a(8);
  for (int i = 0; i < 8; ++i)
    a.s[i] = b.s[high[i]];
  for (auto [x, y] : links)
    a.flip(x, y);
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < i; ++j) {
      Board c = a;
      for (int k = 0; k < 4; ++k) {
        auto [x, y] = links[star[k]];
        c.play(x, y, (k == i || k == j) ? -1 : 1);
      }
      r[assignment[star[i]][star[j]]] = goal38(c) || red(c, 0, true);
    }
}

void protect(Result &r) {
  for (int x : star)
    for (int y = 0; y < 21; ++y)
      if (r[21 * x + y]) {
        assert(x != y);
        bool ok = false;
        for (int j : star)
          if (y == j)
            ok = true;
        if (ok)
          for (int j : star)
            if (j != x && j != y && !r[assignment[x][j]])
              ok = false;
        r[21 * x + y] = ok;
      }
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
    if (extra)
      atStar(r, b);
  } else if (extra) {
    protect(r);
  }
  r[pending] = r[pending] && covered(r);
  return states[ix] = r;
}

int index38[11][11];
unsigned flags[capacity];
int transport[8][3][141];
array<int, 11> symmetry(int mask) {
  array<int, 11> p = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  if (mask & 1)
    swap(p[1], p[2]);
  if (mask & 2) {
    swap(p[7], p[8]);
    swap(p[3], p[5]);
  }
  if (mask & 4)
    swap(p[9], p[10]);
  return p;
}

void makeTransport() {
  Board b = root38();
  int old[141], cnt = 0;
  for (int i : high)
    for (int j : high)
      if (j < i && b.freeMove(i, j))
        index38[j][i] = index38[i][j] = cnt++;
  assert(cnt == 23);
  for (int i = 0; i < 729; ++i)
    if (id[i] >= 0)
      old[id[i]] = i;
  for (int mask = 0; mask < 8; ++mask) {
    auto p = symmetry(mask);
    for (int i = 0; i < 11; ++i) {
      assert(b.s[i] == b.s[p[i]]);
      for (int j = 0; j < i; ++j)
        assert(b.freeMove(i, j) == b.freeMove(p[i], p[j]));
    }
    for (int k = 0; k < 3; ++k)
      for (int i = 0; i < 141; ++i) {
        int u = low[k], r = 0;
        for (int j : high)
          if (b.freeMove(u, j))
            r += old[i] / code[u][j] % 3 * code[p[u]][p[j]];
        int z = p[u] == 3 ? 141 * 141 : p[u] == 5 ? 141 : 1;
        assert(id[r] >= 0);
        transport[mask][k][i] = z * id[r];
      }
  }
}

// The first high round has just been tested with blue move ab.
// Record each permitted blue opening at the corresponding low positions.
void transfer(int a, int b) {
  for (int mask = 0; mask < 8; ++mask) {
    auto p = symmetry(mask);
    unsigned bit = 1u << index38[p[a]][p[b]];
    for (int i = 0; i < 141; ++i)
      for (int j = 0; j < 141; ++j) {
        int x = (i * 141 + j) * 141;
        int y = transport[mask][0][i] + transport[mask][1][j];
        for (int k = 0; k < 141; ++k)
          if (states[x + k][pending])
            flags[y + transport[mask][2][k]] |= bit;
      }
  }
}

constexpr unsigned every = (1u << 23) - 1;
bool initial[capacity];
bool two(const Board &b, array<int, 3> a) {
  int ix = (id[a[0]] * 141 + id[a[1]]) * 141 + id[a[2]];
  if (known[ix])
    return initial[ix];
  known[ix] = true;
  ++visited;
  if (flags[ix] != every)
    return false;
  for (int k = 0; k < 3; ++k) {
    int i = low[k];
    for (int j : high)
      if (b.freeMove(i, j)) {
        bool ok = false;
        for (int y : high)
          if (y != j && b.freeMove(i, y)) {
            Board z = b;
            z.play(i, j, -1);
            z.play(i, y, 1);
            auto p = a;
            p[k] += code[i][j] + 2 * code[i][y];
            if (two(z, p)) {
              ok = true;
              break;
            }
          }
        if (!ok)
          return false;
      }
  }
  return initial[ix] = true;
}

int main() {
  bool first = true;
  for (int pair : {0x797A, 0x1424, 0x0717, 0x1714, 0x4714, 0x7814, 0x0919,
                   0x1929, 0x494A, 0x1447, 0x191A}) {
    Board b = root38();
    int x = pair >> 12, y = (pair >> 8) & 15;
    int z = (pair >> 4) & 15, t = pair & 15;
    b.play(x, y, -1);
    b.play(z, t, 1);
    active = 0;
    for (int k = 0; k < 3; ++k) {
      int u = high[twin[k]], v = high[twin[k] + 1];
      bool ok = true;
      for (int j : high)
        if (j != u && j != v && b.freeMove(u, j) != b.freeMove(v, j))
          ok = false;
      if (ok)
        active |= 1 << k;
    }
    visited = 0;
    fill(known, known + capacity, false);
    links.clear();
    achieved.clear();
    responses8.clear();
    solved.clear();
    prepare(b);
    extra = x == 4 || y == 4;
    if (extra) {
      assert(z == 4 || t == 4);
      prepareStar();
    }
    if (first) {
      makeTransport();
      first = false;
    }
    Result r = one(b, {});
    assert(visited == capacity && r[pending]);
    transfer(x, y);
    for (int j = pending + 1; j <= pending + 6; ++j)
      r[j] = false;
    printf("%04X profiles %zu second rounds %zu open %zu fixed %lld\n",
           unsigned(pair), achieved.size(), r.count() - 1, responses8.size(),
           fixedResponses);
    fflush(stdout);
  }
  visited = 0;
  fill(known, known + capacity, false);
  assert(two(root38(), {}));
  int full = count(flags, flags + capacity, every);
  printf("%d covered %d visited\n", full, visited);
}

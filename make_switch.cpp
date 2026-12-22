// Generate both colors' strategies for the positions in profiles.py.
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_set>
using namespace std;
using m = unsigned;
using ll = uint64_t;
const int W = 10;
constexpr int width = 23;
struct Key {
  ll a, b;
  bool operator==(const Key& k) const { return a == k.a && b == k.b; }
};
struct Hash {
  uint64_t operator()(const Key& k) const {
    return ((k.a * 0x9E3779B97F4A7C15ULL) ^ (k.b * 0x3C79AC492BA7B653ULL)) *
           0xD6E8FEB86659FD93ULL;
  }
};
static unordered_set<Key, Hash> proven;
static ofstream out;
struct Memo {
  ll key;
  ll key2;
  int val;
};
static Memo table[1u << width];
constexpr int n = W;
int winner;
ll calls = 0, replies = 0;
inline int pc(m x) { return __builtin_popcount(x); }
inline int id(m x) { return __builtin_ctz(x); }
struct Move {
  int w, i, j;
  bool operator<(const Move& b) const { return w > b.w; }
};
struct G {
  int D[W] = {};
  m g[W] = {};

  int sign = 1;

  int rem(int i) { return pc(g[i]); }
  int v(int i) { return D[i] * sign; }
  void move(int i, int j) {
    g[i] ^= 1u << j;
    g[j] ^= 1u << i;
    D[j] += sign;
    D[i] += sign;
    sign = -sign;
  }
  // 5 bits per score, a turn bit and the complete free triangle.
  void key(ll& a, ll& b) {
    int p[W], r[W];
    ll h[W] = {}, z[W] = {};
    for (int i = 0; i < n; ++i) {
      p[i] = i;
      h[i] = 1 + pc(g[i]) * 4099 + (D[i] + 16) * 257;
    }
    for (int i = 0; i < n; ++i) {
      for (m s = g[i]; s; s &= s - 1) z[i] += h[id(s)] * h[id(s)];
      z[i] = h[i] * 177701u + z[i];
    }
    sort(p, p + n,
         [&](int i, int j) { return z[i] < z[j] || (z[i] == z[j] && i < j); });
    a = sign == 1;
    for (int i = 0; i < n; ++i) {
      r[p[i]] = i;
      a = a * 32 + (D[p[i]] + 16);
    }
    b = 0;
    for (int i = 1; i < n; ++i) {
      int t = 0;
      for (m s = g[p[i]]; s; s &= s - 1) t |= 1u << r[id(s)];
      b = (b << i) | (t & ((1u << i) - 1));
    }
  }
  // Return whether the player to move wins. In emit mode follow only
  // the designated winner's strategy, consulting search on that side.
  int solve(bool emit = false) {
    ++calls;
    // Actor maximizes d; wins ties if blue. Focus on one star.
    int max1 = -100, max2 = -100, force = -100, opp = -100, weight[W] = {};
    for (int i = 0; i < n; i++) {
      int f = rem(i), d = v(i);
      max1 = max(max1, d + f);
      max2 = max(max2, f - d);
      force = max(force, d + (f % 2));
      opp = max(opp, -d - (f % 2));
      weight[i] = abs(d) * 100 + d;
    }
    if (force >= max2 + (sign > 0)) {
      if (emit && sign != winner) throw logic_error("wrong leaf");
      return 1;
    }
    if (opp >= max1 + (sign < 0)) {
      if (emit && sign == winner) throw logic_error("wrong leaf");
      return 0;
    }
    ll a, b;
    key(a, b);
    Key fact{2 * a + (winner == 1), b};
    if (emit && proven.count(fact)) return sign == winner;
    ll index = Hash{}({a, b}) >> (64 - width);
    Memo& c = table[index];
    if (!emit && c.key == a && c.key2 == b) return c.val;
    Move choices[65];
    int total = 0;
    for (int i = 0; i < n; i++) {
      int w = weight[i];
      for (m t = g[i] & ((1u << i) - 1); t; t &= t - 1) {
        int j = id(t);
        choices[total++] = {1000 * max(w, weight[j]) + w + weight[j], i, j};
      }
    }
    if (emit && sign != winner) {
      // The certificate visits all opposing moves in enumeration order.
      for (int z = 0; z < total; ++z) {
        auto e = choices[z];
        G h = *this;
        h.move(e.i, e.j);
        h.solve(true);
      }
      proven.insert(fact);
      return 0;
    }
    sort(choices, choices + total);
    int yes = 0;
    for (int z = 0; z < total; ++z) {
      auto e = choices[z];
      G h = *this;
      h.move(e.i, e.j);
      if (!h.solve()) {
        if (emit) {
          out.put(char(10 * e.i + e.j));
          ++replies;
          h.solve(true);
          proven.insert(fact);
        }
        yes = 1;
        break;
      }
    }
    if (emit && !yes) throw logic_error("no winning move");
    c = {a, b, yes};
    return yes;
  }
};

int main(int argc, char** argv) {
  if (argc != 2 && !(argc == 3 && string(argv[2]) == "turn")) return 2;
  const int expected = argc == 2 ? 11737 : 20;
  out.open(argv[1], ios::binary);
  if (!out) return 2;
  string side, history;
  int roots = 0;
  while (cin >> side) {
    if (!(cin >> history) || (side != "B" && side != "R") || history.size() % 2) return 2;
    winner = side == "R" ? 1 : -1;
    G x;
    for (int i = 0; i < W; ++i) x.g[i] = 1023 ^ (1u << i);
    x.D[0] = 2;
    for (size_t t = 0; t < history.size(); t += 2) {
      int i = history[t] - '0', j = history[t + 1] - '0';
      if (i >= W || i <= j || j < 0 || !(x.g[i] >> j & 1)) return 2;
      x.move(i, j);
    }
    x.solve(true);
    ++roots;
  }
  out.close();
  cout << roots << " roots, " << proven.size() << " non-leaves, "
       << replies << " moves" << endl;
  return !out || roots != expected || !cin.eof() || cin.bad();
}

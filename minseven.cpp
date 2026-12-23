// The last live spoke and the smallest set of potential witnesses.
#define DIRECT15
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
#include <tuple>

struct Low {
  // 0..4 are the five untouched negatives, 5 the negative hit by
  // the red interruption, 6 the fresh leaf. 7 denotes the center.
  int d[7] = {-1, -1, -1, -1, -1, 0, 0};
  int g[8] = {126, 125, 123, 119, 111, 95, 191, 64};

  bool legal(int i, int j) const { return (g[i] >> j) & 1; }
  void take(int i, int j, int c) {
    assert(i < j && legal(i, j) && legal(j, i));
    g[i] ^= 1 << j;
    g[j] ^= 1 << i;
    d[i] += c;
    if (j != 7)
      d[j] += c;
  }
  Key encode(int rounds) const {
    // All label orders are legitimate. Keep the whole graph and scores.
    int p[7];
    for (int i = 0; i < 7; i++)
      p[i] = i;
    auto rank = [&](int i) {
      return 100 * d[i] + 10 * legal(i, 7) + countBits(g[i]);
    };
    sort(p, p + 7, [&](int i, int j) {
      return rank(i) < rank(j) || (rank(i) == rank(j) && i < j);
    });
    Key k = rounds;
    for (int a = 0; a < 7; a++) {
      int i = p[a];
      assert(-8 <= d[i] && d[i] <= 7);
      k = k * 16 + (d[i] + 8);
      k = k * 2 + legal(i, 7);
      for (int b = 0; b < a; b++)
        k = k * 2 + legal(i, p[b]);
    }
    return k;
  }
};
int first = 0, p1, p2;
long long visits, misses;
unordered_map<Key, bool, Hash> seen;
bool force(const Low &h, int rounds) {
  ++visits;
  for (int i = 0; i < 7; i++)
    if (h.d[i] <= -3)
      return true;
  if (!rounds)
    return false;
  Key k = h.encode(rounds);
  auto it = seen.find(k);
  if (it != seen.end())
    return it->second;
  ++misses;
  struct Move {
    int i, j, w;
  };
  Move blue[22];
  int n = 0;
  for (int j = 1; j <= 7; j++)
    for (int i = 0; i < j; i++)
      if (h.legal(i, j) && (rounds != first || (i == p1 && j == p2)))
        blue[n++] = {i, j, j == 7 ? -100 : h.d[i] + h.d[j]};
  sort(blue, blue + n,
       [](Move a, Move b) { return tie(a.w, a.i, a.j) < tie(b.w, b.i, b.j); });
  for (int a = 0; a < n; a++) {
    Low b = h;
    b.take(blue[a].i, blue[a].j, -1);
    // Red may also increase just one leaf or pass.
    Move red[30];
    int m = 0;
    for (int j = 1; j <= 7; j++)
      for (int i = 0; i < j; i++)
        if (b.legal(i, j))
          red[m++] = {i, j, b.d[i] + (j == 7 ? 0 : b.d[j])};
    for (int i = 0; i < 7; i++)
      red[m++] = {i, i, 2 * b.d[i]};
    red[m++] = {-1, -1, 20};
    sort(red, red + m, [](Move a, Move b) {
      return tie(a.w, a.i, a.j) < tie(b.w, b.i, b.j);
    });
    bool all = true;
    for (int f = 0; f < m; f++) {
      Low r = b;
      int i = red[f].i, j = red[f].j;
      if (i < j)
        r.take(i, j, 1);
      else if (i >= 0)
        ++r.d[i];
      if (!force(r, rounds - 1)) {
        all = false;
        break;
      }
    }
    if (all)
      return seen[k] = true;
  }
  return seen[k] = false;
}

int main() {
  int count = 0;
  for (int mask = 128; mask < 4096; mask++)
    if (countBits(mask) == 7) {
      Board a(7);
      int w[7], n = 0;
      for (int i = 0; i < 12; i++)
        if (mask >> i & 1)
          w[n++] = i;
      for (int i = 0; i < 7; i++) {
        int v = w[i];
        int score = (v < 6 ? -1 : v == 6 ? 0 : 1) + (v == 5 || v == 7);
        a.s[i] = score + 2;
        for (int j = 0; j < i; j++)
          if (w[j] != 5 || v != 7)
            a.flip(i, j);
      }
      for (int i = 0; i < 7; i++) {
        int leaves = 11 - (w[i] == 5 || w[i] == 7);
        int singles = leaves + (w[i] == 6) - countBits(a.a[i]);
        assert(a.single(i) == bool(singles % 2));
      }
      assert(a.fixed());
      ++count;
    }
  printf("verified %d choices %lld replies %zu states\n", count, fixedResponses,
         solved.size());
  assert(count == 791);
  int external = 0;
  for (int j = 7; j <= 12; j++)
    for (int i = 0; i < j; i++)
      if (!(i == 5 && j == 7) && (j < 12 || i == 6)) {
        Board a(7);
        for (int k = 0; k < 7; k++) {
          a.s[k] = k < 5 ? 1 : 2;
          for (int l = 0; l < k; l++)
            a.flip(k, l);
        }
        if (i < 7) {
          --a.s[i];
        }
        bool ok = false;
        for (int u = 0; u < 7; u++)
          for (int v = 0; v <= u; v++)
            if (a.freeMove(u, v)) {
              Board b = a;
              b.play(u, v, 1);
              if (b.fixed())
                ok = true;
            }
        assert(ok);
        ++external;
      }
  assert(external == 45);
  printf("outside %d cumulative %lld replies %zu states\n", external,
         fixedResponses, solved.size());
  Low h;
  for (int i = 0; i < 8; i++)
    for (int j = 0; j < 8; j++)
      assert(h.legal(i, j) == (i != j && (max(i, j) < 7 || min(i, j) == 6)));
  for (auto e : {1, 5, 6, 56}) {
    int r = e == 1 ? 6 : 7;
    first = r;
    p1 = e / 10;
    p2 = e % 10;
    seen.clear();
    bool ok = force(h, r);
    assert(ok);
    printf("%d %d %d %lld %lld\n", e, r, ok, visits, misses);
  }
}

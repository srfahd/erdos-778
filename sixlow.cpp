// The last high-center position on thirteen, with Bob next.
#define FIXED_SLOTS
#define main unused_fixed_main
#include "replay15.cpp"
#undef main
#include <array>

struct Leaves {
  int d[12] = {-1, -1, -1, -1, -1, -1, 1, 1, 1, 1, 1, 1};
  int used[12] = {};

  bool free(int x, int y) const { return !(used[x] >> y & 1); }
  void take(int x, int y, int c) {
    assert(x != y && free(x, y));
    d[x] += c;
    d[y] += c;
    used[x] |= 1 << y;
    used[y] |= 1 << x;
  }

  bool finish(int x, int y) const {
    // The pair is joined in blue. A crossing with no mate costs one.
    assert(free(x, y));
    int single = 0, label[12], size = 0;
    for (int v = 0; v < 12; ++v)
      if (v != x && v != y) {
        label[v] = size++;
        single += (free(x, v) != free(y, v));
      }
    assert(size == 10);
    if (d[x] + d[y] - 2 + single % 2 > -6) return false;
    Board h(10);
    for (int v = 0; v < 12; ++v)
      if (v != x && v != y) {
        for (int w = 0; w < v; ++w)
          if (w != x && w != y && free(v, w))
            h.flip(label[v], label[w]);
        h.s[label[v]] = 4 - d[v] - (free(x, v) != free(y, v));
      }
    for (int i = 0; i < 10; ++i) assert(!h.single(i));
    return h.fixed();
  }
};

using Counts = std::array<long long, 5>;
long long visits, tests;

bool force(Leaves s, int depth, Counts &out) {
  ++visits;
  for (int y = 1; y < 6; ++y)
    for (int x = 0; x < y; ++x)
      if (s.free(x, y) && s.d[x] + s.d[y] <= -4) {
        ++tests;
        if (s.finish(x, y)) {
          out = {};
          out[depth] = 1;
          return true;
        }
      }
  if (depth == 4) return false;
  Board::Choice choices[15];
  int n = 0;
  for (int y = 1; y < 6; ++y)
    for (int x = 0; x < y; ++x)
      if (s.free(x, y))
        choices[n++] = {x, y, s.d[x] + s.d[y]};
  std::sort(choices, choices + n,
            [](auto a, auto b) { return a.priority < b.priority; });
  for (int k = 0; k < n; ++k) {
    Leaves b = s;
    b.take(choices[k].i, choices[k].j, -1);
    Counts totals{};
    bool good = true;
    for (int j = 1; j < 12 && good; ++j)
      for (int i = 0; i < j; ++i)
        if (b.free(i, j)) {
          Leaves r = b;
          r.take(i, j, 1);
          Counts child{};
          if (!force(r, depth + 1, child)) {
            good = false;
            break;
          }
          for (int t = 0; t <= 4; ++t) totals[t] += child[t];
        }
    if (good) {
      out = totals;
      return true;
    }
  }
  return false;
}

int main() {
  Counts out{};
  if (!force(Leaves{}, 0, out)) return 1;
  printf("verified %lld visits %lld tests %lld replies %lld misses\n",
         visits, tests, fixedResponses, fixedMisses);
  for (int t = 0; t <= 4; ++t)
    printf("%d %lld\n", t, out[t]);
}

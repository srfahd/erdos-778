// Standalone proof reader for P11. No generator or search code is included.
// Scores for open play, then slack (ceiling minus score) for fixed targets.
#ifdef NDEBUG
#error Assertions required
#endif
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <unordered_map>
#include <unordered_set>
using namespace std;
using Key = __uint128_t;
struct Hash {
  size_t operator()(Key x) const {
    return (size_t(x >> 64) * 0x844259e74231151dULL) ^
           (size_t(x) * 0x8e7046bbc5a4bbb9ULL);
  }
};
unordered_set<Key, Hash> done;
unordered_map<Key, bool, Hash> solved;
#ifdef FIXED_SLOTS
static_assert(sizeof(size_t) == 8, "64-bit hash index required");
static Key fixedSlots[1u << 25];
static long long fixedMisses;
#endif
long long bytesRead, responses, targets, drops, fixedResponses;
FILE *source;
int readByte() {
  int c = fgetc(source);
  assert(c != EOF);
  ++bytesRead;
  return c;
}
int countBits(int x) { return __builtin_popcount(unsigned(x)); }

struct Board {
#ifdef ELEVEN_BOUND
  static constexpr int slots = 11;
#else
  static constexpr int slots = 10;
#endif
  static constexpr int maxMoves = slots * (slots + 1) / 2;
  int n, a[slots] = {}, s[slots] = {};
  unsigned live;
  explicit Board(int size) : n(size), live((1u << size) - 1) { assert(size <= slots); }
  bool has(int i) const { return i >= 0 && i < n && (live >> i & 1); }
  bool single(int i) const { return (countBits(a[i]) + s[i]) % 2 != 0; }
  bool freeMove(int i, int j) const {
    return has(i) && has(j) && (i == j ? single(i) : (a[i] >> j & 1));
  }
  void flip(int i, int j) {
    assert(i != j && has(i) && has(j));
    a[i] ^= 1 << j;
    a[j] ^= 1 << i;
  }
  void play(int i, int j, int change) {
    assert(freeMove(i, j));
    s[i] += change;
    if (i != j) {
      flip(i, j);
      s[j] += change;
    }
  }
  void forget(int i) {
    assert(has(i));
    for (int j = 0; j < n; ++j)
      if (a[i] >> j & 1) flip(i, j);
    live ^= 1u << i;
  }
  // Sorting only chooses a permutation. Pack every score and edge.
  Key key(bool split = false) const {
    int p[slots], r = 0;
    long long w[slots] = {}, z[slots] = {};
    for (int i = 0; i < n; ++i) if (has(i)) {
      p[r++] = i;
      int f = countBits(a[i]);
      w[i] = split ? 71881 * f + 17333 * s[i] : 64 * f + s[i];
    }
    for (int i = 0; i < n; ++i) if (has(i)) {
      z[i] = w[i] * (split ? 67901 : 4096);
      for (int j = 0; j < n; ++j) if (a[i] >> j & 1)
        z[i] += split ? w[j] * w[j] : w[j];
    }
    sort(p, p + r, [&](int i, int j) {
      return z[i] != z[j] ? z[i] < z[j] : i < j;
    });
    Key x = 1;
    for (int i = 0; i < r; ++i) {
      int v = p[i];
      assert(s[v] >= -32 && s[v] < 32);
      x = 64 * x + (s[v] + 32);
      for (int j = 0; j < i; ++j) x = 2 * x + ((a[v] >> p[j]) & 1);
    }
    return x;
  }

  struct Choice {
    int i, j, priority;
  };
  int choices(Choice *list, bool blue) const {
    int length = 0, need = 0;
    for (int i = 0; i < n; ++i)
      if (has(i) && s[i] < 0) need |= 1 << i;
    assert(blue || !need);
    for (int i = 0; i < n; ++i) if (has(i))
      for (int j = 0; j <= i; ++j) if (freeMove(i, j)) {
        if (need & ~((1 << i) | (1 << j))) continue;
        auto weight = [&](int v) {
          return 12000 / (2 + s[v]) + (blue ? -70 : 70) * countBits(a[v]);
        };
        list[length++] = {i, j, weight(i) + (i == j ? 0 : weight(j))};
      }
    sort(list, list + length, [](Choice l, Choice r) {
#ifdef ORDER_19_TIES
      if (l.priority == r.priority)
        return l.i != r.i ? l.i < r.i : l.j < r.j;
#endif
      return l.priority > r.priority;
    });
    return length;
  }
  // Check Hall's inequalities for assigning every edge to an endpoint
  // with capacity s. Singles are assigned to their sole vertex as moves
  // for its demand, without spending any capacity.
  bool pairs() const {
    int delta[1u << slots];
    delta[0] = 0;
    for (unsigned q = 1; q < (1u << n); ++q) if (!(q & ~live)) {
      unsigned h = q & (q - 1);
      int i = __builtin_ctz(q);
      delta[q] = delta[h] + countBits(a[i] & h) - s[i];
      if (delta[q] > 0) return false;
    }
    return true;
  }
  bool fixed() {
    // All singles beyond the first are split off in pairs. A vertex
    // whose slack covers all ordinary edges can now be ignored.
    int zero = 0;
    for (int i = 0; i < n; ++i) if (has(i)) {
      if (s[i] < 0) return false;
      if (!s[i]) {
        if (a[i] & zero) return false;
        zero |= 1 << i;
      }
    }
    for (int i = 0; i < n; ++i)
      if (has(i) && s[i] >= countBits(a[i])) {
        forget(i);
        i = -1;
      }
    if (!live) return true;
    Key h = key();
#ifdef FIXED_SLOTS
    // The complete key plus its result occupies at most 123 bits at size 11.
    auto &entry = fixedSlots[Hash{}(h) >> 39];
    if (entry / 2 == h) return entry & 1;
    auto remember = [&](bool v) { entry = 2 * h + v; return v; };
    ++fixedMisses;
#else
#ifdef MAX_FIXED_STATES
    if (solved.size() >= MAX_FIXED_STATES) solved.clear();
#endif
    auto old = solved.find(h);
    if (old != solved.end()) return old->second;
    auto remember = [&](bool v) { return solved[h] = v; };
#endif
#ifndef DIRECT15
    if (pairs()) return remember(true);
#endif
    Choice red[maxMoves], blue[maxMoves];
    int length = choices(red, false);
    assert(length > 0);
    for (int i = 0; i < length; ++i) {
      Board u = *this;
      u.play(red[i].i, red[i].j, -1);
      int m = u.choices(blue, true);
      bool success = false;
      for (int j = 0; j < m && !success; ++j) {
        Board b = u;
        b.play(blue[j].i, blue[j].j, 1);
        success = b.fixed();
      }
      if (!success) return remember(false);
      ++fixedResponses;
    }
    return remember(true);
  }

  void target(int t, int i, int j, int k) const {
    assert(t == 2 || t == 4);
#ifdef ONLY_FOUR
    assert(t == 4);
#endif
    assert(has(i));
    Board b = *this;
    for (int v = 0; v < n; ++v) if (has(v)) b.s[v] = t - s[v];
    if (j == -1) {
      assert(k == -1);
      b.s[i] = -t - s[i];
    } else {
      assert(has(j) && i != j);
      b.s[i] = 2 - 2 * t - s[i] - s[j];
      if (k >= 0) {
        assert(k != i && k != j && has(k) && freeMove(i, j));
        assert(freeMove(i, k) || freeMove(j, k));
        // Reserve ij with a crossing edge. Its worst joint cost is
        // one. At k the crossing alone may cost one more.
        b.flip(i, j);
        b.flip(freeMove(i, k) ? i : j, k);
        --b.s[i];
        --b.s[k];
      } else if (freeMove(i, j)) {
        b.flip(i, j);
        b.s[i] -= 2;
      }
      // A repeated edge is a split pair, so multiplicities add modulo two.
      for (int v = 0; v < n; ++v)
        if (b.a[j] >> v & 1) b.flip(i, v);
      b.forget(j);
    }
    assert(b.fixed());
    ++targets;
  }
  void verify() const {
    Key h = key(n == 10);
    if (done.count(h)) return;
    int op = readByte();
    if (op == 255) {
      assert(n == 9);
      int hi = -100, lo = 100;
      for (int i = 0; i < n; ++i) if (has(i)) {
        int upper = s[i] + countBits(a[i]) + single(i);
        hi = max(hi, upper);
        lo = min(lo, upper);
      }
      assert(hi + lo <= 0);
    } else if (op == 254) {
      long long start = responses;
      for (int i = 0; i < n; ++i)
        for (int j = 0; j <= i; ++j) if (freeMove(i, j)) {
          Board u = *this;
          u.play(i, j, 1);
          int m = readByte();
          assert(m / 10 >= m % 10);
          u.play(m / 10, m % 10, -1);
          ++responses;
          u.verify();
        }
      assert(responses > start);
    } else if (op >= 128) {
      assert(n == 9);
      int i = (op - 128) / 10, j = (op - 128) % 10;
      assert(has(i) && has(j) && i > j);
      int cost = 2 * freeMove(i, j) + (single(i) != single(j));
      for (int v = 0; v < n; ++v) if (has(v) && v != i && v != j)
        cost += freeMove(i, v) != freeMove(j, v);
      assert(s[i] + s[j] + cost <= 0);
      Board u = *this;
      u.forget(i);
      u.forget(j);
      ++drops;
      u.verify();
    } else {
      int second = readByte();
      target(2 + second / 11, op / 11, op % 11 - 1, second % 11 - 1);
    }
    done.insert(h);
  }
};

struct Line {
  int k;
  const char *red, *blue, *pair;
};
const Line lines[] = {
    {0,"bc","ad","ad"},
    {1,"bd","bc","ac"}, {1,"cd","ad","cd"}, {1,"de","bc","ac"},
    {2,"ce","bd","bd"}, {2,"cf","af","cf"}, {2,"fg","bd","bd"},
    {3,"hi","df","df"}, {3,"ch","df","df"}, {3,"bc","df","df"},
    {3,"bh","df","df"}, {3,"ce","df","df"},
    {4,"bd","fh","fh"}, {4,"bc","fh","fh"}, {4,"ce","fh","fh"},
    {4,"bj","fh","fh"}, {4,"cj","fh","fh"}, {4,"jk","fh","fh"},
    {2,"bd","af","ce"}, {3,"bd","bc","eg"}, {2,"bf","af","ce"},
    {1,"bc","de","de"}, {2,"bc","de","de"}
};
int type(int k, int x, int y) {
  assert(1 <= x && x <= 10 && 1 <= y && y <= 10 && x != y);
  auto group = [k](int i) { return i > 2 * k ? 2 : i % 2; };
  int i = group(x), j = group(y);
  return 3 * min(i, j) + max(i, j);
}
void interrupted(Line l) {
  int score[11] = {2}, label[11] = {};
  bool used[11][11] = {};
  auto place = [&](int i, int j, int sign) {
    assert(i != j && 0 <= i && i <= 10 && 0 <= j && j <= 10);
    assert(!used[i][j]);
    used[i][j] = used[j][i] = true;
    score[i] += sign;
    score[j] += sign;
  };
  for (int j = 1; j <= 2 * l.k; ++j) place(0, j, j % 2 ? 1 : -1);
  place(l.red[0] - 'a', l.red[1] - 'a', 1);
  place(l.blue[0] - 'a', l.blue[1] - 'a', -1);
  int x = l.pair[0] - 'a', y = l.pair[1] - 'a';
  assert(x != y && 0 <= x && x <= 10 && 0 <= y && y <= 10);
  assert(score[x] + score[y] + 2 * !used[x][y] <= 0);
  Board b(9);
  int size = 0;
  for (int i = 0; i <= 10; ++i) if (i != x && i != y) {
    assert(used[i][x] == used[i][y]);
    label[i] = size++;
    b.s[label[i]] = score[i];
    for (int j = 0; j < i; ++j)
      if (j != x && j != y && !used[i][j]) b.flip(label[i], label[j]);
  }
  assert(size == 9);
  for (int i = 0; i < 9; ++i) assert(!b.single(i));
  b.verify();
}
void splitStar() {
  // The ten spokes have split five and five. Center score two.
  Board b(10);
  for (int i = 0; i < 10; ++i) {
    b.s[i] = i < 5 ? 1 : -1;
    for (int j = 0; j < i; ++j) b.flip(i, j);
  }
  b.verify();
}

int main(int argc, char **argv) {
  if (argc != 2 || !(source = fopen(argv[1], "rb"))) return 2;
  bool pending[5][9] = {};
  for (int k = 0; k < 5; ++k)
    for (int i = 1; i <= 10; ++i)
      for (int j = 1; j < i; ++j) pending[k][type(k, i, j)] = true;
  int roots = 0;
  for (int group : {5, 0, 1, 2, 3, 4, 6}) {
    done.clear();
    if (group == 5) splitStar();
    for (int r = 0; r < 23; ++r) {
      Line l = lines[r];
      if ((r < 18 ? l.k : 6) != group) continue;
      assert(0 <= l.k && l.k < 5);
      int c = type(l.k, l.red[0] - 'a', l.red[1] - 'a');
      assert(pending[l.k][c]);
      pending[l.k][c] = false;
      interrupted(l);
      ++roots;
    }
    printf("Group %d verified, %zu open states, %lld bytes read so far\n",
           group, done.size(), bytesRead);
    fflush(stdout);
  }
  for (auto &row : pending)
    for (bool cell : row) assert(!cell);
  assert(roots == 23 && fgetc(source) == EOF && !ferror(source));
  fclose(source);
  printf("P11 verified. Split star and %d interruptions, %lld open replies, "
         "%lld targets, %lld drops, %zu fixed states, %lld fixed replies\n",
         roots, responses, targets, drops, solved.size(), fixedResponses);
  return 0;
}

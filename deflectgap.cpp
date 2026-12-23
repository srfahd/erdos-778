// Obstruction to commitment after the matching strategy's first three replies.
// All scores are red minus blue. Terminal loops have incidence two.
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <set>
#include <string>
#include <vector>
using namespace std;

using U = unsigned;
using Edge = pair<int, int>;
constexpr U bit(int i) { return 1u << i; }
int sizeOf(U mask) { return __builtin_popcount(mask); }
int firstOf(U mask) {
  assert(mask);
  return __builtin_ctz(mask);
}
#define EACH(i, S)                                                             \
  for (U m##i = (S), i; m##i && (i = firstOf(m##i), 1); m##i &= m##i - 1)

const char alphabet[] = "0123456789abcdefghijklmnopqrstuvwxyz";
int label(char x) { return strchr(alphabet, x) - alphabet; }
constexpr int K = 4;
constexpr int outside = 2 * K + 1;

// After canceling pairs of moves the edges are simple except for loops.
// Store an edge only at its lower endpoint. d is ceiling minus score.
struct Residual {
  int n = 0, d[32] = {};
  U edge[32] = {};

  void toggle(int i, int j) {
    if (j < i)
      swap(i, j);
    edge[i] ^= bit(j);
  }
  bool possible() const {
    int need[32] = {};
    for (int i = 0; i < n; ++i) {
      if (d[i] < 0)
        return false;
      EACH(j, edge[i]) {
        if (i == j)
          ++need[i];
        else if (!d[i])
          ++need[j];
        else if (!d[j])
          ++need[i];
      }
    }
    for (int i = 0; i < n; ++i)
      if (need[i] > d[i])
        return false;
    return true;
  }
  bool bob() const {
    if (!possible())
      return false;
    for (int i = 0; i < n; ++i)
      EACH(j, edge[i]) {
        Residual r = *this;
        r.toggle(i, j);
        --r.d[i];
        --r.d[j];
        bool replied = false, won = false;
        for (int a = 0; a < n && !won; ++a)
          EACH(b, r.edge[a]) {
            replied = true;
            Residual s = r;
            s.toggle(a, b);
            ++s.d[a];
            ++s.d[b];
            if (s.bob()) {
              won = true;
              break;
            }
          }
        if (!replied)
          return r.possible();
        if (!won)
          return false;
      }
    return true;
  }
};

struct Search {
  U red[32] = {}, blue[32] = {}, core, ext, pairMask[K];
  int degree[32] = {}, group[32], x[K], y[K], v;
  int initial = 0, next = 0, freshReds, allowance, remaining;
  bool coreMissing;
  vector<Edge> extra;
  Edge choices[1024];
  int nChoices;
  set<string> firstBlues;
  long long tested = 0, passed = 0;

  void play(int a, int b, bool isRed) {
    assert(a != b && !((red[a] | blue[a]) & bit(b)));
    U *e = isRed ? red : blue;
    e[a] |= bit(b);
    e[b] |= bit(a);
    degree[a] += isRed ? 1 : -1;
    degree[b] += isRed ? 1 : -1;
    next = max(next, 1 + max(a, b));
  }
  void add(int a, int b) {
    assert(a != b && !((red[a] | blue[a]) & bit(b)));
    --degree[a];
    --degree[b];
    blue[a] |= bit(b);
    blue[b] |= bit(a);
    extra.emplace_back(a, b);
  }
  void undo() {
    auto [a, b] = extra.back();
    extra.pop_back();
    ++degree[a];
    ++degree[b];
    blue[a] ^= bit(b);
    blue[b] ^= bit(a);
  }
  int row(int i) const { return degree[i] + sizeOf(blue[i] & core); }
  int pairScore(int k) const { return degree[x[k]] + degree[y[k]]; }
  bool loop(int k) const { return !((red[x[k]] | blue[x[k]]) & bit(y[k])); }

  // A blue may precede the next fresh red only if no unplayed red touches it.
  // Overestimate by letting a still needed core opening be played at any time.
  bool chronology() const {
    U mask = bit(freshReds) - 1;
    bool reach[128] = {true};
    assert(mask < 128);
    vector<U> uses;
    for (auto [i, j] : extra) {
      U z = 0;
      for (int a : {i, j})
        if (a >= initial && a < next)
          z |= bit((a - initial) / 2);
      uses.push_back(z);
    }
    for (U used = 0; used < mask; ++used)
      if (reach[used]) {
        int count = coreMissing;
        for (U z : uses)
          count += !(z & ~used);
        if (count > sizeOf(used))
          EACH(i, mask ^ used) reach[used | bit(i)] = true;
      }
    return reach[mask];
  }

  void check() {
    int a[K] = {}, intoV = 0;
    EACH(i, core) {
      if (row(i) > 1)
        return;
      if (row(i) < 1)
        continue;
      for (int k = 0; k < K; ++k)
        if (sizeOf((red[i] | blue[i]) & pairMask[k]) == 1)
          ++a[k];
      if (!((red[i] | blue[i]) & bit(v)))
        ++intoV;
    }
    if (degree[v] + intoV > 3)
      return;
    for (int k = 0; k < K; ++k)
      if (pairScore(k) + a[k] + loop(k) > 0)
        return;
    if (!chronology())
      return;
    ++tested;

    Residual r;
    r.n = K + 1;
    r.d[K] = 3 - degree[v];
    for (int k = 0; k < K; ++k)
      r.d[k] = -pairScore(k);
    EACH(i, core) {
      group[i] = r.n;
      r.d[r.n++] = 1 - row(i);
    }
    EACH(i, ext) {
      U higher = ext & ~(bit(i + 1) - 1);
      EACH(j, (higher | core) & ~(red[i] | blue[i]))
      r.toggle(group[i], group[j]);
    }
    // Untouched rows have one surviving link at v. Cancel them in twos.
    if (!(sizeOf(core) & 1)) {
      r.d[r.n] = 1;
      r.toggle(K, r.n++);
    }
    if (!r.bob())
      return;
    ++passed;
    if (coreMissing)
      firstBlues.insert("core");
    for (auto [i, j] : extra) {
      if ((i >= initial && i < next) || (j >= initial && j < next))
        continue;
      if (i >= next || j >= next)
        firstBlues.insert("new");
      else
        firstBlues.insert(string(1, alphabet[min(i, j)]) + alphabet[max(i, j)]);
    }
  }

  void complete(int start, int left) {
    if (!left) {
      check();
      return;
    }
    // Each additional blue reduces the positive part sum by at most two.
    int a[K] = {}, sum = 0;
    EACH(i, core) if (i != 1 && row(i) == 1) {
      int j = firstOf(red[i]);
      if (j != v)
        ++a[group[j]];
    }
    for (int k = 0; k < K; ++k)
      sum += max(0, pairScore(k) + a[k] + loop(k));
    if (sum > 2 * left)
      return;
    for (int p = start; p < nChoices; ++p) {
      auto [i, j] = choices[p];
      if ((bit(j) & core) && row(j) < 1 - allowance)
        continue;
      add(i, j);
      complete(p + 1, left - 1);
      undo();
    }
  }

  void pairsReady() {
    // At most one pair edge may be left free.
    for (int skip = -1; skip < (allowance ? K : 0); ++skip) {
      if (skip >= 0 && !loop(skip))
        continue;
      for (int k = 0; k < K; ++k)
        if (k != skip && loop(k))
          add(x[k], y[k]);
      int left = remaining - int(extra.size());
      if (left >= 0) {
        nChoices = 0;
        EACH(i, ext) {
          U higher = ext & ~(bit(i + 1) - 1);
          EACH(j, (higher | core) & ~(red[i] | blue[i])) {
            if ((bit(j) & ext) && group[i] == group[j])
              continue;
            if ((bit(j) & core) && row(j) < 1 - allowance)
              continue;
            choices[nChoices++] = {i, j};
          }
        }
        complete(0, left);
      }
      while (!extra.empty())
        undo();
    }
  }
  void pairUp(U unseen, int k, int budget) {
    if (!unseen) {
      pairsReady();
      return;
    }
    int i = firstOf(unseen);
    unseen ^= bit(i);
    EACH(j, unseen) {
      x[k] = i;
      y[k] = j;
      pairMask[k] = bit(i) | bit(j);
      group[i] = group[j] = k;
      if (budget >= loop(k))
        pairUp(unseen ^ bit(j), k + 1, budget - loop(k));
    }
  }
  void partition(int covered) {
    core = (bit(covered) - 1) ^ ext;
    int count = 0, negative = 0;
    EACH(i, core) {
      if (red[i] & core)
        return;
      count += sizeOf(blue[i] & core);
      negative += max(0, -row(i));
    }
    if (count > 2 || negative > 1)
      return;
    coreMissing = !count;
    remaining = freshReds + 1 - int(coreMissing);
    EACH(i, ext) {
      if (!red[i])
        continue;
      int z = 0;
      EACH(j, (red[i] | blue[i]) & core) z += (row(j) >= 1);
      allowance = degree[i] + z - 2 - negative;
      if (allowance < 0)
        continue;
      assert(allowance <= 1);
      v = i;
      group[i] = K;
      pairUp(ext ^ bit(v), 0, remaining + allowance);
    }
  }
  void run(const string &prefix, int s) {
    assert(prefix.size() % 4 == 2);
    for (int i = 0; i < int(prefix.size()); i += 2)
      play(label(prefix[i]), label(prefix[i + 1]), i % 4 == 0);
    initial = next;
    freshReds = s - int((prefix.size() + 2) / 4);
    for (int i = 0; i < freshReds; ++i)
      play(next, next + 1, true);
    for (U sel = 0; sel < bit(initial); ++sel)
      for (int k = 0; k <= freshReds; ++k) {
        int unused = outside - sizeOf(sel) - freshReds - k;
        if (unused < 0)
          continue;
        assert(next + unused + 1 < 32);
        ext = sel | ((bit(unused) - 1) << next);
        for (int i = 0; i < freshReds; ++i)
          ext |= bit(initial + 2 * i) | (i < k ? bit(initial + 2 * i + 1) : 0u);
        // One extra core row without red is allowed to receive a future blue.
        partition(next + unused + 1);
      }
  }
};

void test(string suffix, const set<string> &expected) {
  string prefix = "01023435671418" + suffix;
  set<string> firstBlues;
  printf("%s", prefix.c_str());
  for (int s = (prefix.size() + 2) / 4; s <= 10; ++s) {
    Search t;
    t.run(prefix, s);
    firstBlues.insert(t.firstBlues.begin(), t.firstBlues.end());
    printf(" %lld/%lld", t.passed, t.tested);
  }
  for (const string &e : firstBlues)
    printf(" %s", e.c_str());
  puts("");
  assert(firstBlues == expected);
}
int main() {
  test("", {"15", "48"});
  test("1529", {});
  test("4859", {"13", "15", "45"});
  for (string e : {"13", "15", "45"})
    test("4859" + e + "2a", {});
}

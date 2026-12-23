// A one-repeat obstruction to the independent transfer by nine.
// All scores are red minus blue. Terminal loops have incidence two.
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <map>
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
int label(char x) {
  const char *p = strchr(alphabet, x);
  assert(p && p < alphabet + 22);
  return int(p - alphabet);
}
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
  int repeat = -1, deletedExcess = 0;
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
    bool reach[2048] = {true};
    assert(mask < 2048);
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
        int count = coreMissing + deletedExcess;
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
    // Canonically name one or two new endpoints. A blue containing
    // either endpoint of a later fresh red cannot be played first.
    auto record = [&](int i, int j) {
      if (j < i)
        swap(i, j);
      if (j >= next)
        j = initial;
      if (i >= next) {
        i = initial;
        j = initial + 1;
      }
      firstBlues.insert(string(1, alphabet[i]) + alphabet[j]);
    };
    if (coreMissing) {
      record(next, next + 1);
      EACH(i, core & (bit(initial) - 1)) {
        record(i, next);
        EACH(j, core & (bit(i) - 1)) record(j, i);
      }
    }
    for (auto [i, j] : extra) {
      if ((i >= initial && i < next) || (j >= initial && j < next))
        continue;
      record(i, j);
    }
  }

  void complete(int start, int left) {
    if (!left) {
      check();
      return;
    }
    // Each additional blue reduces the positive part sum by at most two.
    int a[K] = {}, sum = 0;
    EACH(i, core) if (i != repeat && row(i) == 1) {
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
    remaining = freshReds + 1 - deletedExcess - int(coreMissing);
    if (remaining < 0)
      return;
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
    extend((prefix.size() + 2) / 4, 0, s);
  }
  void extend(int keptRed, int d, int s) {
    deletedExcess = d;
    initial = next;
    for (int i = 0; i < initial; ++i)
      if (sizeOf(red[i]) > 1) {
        assert(sizeOf(red[i]) == 2 && repeat == -1 && blue[i]);
        repeat = i;
      }
    freshReds = s - keptRed;
    for (int i = 0; i < freshReds; ++i)
      play(next, next + 1, true);
    for (U sel = 0; sel < bit(initial); ++sel)
      for (int k = 0; k <= freshReds; ++k) {
        int unused = outside - sizeOf(sel) - freshReds - k;
        if (unused < 0)
          continue;
        if (next + unused + 1 > 22)
          continue;
        ext = sel | ((bit(unused) - 1) << next);
        for (int i = 0; i < freshReds; ++i)
          ext |= bit(initial + 2 * i) | (i < k ? bit(initial + 2 * i + 1) : 0u);
        // One extra core row without red is allowed to receive a future blue.
        partition(next + unused + 1);
      }
  }
};

// A record is the complete path ending in a prescribed red move.
map<string, string> moves;
long long matched[11] = {}, repeated[11] = {}, tested[11] = {}, passed[11] = {};
int total = 0;

bool allEven = false;
long long projections = 0, projectedTests = 0, projectedPasses = 0;

// The deleted four-vertex components meet the prefix in some red
// edges and possibly in blue crossings between two of those reds.
void projection(const string &path, int n, int top, U omit,
                const set<string> &candidates) {
  const int reds = (path.size() + 2) / 4;
  int owner[22], mate[11], crossings[11] = {};
  fill(owner, owner + 22, -1);
  fill(mate, mate + 11, -1);
  U removed = 0;
  EACH(i, omit) for (int j : {0, 1}) {
    int a = label(path[4 * i + j]);
    if (owner[a] != -1)
      return;
    owner[a] = i;
    removed |= bit(a);
  }

  string kept;
  int d = sizeOf(omit);
  set<string> occupied;
  for (int k = 0; k < int(path.size()); k += 2) {
    string e = path.substr(k, 2);
    occupied.insert(e);
    int i = owner[label(e[0])], j = owner[label(e[1])];
    if (i < 0 && j < 0) {
      kept += e;
      kept += k % 4 == 0 ? 'r' : 'b';
    } else if (k % 4 == 0) {
      if (!(omit & bit(k / 4)))
        return;
    } else {
      if (i < 0 || j < 0 || i == j)
        return;
      if ((mate[i] >= 0 && mate[i] != j) || (mate[j] >= 0 && mate[j] != i))
        return;
      mate[i] = j;
      mate[j] = i;
      if (++crossings[i] > 2 || ++crossings[j] > 2)
        return;
      --d;
    }
  }
  assert(d >= 0);
  ++projections;

  // Identify possible first blues among omitted moves. A red edge
  // with no prior blue contact may be grouped with any other such edge.
  set<string> first;
  EACH(i, omit) EACH(j, omit) if (i < j) {
    if (mate[i] != int(j) && (mate[i] >= 0 || mate[j] >= 0))
      continue;
    for (int a : {0, 1})
      for (int b : {0, 1}) {
        string e = {path[4 * i + a], path[4 * j + b]};
        sort(e.begin(), e.end());
        if (!occupied.count(e))
          first.insert(e);
      }
  }

  int to[24], from[24], size = 0;
  for (int i = 0; i < n + 2; ++i)
    if (!(removed & bit(i))) {
      to[i] = size;
      from[size++] = i;
    }
  const int keptRed = reds - sizeOf(omit);
  const int keptBlue = keptRed - 1 + d;
  for (int s = max(keptRed, keptBlue); s <= top; ++s) {
    Search t;
    for (int k = 0; k < int(kept.size()); k += 3)
      t.play(to[label(kept[k])], to[label(kept[k + 1])], kept[k + 2] == 'r');
    assert(t.next == size - 2);
    t.extend(keptRed, d, s);
    projectedTests += t.tested;
    projectedPasses += t.passed;
    if (!t.passed)
      continue;
    assert(s > keptRed);
    for (const string &e : t.firstBlues) {
      int i = from[label(e[0])], j = from[label(e[1])];
      assert(i < j && j < n + 2);
      first.insert(string(1, alphabet[i]) + alphabet[j]);
    }
    for (const string &e : first)
      assert(candidates.count(e));
  }
}

void audit(const string &path) {
  assert(path.size() % 4 == 2);
  int reds = int((path.size() + 2) / 4);
  assert(reds >= 2 && reds <= 10);
  int n = 0, count[22] = {};
  bool hasBlue[22] = {}, active = false;
  for (int i = 0; i < int(path.size()); i += 2) {
    int a = label(path[i]), b = label(path[i + 1]);
    assert(a < b && a <= n && b <= max(n, a + 1));
    n = max(n, b + 1);
    if (i % 4 == 0) {
      for (int x : {a, b}) {
        assert(++count[x] <= 2);
        if (count[x] == 2) {
          assert(!active && hasBlue[x]);
          active = true;
        }
      }
    } else
      hasBlue[a] = hasBlue[b] = true;
  }
  assert(n <= 21);
  ++total;
  ++(active ? repeated : matched)[reds];
  int top = active ? 10 : 7;
  assert(reds <= top);
  set<string> candidates;
  for (int s = reds; s <= top; ++s) {
    Search t;
    t.run(path, s);
    tested[s] += t.tested;
    passed[s] += t.passed;
    if (s == reds)
      assert(!t.passed);
    candidates.insert(t.firstBlues.begin(), t.firstBlues.end());
  }
  if (allEven)
    for (U omit = 1; omit < bit(reds); ++omit)
      projection(path, n, top, omit, candidates);
  if (reds == 2) {
    assert(path == "010234");
    const set<string> alternatives = {"03", "04", "13", "14",
                                      "15", "35", "45", "56"};
    assert(candidates == alternatives);
    // Interchange 3,4 in these three cases.
    for (string e : {"04", "14", "45"})
      candidates.erase(e);
  }
  for (const string &e : candidates) {
    string h = path + e;
    auto it = moves.find(h);
    if (it == moves.end())
      cerr << "missing " << h << endl;
    assert(it != moves.end());
    string f = it->second;
    moves.erase(it);
    audit(h + f);
  }
}

int main(int argc, char **argv) {
  if (argc > 1) {
    assert(argc == 2 && string(argv[1]) == "--all-even");
    allEven = true;
  }
  string h;
  while (cin >> h) {
    assert(h.size() >= 10 && h.size() % 4 == 2);
    assert(moves.emplace(h.substr(0, h.size() - 2), h.substr(h.size() - 2))
               .second);
  }
  assert(cin.eof());
  audit("010234");
  assert(moves.empty());
  cout << total << " red prefixes" << endl;
  for (int i = 2; i <= 10; ++i) {
    cout << i << " " << matched[i] << " " << repeated[i] << " " << passed[i]
         << " " << tested[i] << endl;
  }
  if (allEven)
    cout << projections << " projections, " << projectedPasses << "/"
         << projectedTests << " additional passes/tests" << endl;
}

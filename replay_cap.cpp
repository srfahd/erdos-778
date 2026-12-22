// Check a supplied strategy for the cap-three subproblem on P10.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_set>
using namespace std;

static ifstream strategy;
static unordered_set<string> proved;
static uint64_t replies, leaves;
// Optional trace of an actual branch consisting entirely of graph moves.
// Normal certificate replay never uses a target.
static string target;
static bool found = false;

struct Board {
  int need[10] = {4, 3, 3, 3, 3, 3, 3, 3, 3, 3};
  int singles[10] = {};
  bool freeEdge[10][10] = {};
  bool active[10] = {};
  Board() {
    for (int i = 0; i < 10; ++i) {
      active[i] = true;
      for (int j = 0; j < i; ++j)
        freeEdge[i][j] = freeEdge[j][i] = true;
    }
  }

  // Reserve pairs of moves incident only to the same active vertex.
  // Remove satisfied vertices, possibly exposing more such pairs.
  void reduce() {
    bool changed;
    do {
      changed = false;
      for (int i = 0; i < 10; ++i)
        if (active[i]) {
          need[i] -= singles[i] / 2;
          singles[i] %= 2;
          if (need[i] <= 0) {
            changed = true;
            active[i] = false;
            singles[i] = 0;
            for (int j = 0; j < 10; ++j)
              if (freeEdge[i][j]) {
                freeEdge[i][j] = freeEdge[j][i] = false;
                ++singles[j];
              }
          }
        }
    } while (changed);
  }

  // The key records all counts and the entire remaining graph.
  // Vertex weights only choose the ordering.
  string key() const {
    int order[10], n = 0;
    uint64_t h[10], z[10];
    for (int i = 0; i < 10; ++i)
      if (active[i]) {
        order[n++] = i;
        h[i] = 1 + 4099 * count(freeEdge[i], freeEdge[i] + 10, true) +
               257 * need[i] + 17 * singles[i];
      }
    for (int i = 0; i < 10; ++i)
      if (active[i]) {
        z[i] = 177701 * h[i];
        for (int j = 0; j < 10; ++j)
          if (freeEdge[i][j])
            z[i] += h[j] * h[j];
      }
    sort(order, order + n,
         [&](int i, int j) { return z[i] != z[j] ? z[i] < z[j] : i < j; });
    string result;
    result.reserve(n * (n + 1) / 2);
    for (int i = 0; i < n; ++i) {
      int a = order[i];
      result += char(2 * need[a] + singles[a]);
      for (int j = 0; j < i; ++j)
        result += freeEdge[a][order[j]] ? '1' : '0';
    }
    return result;
  }

  void claim(int i, int j, bool blue) {
    if (i == j) {
      if (!singles[i])
        throw runtime_error("invalid single move");
      --singles[i];
    } else {
      if (!freeEdge[i][j])
        throw runtime_error("invalid edge");
      freeEdge[i][j] = freeEdge[j][i] = false;
      if (blue)
        --need[j];
    }
    if (blue)
      --need[i];
  }

  // Codes 100 and above name a reply among moves with largest
  // weight, in increasing endpoint order. Other codes are literal.
  int best(int rank) const {
    int w[10] = {}, code[55], size = 0, top = -100000;
    for (int i = 0; i < 10; ++i)
      if (active[i]) {
        int d = count(freeEdge[i], freeEdge[i] + 10, true);
        int slack = d + singles[i] - 2 * need[i];
        if (slack < -1)
          throw runtime_error("invalid slack");
        w[i] = 10000 / (2 + slack) - 150 * need[i] + d;
      }
    for (int i = 0; i < 10; ++i)
      for (int j = 0; j <= i; ++j) {
        if (i == j ? !singles[i] : !freeEdge[i][j])
          continue;
        int score = w[i] + (i == j ? 0 : w[j]);
        if (score > top) {
          top = score;
          size = 0;
        }
        if (score == top)
          code[size++] = 10 * i + j;
      }
    if (rank >= size)
      throw runtime_error("invalid rank");
    return code[rank];
  }
  void check(int offset = -1) {
    reduce();
    if (none_of(active, active + 10, [](bool b) { return b; })) {
      if (offset >= 0 && size_t(offset) == target.size()) {
        found = true;
        cout << "All demands discharged at reply " << replies << endl;
      }
      ++leaves;
      return;
    }
    string k = key();
    if (proved.count(k))
      return;
    bool moved = false;
    for (int i = 0; i < 10; ++i)
      for (int j = 0; j <= i; ++j) {
        if (i == j ? !singles[i] : !freeEdge[i][j])
          continue;
        moved = true;
        Board child = *this;
        child.claim(i, j, false);
        int c = strategy.get();
        if (c >= 100)
          c = child.best(c - 100);
        if (c < 0 || c >= 100 || c / 10 < c % 10)
          throw runtime_error("bad or missing byte");
        child.claim(c / 10, c % 10, true);
        ++replies;
        // Match only literal graph edges, never an abstract single.
        int next = -1;
        if (offset >= 0 && size_t(offset + 4) <= target.size() &&
            i != j && c / 10 != c % 10 &&
            target.compare(offset, 4, to_string(10 * i + j) + to_string(c)) == 0) {
          next = offset + 4;
          cout << replies << " " << 10 * i + j << "/" << c << endl;
        }
        child.check(next);
        if (found) return;
      }
    if (!moved)
      throw runtime_error("unmet requirement");
    proved.insert(k);
  }
};

int main(int argc, char **argv) {
  if (argc != 2 && argc != 3) return 2;
  if (argc == 3) {
    target = argv[2];
    if (target.empty() || target.size() % 4) return 2;
  }
  strategy.open(argv[1], ios::binary);
  if (!strategy)
    return 2;
  try {
    Board{}.check(target.empty() ? -1 : 0);
    if (!target.empty()) return found ? 0 : 1;
    if (strategy.get() != EOF || strategy.bad())
      throw runtime_error("trailing bytes or read error");
    cout << "P10 cap 3 verified, non-leaves " << proved.size() << ", replies "
         << replies << ", leaves " << leaves << endl;
  } catch (const exception &e) {
    cerr << "Rejected at reply " << replies << ", " << e.what() << endl;
    return 1;
  }
  return 0;
}

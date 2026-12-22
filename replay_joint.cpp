// Check the P10 strategy. No search tables or generator routines are used.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_set>
using namespace std;

using Bits = unsigned;
constexpr int N = 10;
constexpr Bits all = (1u << N) - 1;
inline int sizeOf(Bits b) { return __builtin_popcount(b); }
inline Bits bit(int i) { return 1u << i; }
inline int first(Bits b) { return __builtin_ctz(b); } // b nonempty
FILE *file;
unordered_set<string> openSeen, fixedSeen;
uint64_t bytes, hall, cycle, pairsChosen, replies, dropped;

void require(bool ok, const char *message) {
  if (!ok)
    throw runtime_error(message);
}
int readByte() {
  int c = fgetc(file);
  require(c != EOF, "missing byte");
  ++bytes;
  return c;
}

struct Board {
  Bits live = all;
  Bits adj[N] = {};
  int b[N] = {4, 3, 3, 3, 3, 3, 3, 3, 3, 3};
  int singles[N] = {};

  Board() {
    for (int i = 0; i < N; ++i)
      adj[i] = all ^ bit(i);
  }
  int degree(int i) const { return sizeOf(adj[i]); }
  int free(int i) const { return degree(i) + singles[i]; }
  bool has(int i, int j) const {
    return i == j ? singles[i] > 0 : (adj[i] & bit(j)) != 0;
  }
  void remove(int i, int j) {
    adj[i] &= ~bit(j);
    adj[j] &= ~bit(i);
  }
  void take(int i, int j, bool blue) {
    require(i < N && j <= i && (live & bit(i)) && (live & bit(j)) && has(i, j),
            "illegal move");
    if (i == j)
      --singles[i];
    else {
      remove(i, j);
      b[j] -= blue;
    }
    b[i] -= blue;
  }
  void reserve(int i) {
    b[i] -= singles[i] / 2;
    singles[i] %= 2;
  }
  // Sorting may miss symmetries. The string contains the actual data.
  string key(Bits eligible) const {
    int order[N], n = 0;
    int64_t h[N] = {}, weight[N] = {};
    for (int i = 0; i < N; ++i)
      if (live & bit(i)) {
        order[n++] = i;
        h[i] = 1 + 4099 * degree(i) + 257 * (b[i] + (eligible ? 2 : 0)) +
               17 * singles[i] + 13761 * bool(eligible & bit(i));
      }
    for (int i = 0; i < N; ++i)
      if (live & bit(i)) {
        weight[i] = 177701 * h[i];
        for (Bits t = adj[i]; t; t &= t - 1)
          weight[i] += h[first(t)] * h[first(t)];
      }
    sort(order, order + n, [&](int i, int j) {
      return weight[i] != weight[j] ? weight[i] < weight[j] : i < j;
    });
    string result;
    result.reserve(n * (n + 1) / 2);
    for (int a = 0; a < n; ++a) {
      int i = order[a];
      require(b[i] >= -10 && b[i] <= 20 && singles[i] >= 0 && singles[i] <= 1,
              "bad key");
      result +=
          char(4 * (b[i] + 10) + 2 * singles[i] + bool(eligible & bit(i)));
      for (int j = 0; j < a; ++j)
        result += has(i, order[j]) ? '1' : '0';
    }
    return result;
  }

  // At every branching node check all graph edges and all isolated singles.
  // Nonisolated singles are dominated by graph edges at the same vertex.
  void branch(Bits eligible, int rounds) const {
    int count = 0;
    for (int i = 0; i < N; ++i)
      if (live & bit(i)) {
        for (int j = 0; j <= i; ++j) {
          if (!has(i, j) || (i == j && degree(i)))
            continue;
          Board next = *this;
          next.take(i, j, false);
          int c = readByte();
          next.take(c / 10, c % 10, true);
          ++replies;
          ++count;
          if (eligible)
            next.open(eligible, rounds + 1);
          else
            next.fixed();
        }
      }
    require(count > 0, "empty branch");
  }

  // Fixed demands. Compute the smallest maximizing set by scanning all
  // subsets, in numeric order, with delta(empty)=0.
  void fixed() {
    Bits pool = live;
    int s[N];
    for (int i = 0; i < N; ++i)
      if (live & bit(i)) {
        s[i] = free(i) - 2 * b[i];
        require(s[i] >= 0, "negative slack");
      }
    // A vertex whose internal degree cannot exceed its slack can be
    // removed from a candidate set without decreasing the deficiency.
    for (;;) {
      Bits old = pool;
      for (Bits t = pool; t; t &= t - 1) {
        int i = first(t);
        if (s[i] >= sizeOf(adj[i] & pool))
          pool ^= bit(i);
      }
      if (pool == old)
        break;
    }
    static int delta[1 << N];
    Bits best = 0;
    for (Bits t = (-pool) & pool; t; t = (t - pool) & pool) {
      int i = first(t);
      Bits rest = t & (t - 1);
      delta[t] = delta[rest] + sizeOf(adj[i] & rest) - s[i];
      if (delta[t] > delta[best])
        best = t;
    }
    if (!best) {
      ++hall;
      return;
    }
    if (delta[best] == 1) {
      int twice = 0;
      for (Bits t = best; t; t &= t - 1)
        twice += sizeOf(adj[first(t)] & best);
      require(twice >= 2 * sizeOf(best), "tree with deficiency one");
      ++cycle;
      return;
    }
    live = best;
    for (int i = 0; i < N; ++i)
      if (best & bit(i)) {
        singles[i] += sizeOf(adj[i] & ~best);
        adj[i] &= best;
        reserve(i);
      }
    string k = key(0);
    if (fixedSeen.count(k))
      return;
    branch(0, 0);
    fixedSeen.insert(k);
  }

  // Before commitment, remove vertices excluded as targets
  // whose ordinary demands can already be met using their singles.
  void reduce(Bits &eligible) {
    for (int i = 0; i < N; ++i)
      if (eligible & bit(i)) {
        if (b[i] + 3 > free(i))
          eligible &= ~bit(i);
      }
    for (;;) {
      int i = 0;
      while (i < N &&
             (!(live & bit(i)) || (eligible & bit(i)) || singles[i] / 2 < b[i]))
        ++i;
      if (i == N)
        break;
      live ^= bit(i);
      ++dropped;
      for (int j = 0; j < N; ++j)
        if (adj[i] & bit(j)) {
          remove(i, j);
          ++singles[j];
        }
    }
    for (int i = 0; i < N; ++i)
      if (live & bit(i))
        reserve(i);
  }
  void contract(int i, int j) {
    b[i] += b[j] + 5;
    singles[i] += singles[j];
    remove(i, j);
    for (int v = 0; v < N; ++v)
      if (adj[j] & bit(v)) {
        remove(j, v);
        if (adj[i] & bit(v)) {
          remove(i, v);
          --b[i];
          --b[v];
        } else {
          adj[i] |= bit(v);
          adj[v] |= bit(i);
        }
      }
    live ^= bit(j);
  }
  void open(Bits eligible, int rounds) {
    reduce(eligible);
    require(eligible != 0 && rounds <= 22, "invalid open state");
    string k = key(eligible);
    if (openSeen.count(k))
      return;
    int code = readByte();
    if (code == 255) {
      branch(eligible, rounds);
    } else {
      int i = code / 10, j = code % 10;
      require(i < N && j < i && (eligible & bit(i)) && (eligible & bit(j)),
              "invalid target");
      ++pairsChosen;
      contract(i, j);
      fixed();
    }
    openSeen.insert(k);
  }
};

int main(int argc, char **argv) {
  if (argc != 2 || !(file = fopen(argv[1], "rb")))
    return 2;
  try {
    Board{}.open(all, 0);
    require(fgetc(file) == EOF && !ferror(file),
            "trailing data or read failure");
    cout << "Verified " << bytes << " bytes, " << replies << " blue replies\n"
         << "open " << openSeen.size() << " fixed " << fixedSeen.size()
         << " Hall " << hall << " cycle " << cycle << '\n'
         << "pairs " << pairsChosen << " dropped " << dropped << '\n';
  } catch (const exception &e) {
    cerr << "rejected at byte " << bytes << ": " << e.what() << '\n';
    return 1;
  }
  fclose(file);
  return 0;
}

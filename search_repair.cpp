// Exploratory search on P10 after any supplied history of whole rounds.
// The proof in repair.md and the check in repair.py do not use this code.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
using namespace std;

using Mask = uint32_t;
int edge[27], d[10] = {2}, need[10], total;
Mask incident[10], firstEdge[13], secondEdge[13];
uint64_t attempts;
int countBits(Mask x) { return __builtin_popcount(x); }
int label(Mask x) { return edge[__builtin_ctz(x)]; }

// Can Alice win on some split? The singleton is red.
bool red(int at, Mask chosen) {
  if (at == total) {
    int high = -100, low = 100;
    for (int i = 0; i < 10; ++i) {
      int finalScore = d[i] + 2 * countBits(chosen & incident[i]) -
                       countBits(incident[i]);
      if (finalScore < -1) return false;  // The reservations ensure high <= 3.
      high = max(high, finalScore);
      low = min(low, finalScore);
    }
    return high + low > 0;
  }
  return red(at + 1, chosen | secondEdge[at]) ||
         red(at + 1, chosen | firstEdge[at]);
}

// Reserve the required pairs per center, then pair spare edges freely.
// Within each batch of pairs the smaller edge indices strictly increase.
// A pairing may have multiple choices of which pairs count as reservations.
bool search(int at, Mask free, int center = 0, int lower = 0) {
  for (int i = center; i < 10; ++i)
    if (2 * need[i] > countBits(free & incident[i])) return false;
  if (at == total) {
    ++attempts;
    if (red(0, free)) return false;
    for (int i = 0; i < total; ++i)
      cout << '(' << label(firstEdge[i]) << ',' << label(secondEdge[i]) << ") ";
    cout << "singleton " << label(free) << '\n';
    return true;
  }
  if (center < 10 && need[center] == 0) return search(at, free, center + 1);
  Mask pool = free & (~Mask(0) << lower);
  if (center < 10) {
    pool &= incident[center];
    --need[center];
  }
  for (Mask p = pool; p; p &= p - 1) {
    Mask a = p & -p;
    for (Mask q = p - a; q; q &= q - 1) {
      Mask b = q & -q;
      firstEdge[at] = a;
      secondEdge[at] = b;
      if (search(at + 1, free ^ a ^ b, center, __builtin_ctz(a) + 1)) return true;
    }
  }
  if (center < 10) ++need[center];
  return false;
}

int main(int argc, char **argv) {
  if (argc != 2) return 2;
  string moves = argv[1];
  if (moves.size() % 4 || moves.size() < 36 || moves.size() > 88) return 2;
  bool used[100] = {};
  int sign = 1;
  for (size_t t = 0; t < moves.size(); t += 2) {
    int i = moves[t] - '0', j = moves[t + 1] - '0';
    if (i > 9 || j < 0 || j >= i || used[10 * i + j]) return 2;
    used[10 * i + j] = true;
    d[i] += sign;
    d[j] += sign;
    sign = -sign;
  }
  int m = 0;
  for (int i = 1; i < 10; ++i)
    for (int j = 0; j < i; ++j)
      if (!used[10 * i + j]) {
        incident[i] |= 1u << m;
        incident[j] |= 1u << m;
        edge[m++] = 10 * i + j;
      }
  total = m / 2;
  int sum = 0;
  for (int i = 0; i < 10; ++i) {
    need[i] = max(0, (d[i] + countBits(incident[i]) - 3) / 2);
    sum += need[i];
  }
  if (sum > total || !search(0, (1u << m) - 1)) cout << "No repair found\n";
  cout << "Candidate assignments tried " << attempts << '\n';
}

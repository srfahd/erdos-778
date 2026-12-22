// Verify the three concatenated groups of the fourth-round certificate.
#define main star_cases_main
#include "star_cases.cpp"
#undef main
#include <unordered_set>

using Key = __uint128_t;
struct HashKey {
  size_t operator()(Key v) const { return hashkey(v >> 64, ll(v)); }
};

std::unordered_set<Key, HashKey> checked;
ll replies = 0, states = 0, leaves = 0;
bool walk(Q p, int depth) {
  ll a, b;
  p.key2(a, b, depth);
  Key k = (Key(a) << 64) | b;
  if (checked.count(k))
    return true;
  ++states;
  int tag = getchar();
  if (tag == 0) {
    // All-red upper bound, or fixed single or joint demands.
    ++leaves;
    int high = -100, low = 100;
    for (int i = 0; i < 9; ++i) {
      int upper = 4 + 2 * p.D[i];
      high = max(high, upper);
      low = min(low, upper);
    }
    if (high + low > 0 && !p.goal(4) && !p.goal(2))
      return false;
  } else if (tag == 1 || tag == 2) {
    if (tag == 2) {
      // Relabel to a previously found ordering of isomorphic vertices.
      Q old = p;
      int order[9];
      unsigned used = 0;
      for (int &i : order) {
        i = getchar();
        if (i < 0 || i >= 9 || (used >> i & 1))
          return false;
        used |= 1u << i;
      }
      for (int i = 0; i < 9; ++i) {
        p.D[i] = old.D[order[i]];
        p.g[i] = 0;
        for (int j = 0; j < 9; ++j)
          if (old.g[order[i]] >> order[j] & 1)
            p.g[i] |= 1u << j;
      }
    }
    int count = 0;
    for (int i = 1; i < 9; ++i)
      for (int j = 0; j < i; ++j)
        if (p.g[i] >> j & 1) {
          Q child = p;
          child.move(i, j, 0);
          int byte = getchar();
          if (byte < 0 || byte >= 81 || !(child.g[byte / 9] >> (byte % 9) & 1))
            return false;
          child.move(byte / 9, byte % 9, 1);
          ++count;
          ++replies;
          if (!walk(child, depth + 1))
            return false;
        }
    if (!count)
      return false;
  } else
    return false;
  checked.insert(k);
  return true;
}

bool common4() {
  // 0 is the center, 1..4 have +1, 5 and 6 have -1, 7 and 8 have
  // free spokes. Both uv and vy have been charged as red.
  Q h;
  h.act = h.mask = 511;
  int d[] = {2, 1, 1, 1, 1, -1, -1, 0, 0};
  for (int i = 0; i < 9; ++i) {
    h.g[i] = i == 0 ? 384u : (i <= 6 ? 510u : 511u) ^ (1u << i);
    h.D[i] = (pc(h.g[i]) + d[i] - 4) / 2;
  }
  // AA, AB, mC, CC, AC, BC, BB up to permutations in each class.
  int branch = 0;
  for (auto line : {"2151", "6285", "8070", "8765", "7165", "7586", "6587"}) {
    if (branch == 1 || branch == 3)
      checked.clear();
    ++branch;
    Q p = h;
    for (int k = 0; k < 2; ++k) {
      int i = line[2 * k] - '0', j = line[2 * k + 1] - '0';
      if (!(p.g[i] >> j & 1))
        return false;
      p.move(i, j, k);
    }
    if (!walk(p, 1))
      return false;
  }
  return getchar() == EOF && !ferror(stdin);
}

int main() {
  if (!common4())
    return 1;
  printf("Fourth round OK. States %llu, replies %llu, stops %llu.\n",
         states, replies, leaves);
  return 0;
}

// An adversarial strategy after Bob takes two clean negatives.
// Bit i represents the link from u (first byte) or v (second) to leaf 1+i%8.
#define MAX_FIXED_STATES 1500000
#define main parent_main
#include "replay15.cpp"
#undef main

struct Candidate {
  int i, j, weight;
  bool operator<(const Candidate &other) const { return weight > other.weight; }
};

// Alice is the player defending lower bounds in the fixed recursion.
bool target(Board b, int t) {
  Board cap = b;
  int margin = 0;
  for (int i = 0; i < 9; i++) {
    cap.s[i] += t - 2;
    if (cap.s[i] < 0)
      return false;
    margin = max(margin, b.s[i]);
  }
  if (margin < t - 1)
    return false;
  for (int i = 0; i < 9; i++)
    if (b.s[i] >= t - 1) {
      if (b.s[i] >= t) {
        Board h = cap;
        h.s[i] = b.s[i] - t;
        if (h.fixed())
          return true;
      }
      for (int j = 0; j < 9; j++)
        if (i != j) {
          int d = b.s[i] + b.s[j] - (2 * t - 2);
          if (d < 0)
            continue;
          Board h = cap;
          if (h.freeMove(i, j)) {
            h.flip(i, j);
            d -= 2;
          }
          if (d < 0)
            continue;
          h.s[i] = d;
          for (int k = 0; k < 9; k++)
            if ((h.a[j] >> k) & 1)
              h.flip(i, k);
          h.forget(j);
          if (h.fixed())
            return true;
        }
    }
  return false;
}

bool finish(const Board &b, int low, int depth) {
  Candidate moves[36];
  int n = 0;
  for (int i = 1; i < 9; i++)
    for (int j = 0; j < i; j++)
      if (b.freeMove(i, j)) {
        moves[n++] = {i, j, b.s[i] + b.s[j]};
        Board q = b;
        q.play(i, j, 1);
        if ((low <= 2 && target(q, 4)) || target(q, 6))
          return true;
      }
  if (!depth)
    return false;
  sort(moves, moves + n);
  for (int j = 0; j < n; j++) {
    Board q = b;
    q.play(moves[j].i, moves[j].j, 1);
    bool wins = true;
    for (int k = 0; k < n && wins; k++)
      if (k != j) {
        Board p = q;
        p.play(moves[k].i, moves[k].j, -1);
        wins = finish(p, low, depth - 1);
      }
    if (wins && n > 1)
      return true;
  }
  return false;
}

Board start(9);
unordered_map<unsigned, bool> vis;
int tests, depth;
bool leaf(unsigned R) {
  // Eight reds and eight blues are now assigned. The two outside scores
  // are -2 plus and minus twice bal.
  int bal = countBits(R & 255u) - 4;
  if (abs(bal) > 1)
    return false;
  Board b = start;
  for (int i = 1; i <= 8; i++)
    b.s[i] += 2 * (int((R >> (i - 1)) & 1) + int((R >> (i + 7)) & 1) - 1);
  ++tests;
  return finish(b, 2 + 2 * abs(bal), depth);
}

bool visit(unsigned R, unsigned B) {
  unsigned F = 65535u ^ R ^ B, index = R | (B << 16);
  auto it = vis.find(index);
  if (it != vis.end())
    return it->second;
  if (!F)
    return vis[index] = leaf(R);
  bool red = countBits(R) == countBits(B);
  for (unsigned T = F; T; T &= T - 1) {
    unsigned f = T & -T;
    bool ok = red ? visit(R | f, B) : visit(R, B | f);
    if (ok == red)
      return vis[index] = ok;
  }
  return vis[index] = !red;
}

int main() {
  for (int v : {213, 215, 256, 313, 314, 317, 334, 337, 378}) {
    int k = v / 100, a = v / 10 % 10, t = v % 10;
    Board b(9);
    for (int j = 0; j < 9; ++j)
      b.a[j] = 511u ^ (1u << j);
    for (int j = 1; j <= 2 * k; j++)
      b.play(0, j, j <= k ? 1 : -1);
    b.s[0] += 2;
    b.play(1, 2, 1);
    b.play(a, t, 1);
    start = b;
    vis.clear();
    tests = 0;
    depth = v == 378 ? 2 : (v == 317 || v == 256);
    solved.clear();
    fixedResponses = 0;
    assert(visit(0, 0));
    printf("%d verified states %zu core starts %d fixed replies %lld\n", v,
           vis.size(), tests, fixedResponses);
    fflush(stdout);
  }
}

// Adapt rowlimit.cpp to handle one unplayed link, encoded as a single.
// Alice defends the lower bounds, so all signs are reversed in fixed().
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
  Candidate moves[45];
  int n = 0;
  for (int i = 0; i < 9; i++)
    for (int j = 0; j <= i; j++)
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


int main() {
  for (int code : {313, 215}) {
    int stats[4] = {};
    for (int q = 0; q < 9; q++) {
      Board x(9);
      int k = code / 100;
      for (int i = 0; i < 9; i++)
        x.a[i] = 511u ^ (1u << i);
      x.s[0] = 2;
      for (int j = 1; j <= 2 * k; j++)
        x.play(0, j, j <= k ? 1 : -1);
      x.play(1, 2, 1);
      x.play(code / 10 % 10, code % 10, 1);
      if (q)
        x.s[q]++;
      for (int i = 0; i < 9; i++)
        assert(x.single(i) == (i == q && q > 0));
      auto check = [&](Board y) {
        for (int d = 0; d < 4; d++) {
          if (finish(y, 2, d)) {
            stats[d]++;
            return;
          }
        }
        assert(false);
      };
      if (!q) {
        check(x);
      } else {
        for (int i = 1; i < 9; i++)
          for (int j = 0; j < i; j++)
            if (x.freeMove(i, j)) {
              Board y = x;
              y.play(i, j, -1);
              check(y);
            }
      }
    }
    int total = 0;
    for (int n : stats)
      total += n;
    assert(total == 1 + 8 * (34 - 2 * (code / 100)));
    printf("%d verified, counts %d %d %d %d fixed replies %lld\n", code,
           stats[0], stats[1], stats[2], stats[3], fixedResponses);
    solved.clear();
    fixedResponses = 0;
  }
}

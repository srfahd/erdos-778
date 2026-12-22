// Direct score and demand checks. The search proposes replies only.
#define AUDIT_BOARD_ONLY
#include "audit_cases.cpp"
#include "deep15.cpp"

Deep candidate(const Board &b) {
  Deep q;
  static_cast<Q &>(q) = b.proposal();
  for (int i = 0; i < W; ++i)
    assert(!q.st[i]);
  return q;
}

void replay(const Board &b) {
  Code h = b.key();
  if (checked.count(h))
    return;
  int lo = 100, hi = -100;
  for (int i = 0; i < W; ++i) {
    int upper = b.s[i] + pop(b.g[i]);
    lo = min(lo, upper);
    hi = max(hi, upper);
  }
  if (lo + hi <= 0) {
    emit15(255);
    checked.insert(h);
    return;
  }
  Deep q = candidate(b);
  if (q.goal(4) || q.goal(2)) {
    assert(b.witness(4) || b.witness(2));
    checked.insert(h);
    return;
  }
  emit15(254);
  int n = 0;
  for (int i = 1; i < W; ++i)
    for (int j = 0; j < i; ++j)
      if (b.g[i] >> j & 1) {
        ++n;
        Board u = b;
        u.take(i, j, 1);
        Move blue[36];
        int p = candidate(u).gen(blue, true);
        bool ok = false;
        for (int step = 0; step < 2 && !ok; ++step)
          for (int k = 0; k < p && !ok; ++k) {
            Board v = u;
            v.take(blue[k].i, blue[k].j, -1);
            if (!candidate(v).solve(step == 0))
              continue;
            emit15(10 * blue[k].i + blue[k].j);
            replay(v);
            ++openReplies;
            ok = true;
          }
        assert(ok);
      }
  assert(n);
  checked.insert(h);
}

#ifndef PRELOAD9
int main() {
  for (Case r : deepCases) {
    Board b = opening(r);
    Deep h = startDeep(r);
    for (int i = 0; i < W; ++i) {
      assert(!b.single(i) && h.g[i] == b.g[i]);
      assert(4 - h.slack(i) == b.s[i]);
    }
    replay(b);
    printf("k%d %s %s drop %s OK. States %zu replies %llu targets %llu "
           "fixed %zu replies %llu\n", r.k, r.red, r.blue, r.drop,
           checked.size(), openReplies, targets, memo.size(), fixedReplies);
    fflush(stdout);
  }
}
#endif

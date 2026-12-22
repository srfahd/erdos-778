// Second reader for T. Uses incidence vectors, margins, exact matching,
// and explicit replies for deficiency one from audit_joint.cpp.
#define main unused_joint_audit
#include "audit_joint.cpp"
#undef main
#include <string>

long long singleTargets, reservedPairs, beforeTarget;

void audit(Position p, int left) {
  C(left >= 0 && p.active == 1023 && p.allowed == 1023);
  p.project(p.active);
  Graph g(p);
  K key = g.key(p);
  if (seen.count(key))
    return;
  ++op;
  int action = byte_in();
  if (action == 255) {
    C(left > 0 && p.n > 0);
    for (int l = 0; l < p.n; ++l) {
      Position q = p;
      q.claim(p.move[l], -1);
      q.claim(decode(byte_in()), 1);
      ++beforeTarget;
      audit(q, left - 1);
    }
  } else {
    C(action < 200);
    p.allowed = 0;
    int a = action / 10 % 10, b = action % 10;
    if (a == b) {
      C(action < 100);
      p.margin[a] -= 6;
      ++singleTargets;
    } else {
      ++me;
      p.margin[a] += p.margin[b] - 10;
      if (action >= 100) {
        ++reservedPairs;
        int k = byte_in();
        C(k < 10 && k != a && k != b);
        int target = (1 << a) | (1 << b);
        p.claim(target, 0);
        int cross = g.nb[k] & target;
        C(cross);
        p.claim((1 << k) | (1 << low(cross)), 0);
        // The split pair increases the sum of red scores by at
        // most one and individually costs k at most one as well.
        --p.margin[a];
        --p.margin[k];
      }
      p.project(p.active ^ (1 << b), a, b);
    }
    fixedPlay(p);
  }
  C(seen.insert(key).second);
}

int main(int argc, char **argv) {
  C(argc >= 5 && argc % 2 == 1);
  stream = fopen(argv[1], "rb");
  C(stream);
  Position p;
  p.margin[1] = 1;
  for (int m = 8; m < 1024; ++m)
    if (count(m) == 2)
      p.move[p.n++] = m;
  C(p.n == 42);
  for (int i = 3; i < argc; ++i) {
    string s = argv[i];
    C(s.size() == 2 && s.find_first_not_of("0123456789") == string::npos &&
      s[0] != s[1]);
    p.claim((1 << (s[0] - '0')) | (1 << (s[1] - '0')), i % 2 ? -1 : 1);
  }
  int limit = stoi(argv[2]);
  C(0 <= limit && limit <= 21);
  audit(p, limit);
  C(getc(stream) == EOF && !ferror(stream));
  fclose(stream);
  printf("%lld bytes, %lld open, %lld fixed, %lld open replies, %lld fixed "
         "replies, "
         "%lld single targets, %lld joint targets, %lld reserved pairs\n",
         at, op, fi, beforeTarget, re, singleTargets, me, reservedPairs);
  printf("%zu independent d1 positions, %lld replies for %lld red moves\n",
         one.size(), picked, options);
}

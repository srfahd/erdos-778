// Check a list of first-round prefixes at one fixed deadline.
// Usage, for example: ./lowerT 9 23 03 04 24 34
#define TRIANGLE_PREFIX
#include "delay16.cpp"
int main(int argc, char **argv) {
  assert(argc >= 4);
  limit = stoi(argv[1]);
  assert(limit >= 1 && limit <= 21);
  for (int l = 3; l < argc; l++) {
    G h;
    Tree x;
    for (int i = 0; i < 10; i++) {
      h.g[i] = i < 3 ? 1016 : 1023 ^ (1u << i);
      x.score[i] = (i < 2 ? 2 : 0);
      for (int j = 0; j < i; j++)
        x.free[i][j] = x.free[j][i] = i >= 3;
    }
    for (int k : {2, l}) {
      string s = argv[k];
      assert(s.size() == 2 &&
             s.find_first_not_of("0123456789") == string::npos);
      int a = s[0] - '0', b = s[1] - '0', sign = k == 2 ? 1 : -1;
      assert(x.free[a][b] && (h.g[a] >> b & 1));
      h.play(a, b, sign);
      x.free[a][b] = x.free[b][a] = false;
      x.score[a] += sign;
      x.score[b] += sign;
    }
    if (h.solve(1)) {
      fprintf(stderr, "No lower bound certified for %s %s at round %d\n",
              argv[2], argv[l], limit);
      return 1;
    }
    x.check(1);
#ifndef PACKED16
    size_t visits = seen.size();
#endif
    printf("%s %s excluded through %d, cumulative %zu states and %llu blue "
           "edges, %llu early breaches\n",
           argv[2], argv[l], limit, visits, blue, breaches);
    fflush(stdout);
  }
}

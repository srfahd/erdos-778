#define REUSE_STAGE_TWO
#include "two215.cpp"
#include <sstream>
int main() {
  const string a = "151668364613";
  int direct = 0, tests = 0;
  auto check = [&](string s, string exceptions) {
    Board b = from17(a + s);
    string skipped;
    for (int u = 0; u < 11; u++)
      for (int v = u + 1; v < 11; v++)
        if (b.freeMove(u, v)) {
          string edge = string(1, "0123456789A"[u]) + "0123456789A"[v];
          Board x = b;
          x.play(u, v, 1);
          if (exceptions.find(edge + " ") != string::npos) {
            skipped += edge + " ";
            continue;
          }
          bool ok = false;
          for (int j = 0; j < 11 && !ok; j++)
            for (int i = 0; i < j && !ok; i++)
              if (x.freeMove(i, j)) {
                Board y = x;
                y.play(i, j, -1);
                ok = goal(y, 4);
              }
          assert(ok);
          direct++;
        }
    assert(skipped == exceptions);
  };
  check("", "23 34 35 37 38 39 3A ");
  check("3967", "26 69 6A ");
  for (string h : {"2326 2306", "3425 2503", "3526 35", "3708 0637", "3808 38",
                   "39672625 25", "39676919 39", "39676A19 39"}) {
    istringstream str(h);
    string path, p;
    str >> path >> p;
    Board b = from17(a + path);
    string labels = "0123456789A";
    for (int i = 0; i < int(p.size()); i += 2) {
      int u = labels.find(p[i]), v = labels.find(p[i + 1]);
      assert(0 <= u && u < v && v < b.n);
      b = project(b, u, v);
      labels.erase(v, 1);
      labels.erase(u, 1);
    }
    int moves = 0;
    for (int u = 0; u < b.n; u++)
      for (int v = u; v < b.n; v++)
        moves += b.freeMove(u, v);
    assert(moves % 2 == 0);
    assert(replay17(b));
    tests++;
    printf("%s %d entries %zu calls %lld fixed replies %lld\n", h.c_str(),
           moves, seen.size(), trials, fixedResponses);
    fflush(stdout);
  }
  printf("%d direct %d withdrawals\n", direct, tests);
}

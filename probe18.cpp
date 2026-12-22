// Exploratory first-reply search on W10 or D10. No proof export.
#include <vector>
#define main original_joint_main
#include "make_joint.cpp"
#undef main

Q initial() {
  Q x;
  x.act = x.mask = 1023;
  for (int i = 0; i < W; ++i) {
    x.g[i] = x.act ^ (1u << i);
    x.D[i] = 3;
  }
  return x;
}

int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  string mode = argv[1];
  Q x = initial();
  if (mode == "D") {
    x.move(1, 2, 0);
    x.D[0]++;
  } else if (mode == "W") {
    x.move(0, 1, 0);
    x.move(0, 2, 0);
  } else
    return 2;
  for (int e :
       (mode == "D" ? vector<int>{1, 3, 13, 34} : vector<int>{3, 12, 13, 34})) {
    Q h = x;
    h.move(e / 10, e % 10, 0);
    printf("%s %02d ", mode.c_str(), e);
    fflush(stdout);
    bool ok = false;
    for (int i = 0; i < 10 && !ok; i++)
      for (int j = 0; j < i; j++)
        if (h.g[i] >> j & 1) {
          Q y = h;
          y.move(i, j, 1);
          if (y.solve<2>()) {
            printf("blue %d%d", j, i);
            ok = true;
            break;
          }
        }
    if (!ok)
      printf("?");
    printf(" %.1f\n", double(clock()) / 1e6);
    fflush(stdout);
  }
  return 0;
}

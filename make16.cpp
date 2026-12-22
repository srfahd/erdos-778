// Generate ten-vertex subgame proofs for the two-round opening of P12.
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
  if (argc != 3 || !(out = fopen(argv[2], "wb")))
    return 2;
  string mode = argv[1];
  if (mode == "U") {
    C h = initial();
    for (int e : {1, 2, 12, 3, 14})
      h.move(e / 10, e % 10, 0);
    emitc(h);
  } else if (mode == "C") {
    for (auto s : {"010212", "010213", "030412", "010203"}) {
      C h = initial();
      for (int i = 0; i < 6; i += 2)
        h.move(s[i] - '0', s[i + 1] - '0', 0);
      emitc(h);
    }
  } else {
    Q x = initial();
    if (mode == "Q")
      x.move(0, 1, 0);
    else if (mode == "S") {
      x.move(0, 8, 0);
      x.move(0, 9, 0);
      x.move(0, 1, 1);
    } else
      return 2;
    Q test = x;
    if (!test.solve<2>())
      return 1;
    emitq(x, 0);
  }
  if (fclose(out))
    return 2;
  printf("%s bytes %llu open %zu fixed %zu\n", argv[1], nbytes, qproved.size(),
         cproved.size());
  return 0;
}

// Alternate verifier: uses the project's matching/explicit d=1 audit,
// with the roots reconstructed directly from the signed moves.
#define main parent_main
#include "audit_joint.cpp"
#undef main
#include <string>
Position root() {
  Position p;
  p.margin[0] = 3;
  for (int x = 1; x < 1024; ++x)
    if (count(x) == 2)
      p.move[p.n++] = x;
  return p;
}
int main(int argc, char **argv) {
  C(argc == 3);
  stream = fopen(argv[2], "rb");
  C(stream);
  string mode = argv[1];
  seen.reserve(1200000);
  if (mode == "Q" || mode == "S") {
    Position p = root();
    if (mode == "Q")
      p.claim(3, -1);
    else {
      p.claim(257, -1);
      p.claim(513, -1);
      p.claim(3, 1);
    }
    openPlay(p);
  } else if (mode == "U") {
    Position p = root();
    p.allowed = 0;
    for (int mask : {3, 5, 6, 9, 18})
      p.claim(mask, -1);
    fixedPlay(p);
  } else {
    C(mode == "C");
    for (auto s : {"010212", "010213", "030412", "010203"}) {
      Position p = root();
      p.allowed = 0;
      for (int k = 0; k < 6; k += 2)
        p.claim((1 << (s[k] - '0')) | (1 << (s[k + 1] - '0')), -1);
      fixedPlay(p);
      printf("C %s cumulative bytes %lld fixed %lld\n", s, at, fi);
      fflush(stdout);
    }
  }
  C(getc(stream) == EOF && !ferror(stream));
  fclose(stream);
  printf("%s %lld bytes %lld open %lld fixed %zu d1 %lld d1 replies including "
         "%lld singles\n",
         argv[1], at, op, fi, one.size(), picked, singlesProof);
}

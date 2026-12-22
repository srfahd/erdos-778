// Build proofs for three specific choices of the first reply in P10.
// Alternatively compile with -DREAD12 to replay them.
#ifdef READ12
#define main old_reader
#include "replay_joint.cpp"
#undef main
#else
#define main old_generator
#include "make_joint.cpp"
#undef main
#endif
int main(int argc, char **argv) {
  if (argc != 3)
    return 2;
  string mode = argv[1];
  if (mode != "spoke" && mode != "near" && mode != "far")
    return 2;
  int i = mode == "spoke" ? 0 : 1;
  int j = i + 1;
  int k = mode == "spoke" ? 2 : mode == "near" ? 1 : 3;
#ifdef READ12
  if (!(file = fopen(argv[2], "rb")))
    return 2;
  Board b;
  b.take(j, i, false);
  b.take(k, 0, true);
  b.open(all, 1);
  require(fgetc(file) == EOF && !ferror(file), "extra or unreadable data");
  fclose(file);
  cout << "Verified " << mode << " bytes " << bytes << " open " << openSeen.size()
       << " fixed " << fixedSeen.size() << " replies " << replies << endl;
#else
  Q x;
  x.act = x.mask = (1u << W) - 1;
  for (int v = 0; v < W; ++v) {
    x.g[v] = x.act ^ (1u << v);
    x.D[v] = 3 + (v == 0);
  }
  x.move(j, i, 0);
  x.move(k, 0, 1);
  Q test = x;
  if (!test.solve<2>())
    return 1;
  if (!(out = fopen(argv[2], "wb")))
    return 2;
  emitq(x, 0);
  if (fclose(out))
    return 2;
  printf("%s bytes %llu, open %zu, fixed %zu\n", argv[1], nbytes, qproved.size(),
         cproved.size());
#endif
  return 0;
}

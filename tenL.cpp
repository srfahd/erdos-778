// The two programs share only the problem statement.
#ifdef BUILD_TEN_L
#define RED_GENERATOR
#include "makeT.cpp"
int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  rounds = 3;
  maxCalls = 50000;
  T h;
  h.act = h.mask = 1023;
  for (int i = 0; i < 10; i++)
    h.g[i] = 1023 ^ (1u << i);
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < i; j++)
      h.move(i, j, 0);
  h.move(0, 4, 0);
  for (int i = 0; i < 10; i++)
    h.D[i] = (pc(h.g[i]) + (i >= 1 && i <= 4) - 3) / 2;
  h.move(0, 5, 1);
  if (!h.solve())
    return 1;
  out = fopen(argv[1], "wb");
  if (!out)
    return 2;
  h.writeTree(h, nullptr);
  return fclose(out) != 0;
}
#else
#define REPLAY_T_LIBRARY
#include "replayT.cpp"
int main(int argc, char **argv) {
  if (argc != 2 || !(file = fopen(argv[1], "rb")))
    return 2;
  try {
    deadline = 3;
    Board h;
    for (auto e : {10, 20, 21, 30, 31, 32, 40, 50})
      h.remove(e / 10, e % 10);
    const int score[N] = {-1, 1, 1, 1, 1, -1, 0, 0, 0, 0};
    for (int i = 0; i < N; i++) {
      int q = h.degree(i) + score[i] - 3;
      require(q % 2 == 0, "parity");
      h.b[i] = q / 2;
    }
    verify(h, 0);
    require(fgetc(file) == EOF && !ferror(file),
            "trailing bytes or read error");
    cout << "Verified " << bytes << " bytes, open " << openSeen.size()
         << ", fixed " << fixedSeen.size() << ", red cases before commitment "
         << redCases << ", fixed replies " << replies << ", Hall " << hall
         << ", cycle " << cycle << '\n'
         << "single targets " << one << ", joint targets " << joint
         << ", reservations " << reserved << ", latest " << latest << '\n';
    for (int i = 0; i <= latest; i++)
      cout << i << " open " << levels[i] << " singles " << singlesAt[i]
           << " pairs " << pairsAt[i] << '\n';
  } catch (const exception &e) {
    cerr << "rejected at byte " << bytes << ": " << e.what() << '\n';
    return 1;
  }
  return fclose(file) != 0;
}
#endif

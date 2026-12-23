// Check a ten-vertex signed board with Alice next and odd final scores.
// Usage: program tree depth [budget for search] scores (ten integers) holes
// (two digits each)
#ifdef BUILD_FINISH
#define RED_GENERATOR
#include "makeT.cpp"
#else
#define REPLAY_T_LIBRARY
#include "replayT.cpp"
#endif
#include <stdexcept>
#include <string>

int number(const string &x, int lo, int hi) {
  size_t p;
  int n = stoi(x, &p);
  if (p != x.size() || n < lo || n > hi)
    throw runtime_error("invalid number");
  return n;
}
int main(int argc, char **argv) {
  try {
    int a = 2;
    if (argc < 13)
      return 2;
    int depth = number(argv[a++], 0, 21);
#ifdef BUILD_FINISH
    if (argc < 14)
      return 2;
    rounds = depth;
    maxCalls = number(argv[a++], 1, 1000000000);
    T h;
    h.act = h.mask = 1023;
    for (int i = 0; i < 10; i++)
      h.g[i] = 1023 ^ (1u << i);
#else
    deadline = depth;
    Board h;
#endif
    int d[10];
    for (int &x : d)
      x = number(argv[a++], -11, 11);
    if (argc - a + 2 * depth >= 45)
      throw runtime_error("excessive depth");
    while (a < argc) {
      string e = argv[a++];
      if (e.size() != 2 || e[0] < '0' || e[1] > '9' || e[0] >= e[1])
        throw runtime_error("bad edge");
      int i = e[0] - '0', j = e[1] - '0';
#ifdef BUILD_FINISH
      if (!(h.g[i] >> j & 1))
        throw runtime_error("duplicate edge");
      h.move(i, j, 0);
#else
      require(h.has(i, j), "duplicate edge");
      h.remove(i, j);
#endif
    }
#ifdef BUILD_FINISH
    for (int i = 0; i < 10; i++) {
      int q = pc(h.g[i]) + d[i] - 3;
      if (q % 2 || q > 8 || q < -18)
        throw runtime_error("unsupported demand");
      h.D[i] = q / 2;
    }
    if (!h.solve())
      return 1;
    out = fopen(argv[1], "wb");
    if (!out)
      return 2;
    h.writeTree(h, nullptr);
    return fclose(out) != 0;
#else
    for (int i = 0; i < N; i++) {
      int q = h.degree(i) + d[i] - 3;
      require(q % 2 == 0, "parity");
      h.b[i] = q / 2;
      cout << h.b[i] << (i + 1 == N ? '\n' : ' ');
    }
    if (!(file = fopen(argv[1], "rb")))
      return 2;
    verify(h, 0);
    require(fgetc(file) == EOF && !ferror(file),
            "trailing bytes or read error");
    cout << "Verified " << bytes << " bytes, open " << openSeen.size()
         << ", fixed " << fixedSeen.size() << ", red cases before commitment "
         << redCases << ", fixed replies " << replies << ", Hall " << hall
         << ", cycle " << cycle << '\n'
         << "single targets " << one << ", joint targets " << joint
         << ", reservations " << reserved << ", latest " << latest << '\n';
    return fclose(file) != 0;
#endif
  } catch (const exception &e) {
    fprintf(stderr, "rejected: %s\n", e.what());
    return 1;
  }
}

// Verify a continuation of T after a prescribed even sequence of edges.
// Usage: replayT certificate additional-rounds 23 45 ...
#define main unused_joint_reader
#include "replay_joint.cpp"
#undef main
// An optional last argument, except=..., lists only first red moves
// after the prescribed prefix. No exception applies on a later turn.
static bool excepted[10][10];
#include <ctime>
int deadline, latest;
uint64_t one, joint, reserved, redCases;
uint64_t levels[22], singlesAt[22], pairsAt[22];

// Optionally list the first two additional rounds of accepted branches.
// Only use this output after full acceptance and a successful exit.
int pathT[4];
bool bookT = false;
void verify(Board h, int round) {
  require(round <= deadline, "commitment too late");
  string k = h.key(all);
  if (openSeen.count(k))
    return;
  ++levels[round];
  int x = readByte();
  if (x == 255) {
    require(round < deadline, "commitment required");
    uint64_t before = redCases;
    for (int i = 0; i < N; ++i)
      for (int j = 0; j < i; ++j)
        if (h.has(i, j)) {
          if (!round && excepted[i][j])
            continue;
          Board u = h;
          u.take(i, j, false);
          int c = readByte();
          u.take(c / 10, c % 10, true);
          ++redCases;
          if (bookT && round < 2) {
            pathT[2 * round] = 10 * j + i;
            pathT[2 * round + 1] = 10 * (c % 10) + c / 10;
          }
          verify(u, round + 1);
          if (bookT && round < 2) {
            cout << "BOOK";
            for (int j = 0; j < 2 * round + 2; ++j)
              cout << " " << pathT[j] / 10 << pathT[j] % 10;
            cout << '\n';
          }
        }
    require(redCases > before, "no legal red move");
  } else {
    latest = max(round, latest);
    require(x < 200, "invalid commitment");
    int i = x / 10 % 10, j = x % 10;
    if (i == j) {
      require(x < 100, "reserved single target");
      ++one;
      ++singlesAt[round];
      h.b[i] += 3;
    } else {
      ++joint;
      ++pairsAt[round];
      if (x >= 100) {
        ++reserved;
        int v = readByte();
        require(v < N && v != i && v != j && h.has(i, j),
                "invalid reservation");
        int a = h.has(i, v) ? i : j;
        require(h.has(a, v), "missing crossing");
        // Pair the internal move with a crossing before contraction.
        // Each split gives at least one joint blue incidence.
        h.remove(i, j);
        h.remove(a, v);
        --h.b[i];
      }
      h.contract(i, j);
    }
    h.fixed();
  }
  openSeen.insert(k);
}

#ifndef REPLAY_T_LIBRARY
int main(int argc, char **argv) {
  if (argc > 1 && string(argv[argc - 1]).find("except=") == 0) {
    string edges = string(argv[--argc]).substr(7);
    if (edges.empty() || edges.size() % 2 ||
        edges.find_first_not_of("0123456789") != string::npos)
      return 2;
    for (size_t n = 0; n < edges.size(); n += 2) {
      int a = edges[n] - '0', b = edges[n + 1] - '0';
      if (a >= b || excepted[b][a])
        return 2;
      excepted[b][a] = true;
    }
    fprintf(stderr, "Excluding ONLY at first red turn after prefix: %s\n",
            edges.c_str());
  }
  if (argc < 5 || argc % 2 == 0 || !(file = fopen(argv[1], "rb")))
    return 2;
  try {
    deadline = stoi(argv[2]);
    require(0 <= deadline && deadline <= 21, "bad deadline");
    Board h;
    h.remove(0, 1);
    h.remove(0, 2);
    h.remove(1, 2);
    for (int i = 0; i < N; ++i)
      h.b[i] = (h.degree(i) + (i <= 1 ? 2 : 0) - 3) / 2;
    for (int i = 3; i < argc; ++i) {
      string s = argv[i];
      require(s.size() == 2 &&
                  s.find_first_not_of("0123456789") == string::npos,
              "bad edge");
      int a = s[0] - '0', b = s[1] - '0';
      h.take(max(a, b), min(a, b), i % 2 == 0);
    }
    for (int i = 1; i < N; i++)
      for (int j = 0; j < i; j++)
        require(!excepted[i][j] || h.has(i, j), "exception not free");
    bookT = getenv("BOOK_T") != nullptr;
    verify(h, 0);
    require(fgetc(file) == EOF && !ferror(file),
            "trailing bytes or read error");
    cout << "Verified " << bytes << " bytes, open " << openSeen.size()
         << ", fixed " << fixedSeen.size() << ", red cases before commitment "
         << redCases << ", fixed replies " << replies << ", Hall " << hall
         << ", cycle " << cycle << '\n'
         << "single targets " << one << ", joint targets " << joint
         << ", reservations " << reserved << ", latest " << latest << ", time "
         << clock() / 1e6 << '\n';
    for (int i = 0; i <= latest; ++i)
      cout << i << " open " << levels[i] << " singles " << singlesAt[i]
           << " pairs " << pairsAt[i] << '\n';
  } catch (const exception &e) {
    cerr << "rejected at byte " << bytes << ": " << e.what() << '\n';
    return 1;
  }
  fclose(file);
}
#endif

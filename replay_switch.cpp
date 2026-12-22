// Check the proposed strategies for the histories emitted by profiles.py.
// No minimax, generator code, search ordering or hash-only comparisons.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_set>
using namespace std;

constexpr int n = 10;
int winner;
ifstream certificate;
unordered_set<string> proved;
size_t replies = 0, leaves = 0;

struct Position {
  int edge[10][10] = {};  // +1 red, -1 blue, 0 free

  void visit(bool red) {
    int score[10] = {}, degree[10] = {};
    int limit = -100, guarantee = -100;
    int actor = red ? 1 : -1;
    for (int i = 0; i < n; ++i) {
      score[i] = (i == 0) ? 2 : 0;
      for (int j = 0; j < n; ++j)
        if (i != j) {
          score[i] += edge[i][j];
          degree[i] += edge[i][j] == 0;
        }
      limit = max(limit, -winner * score[i] + degree[i]);
      int take = (degree[i] + int(actor == winner)) / 2;
      guarantee = max(guarantee, winner * score[i] + 2 * take - degree[i]);
    }
    // A red strategy requires strict inequality.
    if (guarantee >= limit + (winner == 1)) {
      ++leaves;
      return;
    }
    // Fix the certificate's order of labels. Any permutation is sound.
    int p[10];
    int64_t h[10], z[10];
    for (int i = 0; i < n; ++i)
      h[i] = 1 + 4099 * degree[i] + 257 * (score[i] + 16);
    for (int i = 0; i < n; ++i) {
      p[i] = i;
      z[i] = 177701 * h[i];
      for (int j = 0; j < n; ++j)
        if (i != j && edge[i][j] == 0) z[i] += h[j] * h[j];
    }
    sort(p, p + n,
         [&](int i, int j) { return z[i] != z[j] ? z[i] < z[j] : i < j; });
    string key(1, red ? 'R' : 'B');
    key += winner == 1 ? 'R' : 'B';
    for (int i = 0; i < n; ++i) {
      key += char(32 + score[p[i]]);
      for (int j = 0; j < i; ++j) key += edge[p[i]][p[j]] ? 'x' : '.';
    }
    if (proved.count(key)) return;
    if (actor != winner) {
      int count = 0;
      for (int i = 1; i < n; ++i)
        for (int j = 0; j < i; ++j)
          if (!edge[i][j]) {
            ++count;
            edge[i][j] = edge[j][i] = actor;
            visit(!red);
            edge[i][j] = edge[j][i] = 0;
          }
      if (!count) throw runtime_error("wrong winner at full board");
    } else {
      int c = certificate.get();
      if (c < 0 || c >= 10 * n) throw runtime_error("bad or missing byte");
      int i = c / 10, j = c % 10;
      if (j >= i || edge[i][j]) throw runtime_error("illegal move");
      ++replies;
      edge[i][j] = edge[j][i] = actor;
      visit(!red);
      edge[i][j] = edge[j][i] = 0;
    }
    proved.insert(key);
  }
};

int main(int argc, char** argv) {
  if (argc != 2 && !(argc == 3 && string(argv[2]) == "turn")) return 2;
  const int expected = argc == 2 ? 11737 : 20;
  certificate.open(argv[1], ios::binary);
  if (!certificate) return 2;
  int roots = 0;
  try {
    string side, history;
    while (cin >> side) {
      if (!(cin >> history) || history.size() % 2 || (side != "B" && side != "R"))
        throw runtime_error("invalid root");
      winner = side == "R" ? 1 : -1;
      Position initial;
      int turn = 1;
      for (size_t t = 0; t < history.size(); t += 2) {
        int i = history[t] - '0', j = history[t + 1] - '0';
        if (j < 0 || j >= i || i >= n || initial.edge[i][j])
          throw runtime_error("invalid history");
        initial.edge[i][j] = initial.edge[j][i] = turn;
        turn *= -1;
      }
      initial.visit(turn == 1);
      ++roots;
    }
    if (!cin.eof() || cin.bad() || roots != expected)
      throw runtime_error("missing or extra roots");
    if (certificate.get() != EOF || certificate.bad())
      throw runtime_error("trailing bytes or read error");
    cout << roots << " roots verified, non-leaves " << proved.size()
         << ", certified moves " << replies << ", leaves " << leaves << endl;
  } catch (const exception& e) {
    cerr << "rejected at root " << roots + 1 << ", move " << replies << ", "
         << e.what() << endl;
    return 1;
  }
}

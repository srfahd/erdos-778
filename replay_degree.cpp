// Check a proposed blue strategy using a signed adjacency matrix.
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

int n;
bool bonus;
ifstream certificate;
unordered_set<string> proved;
size_t replies = 0, leaves = 0;

struct Position {
  int edge[9][9] = {};  // +1 red, -1 blue, 0 free

  void visit(bool red) {
    int score[9] = {}, degree[9] = {};
    int redLimit = -100, blueGuarantee = -100;
    for (int i = 0; i < n; ++i) {
      score[i] = (bonus && i == 0) ? 2 : 0;
      for (int j = 0; j < n; ++j)
        if (i != j) {
          score[i] += edge[i][j];
          degree[i] += edge[i][j] == 0;
        }
      redLimit = max(redLimit, score[i] + degree[i]);
      int take = (degree[i] + int(!red)) / 2;
      blueGuarantee = max(blueGuarantee, -score[i] + 2 * take - degree[i]);
    }
    if (blueGuarantee >= redLimit) {
      ++leaves;
      return;
    }
    // Fix the certificate's order of labels. Any permutation is sound.
    int p[9];
    int64_t h[9], z[9];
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
    for (int i = 0; i < n; ++i) {
      key += char(32 + score[p[i]]);
      for (int j = 0; j < i; ++j) key += edge[p[i]][p[j]] ? 'x' : '.';
    }
    if (proved.count(key)) return;
    if (red) {
      int count = 0;
      for (int i = 1; i < n; ++i)
        for (int j = 0; j < i; ++j)
          if (!edge[i][j]) {
            ++count;
            edge[i][j] = edge[j][i] = 1;
            visit(false);
            edge[i][j] = edge[j][i] = 0;
          }
      if (!count) throw runtime_error("red wins at full board");
    } else {
      int c = certificate.get() - '!';
      if (c < 0 || c >= 9 * n) throw runtime_error("bad or missing byte");
      int i = c / 9, j = c % 9;
      if (j >= i || edge[i][j]) throw runtime_error("illegal blue move");
      ++replies;
      edge[i][j] = edge[j][i] = -1;
      visit(true);
      edge[i][j] = edge[j][i] = 0;
    }
    proved.insert(key);
  }
};

int main(int argc, char** argv) {
  if (argc != 3) return 2;
  string name = argv[1];
  if (name.size() != 2 || (name[0] != 'P' && name[0] != 'K')) return 2;
  bonus = name[0] == 'P';
  n = name[1] - '0';
  if (n < 4 || n > 9) return 2;
  certificate.open(argv[2], ios::binary);
  if (!certificate) return 2;
  try {
    Position initial;
    initial.visit(true);
    if (certificate.get() != EOF || certificate.bad())
      throw runtime_error("trailing bytes or read error");
    cout << name << " verified, non-leaves " << proved.size()
         << ", blue replies " << replies << ", leaves " << leaves << endl;
  } catch (const exception& e) {
    cerr << name << " rejected at reply " << replies << ", " << e.what()
         << endl;
    return 1;
  }
}

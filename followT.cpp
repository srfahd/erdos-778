// Read one three-round prefix at a time. Check the fallback demands.
// When the fourth red move misses the low vertex, try to win outright.
#define main unused_fixed_generator
#include "make_joint.cpp"
#undef main
#include <iostream>
#include <sstream>

int main() {
  string row;
  unsigned checked = 0;
  while (getline(cin, row)) {
    C h;
    h.act = 1023;
    for (int i = 0; i < W; ++i) {
      h.g[i] = i < 3 ? 1016 : 1023 ^ (1u << i);
      h.D[i] = i == 2 ? 2 : 3;
    }
    istringstream words(row);
    int t = 0;
    string edge;
    while (words >> edge) {
      if (edge.size() != 2 ||
          edge.find_first_not_of("0123456789") != string::npos)
        return 2;
      int i = edge[0] - '0', j = edge[1] - '0';
      if (!(h.g[i] >> j & 1))
        return 2;
      h.move(i, j, t++ % 2);
    }
    if (t != 6)
      return 2;
    int target = -1;
    for (int i = 0; i < W; ++i)
      if (h.slack(i) == 5)
        target = i;
    if (target < 0)
      return 2;

    unsigned wins = 0, moves = 0;
    EACH(i, h.act) EACH(j, h.g[i] & ((1u << i) - 1)) {
      ++moves;
      bool ok = false;
      if (int(i) != target && int(j) != target) {
        C x = h;
        x.move(i, j, 0);
        EACH(v, x.g[target]) {
          C y = x;
          y.move(target, v, 1);
          y.D[target] += 3;
          if (y.staticCheck() && y.win()) {
            ok = true;
            break;
          }
        }
      }
      if (ok)
        ++wins;
      else
        cerr << j << i << " ";
    }
    cerr << "remain after " << row << endl;
    // At the position before the fourth red move, there is also a
    // strategy for the weaker goal, used for all remaining choices.
    C cap = h;
    ++cap.D[2];
    if (moves != 36 || !cap.win())
      return 1;
    cout << row << " " << target << " " << wins << endl;
    ++checked;
  }
  return !cin.eof() || !checked;
}

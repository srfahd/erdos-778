// Check a ceiling of three (one at vertex 2) after each supplied even prefix in T.
// The turn alternation starts again with Alice at each of these positions.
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
      h.D[i] =
          3; // Raise the demand at 2 too, forcing its score to at most one.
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
    if (!t || t % 2 || !h.win()) {
      cerr << "Uncertified ceiling after " << row << endl;
      return 1;
    }
    cout << "Ceiling three, one at 2, after " << row << endl;
    ++checked;
  }
  return !cin.eof() || !checked;
}

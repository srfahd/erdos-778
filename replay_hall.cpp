// Verify an Alice strategy in the round-twelve pairing test for P10.
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <unordered_set>

using namespace std;
constexpr int n = 10;
FILE* strategy;
unordered_set<string> checked;
unsigned long long replies, caps, forced, last, deadline, stars;

[[noreturn]] void reject() {
  fprintf(stderr, "Rejected pairing certificate\n");
  exit(1);
}

struct Board {
  int score[n] = {2};
  bool used[n][n] = {};

  void play(int i, int j, int color) {
    if (i >= n || j < 0 || j >= i || used[i][j]) reject();
    used[i][j] = used[j][i] = true;
    score[i] += color;
    score[j] += color;
  }

  // All final scores must be at most k, and a nominated one at most -k.
  bool possible(int k, int target = -1) const {
    int slack[n];
    for (int i = 0; i < n; ++i) {
      slack[i] = (i == target ? -k : k) - score[i];
      if (slack[i] < 0) return false;
    }
    for (int i = 0; i < n; ++i) {
      int tight = 0;
      for (int j = 0; j < n; ++j)
        if (i != j && !used[i][j] && slack[j] == 0) ++tight;
      if (tight > slack[i]) return false;
    }
    return true;
  }

  string key() const {
    // The numbers only order labels. Reuse requires equality of all data.
    array<unsigned long long, n> h{}, z{};
    array<int, n> order{};
    for (int i = 0; i < n; ++i) {
      order[i] = i;
      int degree = 0;
      for (int j = 0; j < n; ++j) degree += i != j && !used[i][j];
      h[i] = 1 + 4099 * degree + 257 * (score[i] + 16);
    }
    for (int i = 0; i < n; ++i) {
      z[i] = 177701 * h[i];
      for (int j = 0; j < n; ++j)
        if (i != j && !used[i][j]) z[i] += h[j] * h[j];
    }
    stable_sort(order.begin(), order.end(), [&](int a, int b) {
      return z[a] < z[b];
    });
    string result;
    result.reserve(n + n * (n - 1) / 2);
    for (int i : order) result += char(score[i] + 16);
    for (int i = 0; i < n; ++i)
      for (int j = 0; j < i; ++j) result += char(used[order[i]][order[j]]);
    return result;
  }

  void check(int rounds) const {
    if (!possible(3)) {
      ++caps;
      return;
    }
    // A vertex whose all-red ceiling is below 3 must be the target.
    int v = -1;
    for (int i = 0; i < n; ++i) {
      int upper = score[i];
      for (int j = 0; j < n; ++j) upper += i != j && !used[i][j];
      if (upper < 3) {
        if (v >= 0 || upper < -3 || !possible(3, i)) {
          ++forced;
          return;
        }
        v = i;
      }
    }
    if (*min_element(score, score + n) >= -2) {
      for (int i = 0; i < n; ++i) {
        if (score[i] != 3) continue;
        int degree = 0, danger = 0;
        for (int j = 0; j < n; ++j) {
          if (j == i || used[i][j]) continue;
          ++degree;
          if (score[j] == -2) ++danger;
        }
        if (degree >= 2*(12 - rounds) && danger <= 1) {
          ++stars;
          return;
        }
      }
    }
    // Alice can hit every vertex at -2 with one edge if they are
    // at most two and adjacent when there are two.
    if (rounds == 11 && *min_element(score, score + n) >= -2) {
      int a = -1, b = -1, count = 0;
      for (int i = 0; i < n; ++i) {
        if (score[i] != -2) continue;
        ++count;
        b = a;
        a = i;
      }
      if (count < 2 || (count == 2 && !used[a][b])) {
        ++last;
        return;
      }
    }
    if (rounds == 12) {
      for (int i = 0; i < n; ++i)
        if ((v < 0 || v == i) && possible(3,i)) reject();
      ++deadline;
      return;
    }
    string k = key();
    if (checked.count(k)) return;
    int move = fgetc(strategy);
    if (move == EOF) reject();
    Board red = *this;
    red.play(move / 10, move % 10, 1);
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < i; ++j) {
        if (red.used[i][j]) continue;
        ++replies;
        Board next = red;
        next.play(i, j, -1);
        next.check(rounds + 1);
      }
    }
    checked.insert(k);
  }
};

int main(int argc, char** argv) {
  if (argc != 2 || !(strategy = fopen(argv[1], "rb"))) return 2;
  Board{}.check(0);
  if (fgetc(strategy) != EOF || ferror(strategy)) reject();
  fclose(strategy);
  printf("Checked %llu star leaves\n", stars);
  printf("Accepted %zu red choices, %llu blue replies, %llu cap leaves, "
         "%llu forced leaves, %llu one-round leaves, %llu deadline leaves\n",
         checked.size(), replies, caps, forced, last, deadline);
}

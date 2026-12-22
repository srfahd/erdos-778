// Verify an Alice strategy in the round-nine threshold test for P10.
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
unsigned long long replies, early, deadline, singletons;

[[noreturn]] void reject() {
  fprintf(stderr, "Rejected threshold certificate\n");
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
    // Every remaining round can lower a given score by at most one.
    if (rounds < 9 && *min_element(score, score + n) - (9 - rounds) > -5
        && !possible(3)) {
      ++early;
      return;
    }
    if (rounds == 9) {
      if (possible(1)) reject();
      for (int k = 3; k <= 9; k += 2) {
        if (!possible(k)) continue;
        int target = -1;
        for (int i = 0; i < n; ++i) {
          if (score[i] < -k) reject();
          if (score[i] == -k) {
            if (target >= 0) reject();
            target = i;
          }
        }
        // Every convex average except this point mass already exceeds -k.
        if (target >= 0) {
          ++singletons;
          if (possible(k, target)) reject();
        }
      }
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
  printf("Checked %llu exceptional point masses\n", singletons);
  printf("Accepted %zu red choices, %llu blue replies, %llu early leaves, "
         "%llu deadline leaves\n", checked.size(), replies, early, deadline);
}

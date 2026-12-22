// Check the triple-score certificate against all blue replies.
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
unsigned long long replies, failed_cap, triples;

[[noreturn]] void reject() {
  fprintf(stderr, "Rejected triple certificate\n");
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

  bool cap_fails() const {
    for (int i = 0; i < n; ++i) {
      if (score[i] > 3) return true;
      if (score[i] == 3)
        for (int j = 0; j < i; ++j)
          if (!used[i][j] && score[j] == 3) return true;
    }
    return false;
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
    if (cap_fails()) {
      ++failed_cap;
      return;
    }
    int threes = count(score, score + n, 3);
    int twos = count(score, score + n, 2);
    if (threes >= 2 && threes + twos >= 3) {
      ++triples;
      return;
    }
    if (rounds >= 22) reject();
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
  printf("Accepted %zu red choices, %llu blue replies, %llu cap failures, "
         "%llu triple leaves\n", checked.size(), replies, failed_cap, triples);
}

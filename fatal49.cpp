#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <sstream>
#include <string>

int label(char c) {
  assert(('0' <= c && c <= '9') || c == 'A');
  return c == 'A' ? 10 : c - '0';
}
bool close256(const Board &x) {
  Option replies[Board::maxMoves];
  int m = choices(x, replies, true);
  for (int j = 0; j < m; ++j) {
    Board y = x;
    y.play(replies[j].i, replies[j].j, -1);
    if (goal(y, 4))
      return true;
  }
  return false;
}
Board after256(string history) {
  Board b(11);
  for (int i = 0; i < 11; ++i)
    b.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 6; ++i)
    b.play(0, i, i <= 2 ? 1 : -1);
  b.s[0] = 2;
  b.play(1, 2, 1);
  b.play(9, 10, 1);
  b.play(5, 6, -1);
  assert(history.size() % 4 == 0);
  for (int i = 0; i < history.size(); i += 2)
    b.play(label(history[i]), label(history[i + 1]), i % 4 == 0 ? 1 : -1);
  return b;
}
#include <set>
using namespace std;

using Edges = set<string>;
string edge(int i, int j) {
  const string digits = "0123456789A";
  assert(i < j);
  return string(1, digits[i]) + digits[j];
}
Edges moves(const Board &b) {
  Edges out;
  for (int i = 0; i < 11; ++i)
    for (int j = i + 1; j < 11; ++j)
      if (b.freeMove(i, j))
        out.insert(edge(i, j));
  return out;
}
static constexpr int N = 11;
int rank49(const Board &b, int v, bool red) {
  int d = b.s[v], q = countBits(b.a[v]);
  int n = 0, r = 0, h = 0;
  for (int i = 0; i < N; i++)
    if (b.freeMove(i, v))
      n += b.s[i] <= -2, r += b.s[i] <= -1, h += b.s[i] >= 2;
  if (red) {
    if (d <= -3)
      return 50000 - 300 * d;
    if (d >= 3)
      return 10000 + d * 400 - 100 * n;
    if (d == -2)
      return 9500 + n * 200;
    if (d == -1)
      return (n >= 2 ? 8500 : 1400) + 100 * n;
    if (d >= 2)
      return 8200 - 80 * n + q;
    if (d == 0)
      return 800 + 900 * n + 30 * r;
    return 1200 - 10 * n;
  } else {
    if (d >= 5)
      return 60000;
    if (d <= -3)
      return 30000;
    if (d == -2)
      return 20000 + h * 50 + n * 500;
    if (d == -1)
      return 8000 + 3000 * n;
    if (d == 0)
      return 2000 + n * 2500;
    if (d >= 3)
      return 6000;
    return 600 * d + n * 300;
  }
}
int options49(const Board &b, Option *o, bool red) {
  int w[N], n = 0;
  for (int i = 0; i < N; i++)
    w[i] = rank49(b, i, red);
  for (int i = 0; i < N; i++)
    for (int j = 0; j < i; j++)
      if (b.freeMove(i, j))
        o[n++] = {w[i] + w[j], i, j};
  sort(o, o + n);
  return n;
}
long long visits;
static Key T[1 << 23];
long long queries;
bool floor2(const Board &b) {
  Board y = b;
  int q = 0, r = 0;
  for (int i = 0; i < N; i++) {
    y.s[i] += 2;
    if (y.s[i] < 0)
      return false;
    if (!y.s[i]) {
      if (y.a[i] & q)
        return false;
      q |= 1 << i;
    }
  }
  for (int i = 0; i < N; i++)
    if (y.s[i]) {
      int h = y.s[i] - countBits(y.a[i] & q);
      if (h < 0)
        return false;
      if (!h) {
        for (int a = y.a[i] & r; a; a &= a - 1)
          if (!(q & y.a[i] & y.a[__builtin_ctz(a)]))
            return false;
        r |= 1 << i;
      }
    }
  ++queries;
  return y.fixed();
}
bool redCommitment(const Board &b) {
  int top = -10, bottom = 20;
  for (int i = 0; i < N; i++) {
    top = max(top, b.s[i]);
    bottom = min(bottom, b.s[i]);
  }
  for (int t : {4, 6, 8, 10}) {
    if (top < t - 1)
      return false;
    if (bottom < 2 - t)
      continue;
    Board a = b;
    for (int j = 0; j < N; j++)
      a.s[j] += t - 2;
    for (int i = 0; i < N; i++) {
      if (b.s[i] >= t) {
        Board h = a;
        h.s[i] -= 2 * t - 2;
        if (h.fixed())
          return true;
      }
      if (top + b.s[i] < 2 * t - 2)
        continue;
      for (int j = 0; j < i; j++) {
        int slack = b.s[i] + b.s[j] - 2 * t + 2 - 2 * b.freeMove(i, j);
        if (slack < 0)
          continue;
        Board h = a;
        h.s[i] = slack;
        if (h.freeMove(i, j))
          h.flip(i, j);
        for (int u = 0; u < N; u++)
          if ((h.a[j] >> u) & 1)
            h.flip(i, u);
        h.forget(j);
        if (h.fixed())
          return true;
      }
    }
  }
  return false;
}
enum Status49 { unknown49, failure49, passed49 };

// Called with Bob next. Every successful return is a proof for Alice.
Status49 force49(const Board &b, bool quick = false) {
  ++visits;
  assert(!b.a[1] && b.s[1] == 4);
  auto k = b.key(true);
  auto &ref = T[Hash{}(k) >> 41];
  if (ref / 8 == k && (ref % 8 || quick))
    return Status49(ref % 8);
  if (ref / 8 != k) {
    int high = *max_element(b.s, b.s + N);
    int low = *min_element(b.s, b.s + N);
    // Optional blue rejection. This can only discard a candidate for Alice.
    if (low <= -2 && close256(b)) {
      ref = 8 * k + failure49;
      return failure49;
    }
    if (floor2(b) || (high >= 5 && redCommitment(b))) {
      ref = 8 * k + passed49;
      return passed49;
    }
    ref = 8 * k;
  }
  if (quick)
    return unknown49;
  Option z[60], a[60];
  int m = options49(b, z, false);
  assert(m > 0);
  for (int h = 0; h < m; h++) {
    Board x = b;
    x.play(z[h].i, z[h].j, -1);
    int t = options49(x, a, true);
    if (!t) {
      if (*max_element(x.s, x.s + N) + *min_element(x.s, x.s + N) <= 0) {
        ref = 8 * k + failure49;
        return failure49;
      }
      continue;
    }
    bool ok = false;
    int p[60], len = 0;
    for (int j = 0; j < t && !ok; j++) {
      Board y = x;
      y.play(a[j].i, a[j].j, 1);
      auto result = force49(y, true);
      if (result == passed49)
        ok = true;
      if (result == unknown49)
        p[len++] = j;
    }
    for (int r = 0; r < len && !ok; r++) {
      int j = p[r];
      Board y = x;
      y.play(a[j].i, a[j].j, 1);
      ok = force49(y) == passed49;
    }
    if (!ok) {
      ref = 8 * k + failure49;
      return failure49;
    }
  }
  ref = 8 * k + passed49;
  return passed49;
}
bool otherBranch;
Board start49(string line) {
  Board b =
      after256(otherBranch ? "57364635384914391369" : "57364635384914391359");
  b.play(1, otherBranch ? 6 : 5, 1);
  assert(line.size() % 4 == 0);
  for (int i = 0; i < line.size(); i += 2)
    b.play(label(line[i]), label(line[i + 1]), i % 4 == 0 ? -1 : 1);
  return b;
}

int initial, checks;
void early49(string line, Edges rest = {}) {
  Board b = start49(line);
  for (string e : moves(b)) {
    if (rest.erase(e))
      continue;
    Board x = b;
    x.play(label(e[0]), label(e[1]), -1);
    bool hit = false;
    for (string f : moves(x)) {
      Board y = x;
      y.play(label(f[0]), label(f[1]), 1);
      if (redCommitment(y)) {
        hit = true;
        break;
      }
    }
    assert(hit);
    ++checks;
  }
  assert(rest.empty());
  ++initial;
}

int main() {
  early49("", {"19", "1A"});
  early49("1916", {"17", "18", "1A"});
  early49("1A16", {"19"});
  early49("1916171A");
  early49("1916181A");
  early49("19161A17", {"18"});
  Board x = start49("19161A17");
  Board y = start49("1A161917");
  for (int i = 0; i < N; ++i)
    assert(x.s[i] == y.s[i] && x.a[i] == y.a[i]);
  printf("stages %d checks %d fixed %lld\n", initial, checks, fixedResponses);
  fflush(stdout);
  Board b = start49("19161A171829");
  assert(moves(b).size() == 29);
  assert(force49(b) == passed49);
  printf("calls %lld floor %lld fixed %lld\n", visits, queries, fixedResponses);
  fflush(stdout);
  otherBranch = true;
  solved.clear();
  checks = initial = 0;
  early49("", {"17", "19", "1A"});
  early49("1715", {"19"});
  early49("1915", {"17", "18", "1A"});
  early49("1A15", {"19"});
  early49("1715191A");
  early49("1915171A");
  early49("1915181A");
  early49("19151A17");
  early49("1A151917");
  printf("second %d checks %d fixed %lld\n", initial, checks, fixedResponses);
}

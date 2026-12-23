#define ELEVEN_BOUND
#define FRESH_REDUCTION
#include "freshrow.cpp"
#include <string>

int label(char c) {
  assert(('0' <= c && c <= '9') || c == 'A');
  return c == 'A' ? 10 : c - '0';
}

Board start213(string s) {
  Board b(11);
  for (int i = 0; i < 11; i++)
    b.a[i] = 2047 ^ (1 << i);
  for (int i = 1; i <= 6; i++)
    b.play(0, i, i <= 2 ? 1 : -1);
  b.s[0] = 2;
  b.play(1, 2, 1);
  for (int i = 0; i < int(s.size()); i += 2)
    b.play(label(s[i]), label(s[i + 1]), i % 4 ? -1 : 1);
  return b;
}

#include <sstream>

Board project(const Board &x, int u, int v, bool strong = false) {
  assert(x.n == 11 && u != v);
  int p[9], n = 0, upper = x.s[u] + x.s[v] + 2 * x.freeMove(u, v);
  for (int i = 0; i < 11; i++) {
    assert(!x.single(i));
    if (i != u && i != v)
      p[n++] = i;
  }
  assert(n == 9);
  Board b(9);
  for (int i = 0; i < 9; i++) {
    b.s[i] = x.s[p[i]];
    for (int j = 0; j < i; j++)
      if (x.freeMove(p[i], p[j]))
        b.flip(i, j);
    upper += (x.freeMove(p[i], u) != x.freeMove(p[i], v));
  }
  for (int i = 0; i < 9; i++)
    assert(b.single(i) == (x.freeMove(p[i], u) != x.freeMove(p[i], v)));
  if (strong) {
    for (int w : {u, v})
      assert(x.s[w] + countBits(x.a[w]) <= 4);
  } else
    assert(upper <= 0);
  return b;
}

// Optional rejection only. Test if Alice can commit to one or two high
// scores and a strict floor. The reader never accepts an exit on this basis.
bool reject213(Board b) {
  for (int t : {4, 6}) {
    Board a = b;
    bool ok = true;
    for (int j = 0; j < a.n; ++j) {
      a.s[j] += t - 2;
      if (a.s[j] < 0)
        ok = false;
    }
    if (!ok)
      continue;
    for (int i = 0; i < a.n; ++i) {
      if (b.s[i] >= t) {
        Board h = a;
        h.s[i] -= 2 * t - 2;
        if (h.fixed())
          return true;
      }
      for (int j = 0; j < i; ++j) {
        int slack = b.s[i] + b.s[j] - 2 * t + 2 - 2 * b.freeMove(i, j);
        if (slack < 0)
          continue;
        Board h = a;
        h.s[i] = slack;
        if (h.freeMove(i, j))
          h.flip(i, j);
        for (int u = 0; u < h.n; ++u)
          if (h.a[j] >> u & 1)
            h.flip(i, u);
        h.forget(j);
        if (h.fixed())
          return true;
      }
    }
  }
  return false;
}

bool verify213(const Board &b, bool quick = false) {
  ++trials;
  Key k = b.key(true);
  auto it = seen.find(k);
  if (it != seen.end() && (it->second != NeedPlay || quick))
    return it->second == Passed;
  if (it == seen.end()) {
    int lo = 30, hi = -30;
    for (int i = 0; i < b.n; i++) {
      int upper = b.s[i] + countBits(b.a[i]) + b.single(i);
      lo = min(lo, upper);
      hi = max(hi, upper);
    }
    if (hi + lo <= 0 || goal(b, 4) || goal(b, 2)) {
      seen[k] = Passed;
      return true;
    }
    seen[k] = NeedPlay;
  }
  if (quick || *max_element(b.s, b.s + b.n) > 4)
    return false;
  Option rs[Board::maxMoves], bs[Board::maxMoves];
  int n = choices(b, rs, false);
  for (int i = 0; i < n; i++) {
    Board x = b;
    x.play(rs[i].i, rs[i].j, 1);
    if (reject213(x)) {
      seen[k] = Unknown;
      return false;
    }
  }
  if (!n)
    return false;
  for (int i = 0; i < n; i++) {
    Board x = b;
    x.play(rs[i].i, rs[i].j, 1);
    int m = choices(x, bs, true);
    bool ok = false;
    for (int pass = 0; pass < 2 && !ok; pass++)
      for (int j = 0; j < m && !ok; j++) {
        Board y = x;
        y.play(bs[j].i, bs[j].j, -1);
        ok = verify213(y, pass == 0);
      }
    if (!ok) {
      seen[k] = Unknown;
      return false;
    }
  }
  seen[k] = Passed;
  return true;
}

struct Line213 {
  string history, exits, exceptions;
};

const Line213 parts213[] = {
    {"",
     "0757 0825 0957 0A57 1618 1816 1916 1A16 2316 2425 2524 "
     "2625 2825 2925 2A25 3425 3507 3625 3707 3825 3925 3A25 "
     "4525 4625 4825 4925 4A25 5607 5825 5924 5A24 6757 6825 "
     "6957 6A57 7857 7957 7A57 8925 8A25",
     "27 57"},
    {"5707",
     "0827 0916 0A16 1816 1916 1A16 2324 2427 2527 2624 2824 "
     "2924 2A24 3416 3516 3627 3727 3816 3925 3A24 4567 4627 "
     "4827 4916 4A16 5627 5827 5916 5A16 6727 6827 6924 6A24 "
     "7827 7967 7A67 8927 8A27",
     "16 27"},
    {"57071618",
     "0824 0908 0A08 2324 2428 2528 2624 2824 2925 2A24 3425 "
     "3524 3624 3778 3824 3924 3A24 4578 4625 4825 4925 4A25 "
     "5624 5824 5924 5A24 6778 6824 6924 6A24 7837 7978 7A78 "
     "8924 8A24",
     "19 1A 27"},
    {"57072767",
     "0826 0926 0A26 1816 1916 1A16 2326 2426 2526 2826 2926 "
     "2A26 3426 3526 3624 3746 3826 3926 3A26 4526 4625 4826 "
     "4926 4A26 5624 5826 5926 5A26 6824 6924 6A24 7826 7926 "
     "7A26 8926 8A26",
     "16 26"},
    {"570727671618",
     "0824 0924 0A24 1925 1A24 2324 2824 2925 2A24 3425 3524 "
     "3624 3778 3824 3924 3A24 4526 4625 4825 4925 4A25 5624 "
     "5824 5924 5A24 6824 6924 6A24 7837 7978 7A78 8924 8A24",
     "24 25 26"},
    {"570727672625",
     "0824 0924 0A24 1624 1816 1916 1A16 2324 2824 2924 2A24 "
     "3416 3524 3624 3724 3824 3924 3A24 4524 4624 4816 4916 "
     "4A16 5624 5824 5924 5A24 6824 6924 6A24 7824 7924 7A24 "
     "8924 8A24",
     "24"},
    {"5707276716182625",
     "0824 0924 0A24 1924 1A24 2324 2824 2924 2A24 3428 3524 "
     "3624 3724 3824 3924 3A24 4528 4628 4824 4928 4A28 5624 "
     "5824 5924 5A24 6824 6924 6A24 7824 7924 7A24 8924 8A24",
     "24"},
    {"5707276726252428",
     "0816 0916 0A16 1816 1916 1A16 2923 2A23 3416 3523 3635 "
     "3778 3816 3916 3A16 4523 4623 4816 4916 4A16 5623 5823 "
     "5923 5A23 6823 6923 6A23 7978 7A78 8916 8A16",
     "16 23 78"},
    {"57072767161826252428",
     "0823 0908 0A08 1923 1A23 2358 2923 2A23 3478 3578 3678 "
     "3778 3878 3978 3A78 4578 4678 4823 4978 4A78 5678 5823 "
     "5978 5A78 6823 6978 6A78 7978 7A78 8923 8A23",
     "78"},
    {"57072767262524287823",
     "0837 0937 0A37 1637 1816 1916 1A16 2937 2A37 3437 3537 "
     "3637 3837 3937 3A37 4537 4637 4837 4937 4A37 5637 5837 "
     "5937 5A37 6837 6937 6A37 7937 7A37 8937 8A37",
     "37"},
    {"570727671618262524287823",
     "0837 0937 0A37 1937 1A37 2937 2A37 3437 3537 3637 3837 "
     "3937 3A37 4537 4637 4837 4937 4A37 5637 5837 5937 5A37 "
     "6837 6937 6A37 7937 7A37 8937 8A37",
     "37"},
    {"57072767262524282358",
     "0835 0908 0A08 1618 1835 1918 1A18 3435 3556 3635 3735 "
     "3835 3935 3A35 4556 4645 4845 4945 4A45 5956 5A56 6835 "
     "6918 6A18 7835 7978 7A78 8935 8A35",
     "29 2A 56"},
    {"570727672625242823585629",
     "082A9A 092A9A 0A2A9A 161856 181956 191856 1A1856 2A8956 342A9A "
     "353656 362A9A 377956 382A9A 392A9A 3A359A 452A9A 462A9A 482A9A "
     "492A9A 4A2A9A 592A9A 5A2A9A 682A9A 692A9A 6A2A9A 787956 797856 "
     "7A7956 892A9A 8A2A9A",
     ""},
    {"57072767262524282358090A1A195629",
     "082A9A 161856 182A56 2A8956 342A9A 362A9A 377956 382A9A 392A9A "
     "3A359A 452A9A 462A9A 482A9A 492A9A 4A2A9A 592A9A 5A2A9A 682A9A "
     "692A9A 6A2A9A 787956 7A7956 892A9A 8A2A9A",
     "35 79"},
};

bool cap213(const Board &b, bool quick = false) {
  ++trials;
  Key k = b.key(true);
  auto it = seen.find(k);
  if (it != seen.end() && (it->second != NeedPlay || quick))
    return it->second == Passed;
  if (it == seen.end()) {
    if (goal(b, 4)) {
      seen[k] = Passed;
      return true;
    }
    seen[k] = NeedPlay;
  }
  if (quick || *max_element(b.s, b.s + b.n) > 4)
    return false;
  Option rs[Board::maxMoves], bs[Board::maxMoves];
  int n = choices(b, rs, false);
  if (!n)
    return false;
  for (int i = 0; i < n; ++i) {
    Board x = b;
    x.play(rs[i].i, rs[i].j, 1);
    int m = choices(x, bs, true);
    auto weight = [&](int v) {
      int d = x.s[v], low = 0, tight = 0;
      for (int u = 0; u < x.n; ++u)
        if (x.freeMove(u, v)) {
          low += x.s[u] == -1;
          tight += x.s[u] == -2;
        }
      if (d >= 5)
        return 500000;
      if (d <= -3)
        return 300000;
      if (d == -2)
        return 100000 + 100 * countBits(x.a[v]);
      if (d == -1)
        return 20000 + 2000 * tight + low;
      if (d == 0)
        return 8000 + 2000 * tight + low;
      return 400 * d;
    };
    for (int j = 0; j < m; ++j)
      bs[j].priority =
          weight(bs[j].i) + (bs[j].i == bs[j].j ? 0 : weight(bs[j].j));
    sort(bs, bs + m);
    bool ok = false;
    for (int pass = 0; pass < 2 && !ok; ++pass)
      for (int j = 0; j < (pass ? min(m, 3) : m) && !ok; ++j) {
        Board y = x;
        y.play(bs[j].i, bs[j].j, -1);
        ok = cap213(y, !pass);
      }
    if (!ok) {
      seen[k] = Unknown;
      return false;
    }
  }
  seen[k] = Passed;
  return true;
}

int main() {
  int exits = 0, flexible = 0, full = 0;
  string root = "139A17144715";
  for (auto &row : parts213) {
    Board x = start213(root + row.history);

    bool covered[11][11] = {};
    auto mark = [&](const string &w) {
      int i = label(w[0]), j = label(w[1]);
      assert(i < j && x.freeMove(i, j) && !covered[i][j]);
      covered[i][j] = true;
    };
    string w;
    istringstream words(row.exits);
    while (words >> w) {
      if (w.size() == 4) {
        assert(w[3] < '9');
        w += "9A";
      } else {
        assert(w.size() == 6);
        ++flexible;
      }
      assert(w[2] < w[3]);
      mark(w);
      Board y = x;
      y.play(label(w[0]), label(w[1]), 1);
      y.play(label(w[2]), label(w[3]), -1);
      int u = label(w[4]), v = label(w[5]);
      assert(u < v && verify213(project(y, u, v)));
      ++exits;
    }
    istringstream others(row.exceptions);
    while (others >> w) {
      assert(w.size() == 2);
      mark(w);
    }
    for (int i = 0; i < 11; i++)
      for (int j = i + 1; j < 11; j++)
        assert(covered[i][j] == x.freeMove(i, j));
    printf("After %s exits %d entries %zu calls %lld fixed replies %lld\n",
           row.history.c_str(), exits, seen.size(), trials, fixedResponses);
    fflush(stdout);
  }
  size_t before = seen.size();
  seen.clear();
  root += "57072767";
  auto strong = [&](string line, int u = 0, int v = 1) {
    Board x = start213(root + line);
    if (!cap213(project(x, u, v, true))) {
      fprintf(stderr, "Failed at %s\n", line.c_str());
      abort();
    }
    ++full;
  };
  auto split = [](int code) {
    string s;
    assert(0 <= code && code < 27);
    for (int i = 0; i < 3; i++, code /= 3) {
      int digit = code % 3;
      if (digit) {
        s += char('0' + i);
        s += digit == 1 ? '9' : 'A';
        s += char('0' + i);
        s += digit == 1 ? 'A' : '9';
      }
    }
    return s;
  };
  string plain = "565A595A2A56595629";
  string early = "585A595A2A58595829";
  string table = "--2A292A29--29--29"
                 "0A080808083A083A39"
                 "090808083A39083908";
  for (int i = 0; i < 27; i++) {
    string p = split(i);
    if (i < 9) {
      strong("262524287823" + p + "37" + plain.substr(2 * i, 2), 0, 2);
      strong("1618262524287823" + p + "37" + early.substr(2 * i, 2));
    }
    if (i != 0 && i != 5 && i != 7)
      strong("262524282358" + p + "56" + table.substr(2 * i, 2), 0, 2);
  }
  strong("262524282358090A1A1956293589");
  strong("262524282358090A1A1956297908");
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, flexible, full, before + seen.size(), trials, fixedResponses);
}

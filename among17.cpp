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
    {"2815",
     "0724 0824 0945 0A16 1624 1824 1945 1A45 2345 2425 2524 "
     "2645 2745 2945 2A45 3425 3524 3657 3745 3845 3924 3A24 "
     "4658 4725 4925 4A25 5648 5724 5825 5924 5A24 6748 6845 "
     "6924 6A24 7845 7925 7A24 8916 8A16",
     "45 48"},
    {"4815",
     "0807 0956 0A25 1816 1916 1A16 2345 2416 2524 2624 2725 "
     "2824 2925 2A25 3425 3524 3625 3725 3816 3956 3A56 4526 "
     "4625 4725 4925 4A25 5628 5707 5924 5A24 6725 6825 6925 "
     "6A25 7925 7A25 8925 8A25",
     "07 16 58 78"},
    {"7815",
     "0747 0824 0916 0A24 1624 1816 1916 1A16 2345 2425 2524 "
     "2645 2745 2816 2916 2A25 3425 3524 3624 3745 3857 3957 "
     "3A57 4625 4707 4925 4A25 5624 5707 5924 5A47 6725 6845 "
     "6957 6A57 7916 7A47 8916 8A58",
     "45 48 58"},
    {"28154527",
     "0708 0908 0A08 1618 1918 1A18 2325 2425 2524 2624 2924 "
     "2A24 3416 3516 3608 3708 3808 3924 3A16 4625 4708 4808 "
     "4925 4A16 5624 5708 5808 5916 5A16 6724 6808 6924 6A24 "
     "7808 7916 7A16 8908 8A26",
     "08 18"},
    {"78154527",
     "0708 0908 0A08 1618 1918 1A18 2308 2408 2508 2624 2808 "
     "2924 2A24 3408 3508 3616 3716 3808 3916 3A16 4618 4707 "
     "4868 4916 4A16 5616 5716 5868 5916 5A16 6708 6808 6916 "
     "6A16 7916 7A16 8908 8A08",
     "08 18"},
    {"48155828",
     "0708 0908 0A08 1618 1816 1918 1A18 2307 2425 2524 2608 "
     "2707 2924 2A24 3416 3516 3616 3707 3816 3916 3A16 4507 "
     "4607 4707 4916 4A16 5608 5707 5916 5A16 6707 6818 6908 "
     "6A16 7808 7957 7A47 8918 8A18",
     "08"},
    {"48151618",
     "0825 0925 0A25 2325 2425 2524 2625 2725 2825 2925 2A25 "
     "3425 3524 3625 3725 3825 3925 3A25 4525 4625 4725 4925 "
     "4A25 5624 5724 5824 5924 5A24 6725 6825 6925 6A25 7825 "
     "7925 7A25 8925 8A25",
     "07 19 1A"},
    {"281545270807",
     "1618 1916 1A16 2324 2425 2524 2624 2924 2A24 3425 3516 "
     "3624 3716 3868 3916 3A16 4625 4716 4858 4916 4A16 5624 "
     "5716 5848 5916 5A16 6724 6848 6924 6A24 7818 7916 7A16 "
     "8958 8A48",
     "09 0A 18"},
    {"781545270807",
     "1618 1918 1A18 2324 2425 2524 2624 2818 2924 2A24 3416 "
     "3516 3648 3716 3848 3916 3A16 4658 4716 4868 4916 4A16 "
     "5648 5716 5868 5916 5A16 6748 6818 6948 6A48 7916 7A16 "
     "8948 8A48",
     "09 0A 18"},
    {"481558280807",
     "1618 1916 1A16 2316 2416 2516 2624 2716 2916 2A16 3416 "
     "3516 3616 3716 3868 3916 3A16 4516 4616 4716 4916 4A16 "
     "5616 5716 5916 5A16 6716 6818 6916 6A16 7868 7916 7A16 "
     "8968 8A68",
     "09 0A 18"},
    {"281545271816",
     "0726 0926 0A26 2326 2426 2526 2624 2926 2A26 3426 3526 "
     "3624 3726 3868 3926 3A26 4625 4726 4868 4926 4A26 5624 "
     "5726 5868 5926 5A26 6724 6848 6924 6A24 7868 7926 7A26 "
     "8968 8A68",
     "08 19 1A"},
    {"781545271816",
     "0767 0968 0A68 2326 2426 2526 2624 2868 2926 2A26 3468 "
     "3568 3648 3767 3868 3968 3A68 4658 4767 4868 4968 4A68 "
     "5648 5767 5868 5968 5A68 6748 6848 6948 6A48 7967 7A67 "
     "8968 8A68",
     "08 19 1A"},
    {"2815452708071816",
     "0968 0A68 1968 1A68 2326 2426 2526 2926 2A26 3468 3568 "
     "3648 3768 3868 3968 3A68 4658 4768 4868 4968 4A68 5648 "
     "5768 5868 5968 5A68 6748 6948 6A48 7968 7A68 8968 8A68",
     "26 68 78"},
    {"7815452708071816",
     "2368 2468 2568 2648 2968 2A68 3468 3568 3648 3768 3868 "
     "3968 3A68 4658 4768 4868 4968 4A68 5648 5768 5868 5968 "
     "5A68 6748 6948 6A48 7968 7A68 8968 8A68",
     "09 0A 19 1A 28 68"},
    {"4815582808071816",
     "0968 0A68 1968 1A68 2368 2468 2568 2668 2768 2968 2A68 "
     "3468 3568 3668 3768 3868 3968 3A68 4568 4668 4768 4968 "
     "4A68 5668 5768 5968 5A68 6768 6968 6A68 7868 7968 7A68 "
     "8968 8A68",
     "68"},
    {"28154527080718162668",
     "0924 0A24 1924 1A24 2324 2425 2524 2924 2A24 3425 3524 "
     "3624 3724 3824 3924 3A24 4625 4725 4825 4925 4A25 5624 "
     "5724 5824 5924 5A24 6724 6924 6A24 7924 7A24 8924 8A24",
     "78"},
    {"28154527080718166878",
     "0948 0A48 1948 1A48 2324 2425 2524 2924 2A24 3458 3548 "
     "3648 3748 3848 3948 3A48 4658 4758 4858 4958 4A58 5648 "
     "5748 5848 5948 5A48 6748 6948 6A48 7948 7A48 8948 8A48",
     "26"},
    {"28154527080718167868",
     "0926 0A26 1926 1A26 2326 2426 2526 2926 2A26 3426 3526 "
     "3626 3726 3848 3926 3A26 4626 4726 4858 4926 4A26 5626 "
     "5726 5848 5926 5A26 6726 6926 6A26 7926 7A26 8948 8A48",
     "26"},
    {"78154527080718162868",
     "0926 0A26 1926 1A26 2326 2426 2526 2926 2A26 3426 3526 "
     "3626 3726 3848 3926 3A26 4626 4726 4858 4926 4A26 5626 "
     "5726 5848 5926 5A26 6726 6926 6A26 7926 7A26 8948 8A48",
     "26"},
    {"78154527080718166848",
     "0958 0A58 1958 1A58 2324 2458 2524 2624 2858 2924 2A24 "
     "3458 3558 3658 3758 3858 3958 3A58 4658 4758 4958 4A58 "
     "5658 5747 5958 5A58 6758 6958 6A58 7958 7A58 8958 8A58",
     "58"},
    {"48155828080718166838",
     "2378 2478 2578 2678 2723 2978 2A78 3478 3578 3678 3778 "
     "3978 3A78 4578 4678 4778 4978 4A78 5678 5778 5978 5A78 "
     "6778 6978 6A78 7978 7A78",
     "09 0A 19 1A 78 89 8A"},
    {"281545270807181626687823",
     "0938 0A38 1938 1A38 2425 2524 2924 2A24 3458 3548 3648 "
     "3748 3948 3A48 4638 4738 4838 4938 4A38 5638 5738 5838 "
     "5938 5A38 6738 6938 6A38 7938 7A38 8938 8A38",
     "38"},
    {"781545270807181668485828",
     "2324 2438 2524 2624 2924 2A24 3438 3534 3634 3747 3934 "
     "3A34 4638 4738 4938 4A38 5638 5738 5938 5A38 6738 6938 "
     "6A38 7938 7A38",
     "09 0A 19 1A 38 89 8A"},
    {"2815452708071816266878233848",
     "0924 0A24 1924 1A24 2524 2924 2A24 3458 3524 3624 3724 "
     "3924 3A24 4658 4758 4958 4A58 5624 5724 5846 5924 5A24 "
     "6724 6924 6A24 7924 7A24 8958 8A58",
     "24"},
    {"28154527080718162668782338482425",
     "0958 0A58 1958 1A58 2958 2A58 3458 3558 3658 3758 3958 "
     "3A58 4658 4758 4958 4A58 5658 5758 5958 5A58 6758 6958 "
     "6A58 7958 7A58 8958 8A58",
     "58"},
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
  string root = "139A1714";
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
  root += "781545270807181668485828";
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
        s += char('0' + (i == 2 ? 8 : i));
        s += digit == 1 ? '9' : 'A';
        s += char('0' + (i == 2 ? 8 : i));
        s += digit == 1 ? 'A' : '9';
      }
    }
    return s;
  };
  string table = "464A494A2A46494629241A460A2324462424244619462424092423";
  for (int i = 0; i < 27; i++)
    strong(split(i) + "38" + table.substr(2 * i, 2));
  printf("Exits %d flexible %d full %d entries %zu calls %lld fixed replies "
         "%lld\n",
         exits, flexible, full, before + seen.size(), trials, fixedResponses);
}

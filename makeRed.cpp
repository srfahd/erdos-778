// Optional generator for red strategies. Compile alongside makeT.cpp.
#define RED_GENERATOR
#include "makeT.cpp"
#undef RED_GENERATOR
#ifdef NDEBUG
#error Assertions required
#endif

#ifdef BLUE_ADVICE
constexpr bool adviseBlue = true;
#else
constexpr bool adviseBlue = false;
#endif

constexpr unsigned INF = 1000000000;
struct Value {
  unsigned p, d;
  bool done() const { return !p || !d; }
};
constexpr Value pwin{0, INF}, loss{INF, 0}, unknown{1, 1};
struct Cell {
  Key k;
  Value v;
};
constexpr int bits = 25;
static Cell tt[1u << bits];
static ll calls;

unordered_map<Key, ll, Hash> advice;
struct P : T {
  Cell &cell(Key k) { return tt[hashkey(k.a, k.b) >> (64 - bits)]; }
  bool blueGoal() {
    C x = *this;
    EACH(i, act)++ x.D[i];
    if (proof(x, 0, 0, -1, false, false))
      return true;
    return goal();
  }
  bool rgoal() {
    int hi = -99, lo = 99;
    EACH(i, act) {
      hi = max(hi, 3 - slack(i));
      lo = min(lo, 3 - slack(i));
    }
    if (hi < 3 || hi + lo < 2)
      return false;
    for (int f = 1; f <= 7 && f <= hi - 2; f += 2)
      if (lo >= -f) {
        Q x = *this;
        EACH(i, act) x.D[i] = pc(g[i]) - D[i] - (3 + f) / 2;
        if (!x.staticCheck())
          continue;
        EACH(i, act) if (3 - slack(i) >= f + 2) {
          C y = x;
          y.D[i] += f + 1;
          remaining = maxCalls;
          if (y.staticCheck() && limited(y))
            return true;
          EACH(j, act & ~(1u << i)) if (6 - slack(i) - slack(j) >= 2 * f + 2) {
            C z = x.merge(i, j);
            z.D[i] += 2 * f + 1 - 5;
            remaining = maxCalls;
            if (z.staticCheck() && limited(z))
              return true;
          }
        }
      }
    return false;
  }
  int final() {
    int hi = -99, lo = 99;
    EACH(i, act) {
      if (g[i])
        return 0;
      hi = max(hi, 3 - slack(i));
      lo = min(lo, 3 - slack(i));
    }
    return hi + lo > 0 ? 1 : -1;
  }
  bool remember(Move m) {
    Key k;
    int o[10];
    key2(k.a, k.b, o);

    ll code = 0;
    for (int i = 9; i >= 0; i--)
      code = 10 * code + o[i];
    advice[k] = 100 * code + 10 * m.i + m.j;
    return true;
  }
  Value initial(bool blue) {
    if (blue) {
      if (rgoal())
        return loss;
    } else {
      if (int f = final())
        return f > 0 ? pwin : loss;
      if (!staticCheck()) {
        EACH(i, act) if (slack(i) < 0) {
          EACH(j, g[i]) {
            P x = *this;
            x.move(i, j, 0);
            if (x.rgoal()) {
              return pwin;
            }
          }
        }
      } else if (blueGoal())
        return loss;
    }
    return unknown;
  }
  Value search(int depth, bool blue, unsigned pl = INF, unsigned dl = INF) {
    if (++calls % 1000000 == 0)
      fprintf(stderr, "time %.3lf calls %llu expanded %llu fixed %llu\n",
              clock() / 1e6, calls, expanded, attempts);
    Key pk = position();
    Cell &cur = cell(pk);
    Value prev = cur.k == pk ? cur.v : initial(blue);
    if (prev.p >= pl || prev.d >= dl || prev.done())
      return prev;
    Move mv[50];
    int n = choices(mv, blue);
    if (blue) {
      m hi = 0;
      EACH(i, act) if (slack(i) < 0) hi |= 1u << i;
      if (hi)
        EACH(i, act)
      EACH(j, g[i] & ((1u << i) - 1))
      if (hi & ~((1u << i) | (1u << j)))
        mv[n++] = {0, int(i), int(j)};
    }
    Value vs[50];
    for (int i = 0; i < n; ++i) {
      P x = *this;
      x.move(mv[i].i, mv[i].j, blue);
      Key k = x.position();
      Cell &a = cell(k);
      if (!(a.k == k)) {
        ++expanded;
        a = {k, x.initial(!blue)};
      }
      vs[i] = a.v;
      if (!vs[i].d) {
        if (blue == adviseBlue)
          remember(mv[i]);
        cur = {pk, pwin};
        return pwin;
      }
    }
    while (true) {
      unsigned best = INF, second = INF, sum = 0;
      int ix = -1;
      for (int i = 0; i < n; ++i) {
        unsigned v = vs[i].d;
        if (v < best) {
          ix = i;
          second = best;
          best = v;
        } else if (v < second)
          second = v;
        sum = min(INF, sum + vs[i].p);
      }
      if (depth < 1) {
        fprintf(stderr, "%.3lf pos p%u d%u %d%d exp%llu ", clock() / 1e6, best,
                sum, ix < 0 ? 0 : mv[ix].j, ix < 0 ? 0 : mv[ix].i, expanded);
        for (int i = 0; i < n; i++)
          if (!vs[i].done())
            fprintf(stderr, "%d%d=%u/%u ", mv[i].j, mv[i].i, vs[i].p, vs[i].d);
        fprintf(stderr, "\n");
      }
      if (best >= pl || sum >= dl || !best || !sum || ix < 0) {
        if (!adviseBlue && blue && !sum)
          remember({0, 0, 0});
        if (blue == adviseBlue && !best)
          remember(mv[ix]);
        Value result{best, sum};
        cur = {pk, result};
        return result;
      }
      P x = *this;
      x.move(mv[ix].i, mv[ix].j, blue);
      unsigned pn = dl == INF ? INF : dl - (sum - vs[ix].p),
               dn = min(pl, 1 + second + second / 2);
      vs[ix] = x.search(depth + 1, !blue, pn, dn);
    }
  }
};

#ifndef BLUE_ADVICE
ll forks = 0, marks = 0;
unordered_set<Key, Hash> checked;
bool replay(P h, bool blue) {
  Key k;
  int p[10];
  h.key2(k.a, k.b, p);
  if (checked.count(k))
    return true;
  if (blue && h.rgoal()) {
    marks++;
    emit(255);
  } else if (int f = h.final()) {
    if (f != 1) {
      fprintf(stderr, " bad terminal\n");
      return false;
    }
  } else {
    auto it = advice.find(k);
    if (it == advice.end() && !blue) {
      EACH(i, h.act) if (h.slack(i) < 0) {
        EACH(j, h.g[i]) {
          P x = h;
          x.move(i, j, 0);
          if (x.rgoal()) {
            h.remember({0, int(i), int(j)});
            break;
          }
        }
      }
      it = advice.find(k);
    }
    if (it == advice.end()) {
      fprintf(stderr, "NO ADVICE %llu %llu\n", k.a, k.b);
      return false;
    }
    ll code = it->second;

    int a = (code / 10) % 10, b = code % 10;
    code /= 100;
    int label[10];
    for (int i = 0; i < 10; i++) {
      label[p[i]] = code % 10;
      code /= 10;
    }
    bool renamed = false;
    for (int i = 0; i < 10; i++)
      renamed |= label[i] != i;
    if (renamed) {
      emit(254);
      for (int i : label)
        emit(i);
    }
    emit(10 * a + b);
    P old = h;
    for (int i = 0; i < 10; i++) {
      h.D[label[i]] = old.D[i];
      h.g[label[i]] = 0;
      EACH(j, old.g[i]) h.g[label[i]] |= 1u << label[j];
    }
    if (!(h.position() == k))
      abort();
    if (blue) {
      EACH(i, h.act) EACH(j, h.g[i] & ((1u << i) - 1)) {
        P x = h;
        x.move(i, j, 1);
        ++forks;
        if (!replay(x, false)) {
          fprintf(stderr, " fail b%d%d\n", i, j);
          return false;
        }
      }
    } else {
      if (!(h.g[a] >> b & 1))
        abort();
      h.move(a, b, 0);
      if (!replay(h, true)) {
        fprintf(stderr, " fail r%d%d\n", a, b);
        return false;
      }
    }
  }
  checked.insert(k);
  return true;
}
int main(int argc, char **argv) {
  if (argc < 3)
    return 2;
  string dest = argv[1];
  --argc;
  ++argv;
  P h;
  h.act = h.mask = 1023;
  for (int i = 0; i < 10; i++) {
    h.D[i] = 3;
    h.g[i] = 1023 ^ (1u << i);
  }
  h.move(0, 1, 0);
  h.move(0, 2, 1);
  h.move(1, 2, 0);
  ++h.D[0];
  for (int n = 1; n < argc; n++) {
    string input = argv[n];
    if (input.size() != 2 ||
        input.find_first_not_of("0123456789") != string::npos)
      return 2;
    int a = argv[n][0] - '0', b = argv[n][1] - '0';
    assert(h.g[a] >> b & 1);
    h.move(a, b, !(n % 2));
  }
  maxCalls = 350;
  Value v = h.search(0, argc % 2 == 0);
  maxCalls = 1000000;
  if ((argc % 2 == 0 ? v.d : v.p) != 0)
    return 1;
  out = fopen(dest.c_str(), "wb");
  if (!out)
    return 2;
  bool ok = replay(h, argc % 2 == 0);
  assert(!fclose(out));
  fprintf(stderr,
          "Replay success %d red %zu checked %zu branches %llu fixed %llu\n",
          ok, advice.size(), checked.size(), forks, marks);
  fprintf(stderr, "Final p%u d%u time %.3lf calls %llu exp %llu fixed %llu\n",
          v.p, v.d, clock() / 1e6, calls, expanded, attempts);
  return ok ? 0 : 1;
}
#endif

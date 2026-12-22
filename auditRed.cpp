#define main replayMain
#include "replay15.cpp"
#undef main
#include <string>
using namespace std;
long long visits = 0, term = 0, targetsAt[8] = {}, pairCount = 0;
int latest = 0;
bool attacked(Board h) {
  int hi = *max_element(h.s, h.s + 10), lo = *min_element(h.s, h.s + 10);
  for (int f = 1; f <= 7 && f <= hi - 2; f += 2)
    if (lo >= -f) {
      Board t = h;
      for (int i = 0; i < 10; i++)
        t.s[i] += f;
      for (int i = 0; i < 10; i++)
        if (h.s[i] >= f + 2) {
          Board y = t;
          y.s[i] -= 2 * f + 2;
          if (y.fixed()) {
            targetsAt[f]++;
            return true;
          }
          for (int j = 0; j < 10; j++)
            if (j != i && h.s[j] + h.s[i] >= 2 * f + 2) {
              Board z = t;
              z.s[i] = h.s[i] + h.s[j] - 2 * f - 2;
              if (z.a[i] >> j & 1) {
                z.s[i] -= 2;
                z.flip(i, j);
              }
              for (int k = 0; k < 10; k++)
                if (z.a[j] >> k & 1)
                  z.flip(i, k);
              z.forget(j);
              if (z.fixed()) {
                targetsAt[f]++;
                pairCount++;
                return true;
              }
            }
        }
    }
  return false;
}
Key aligned(const Board &h, int *p) {
  unsigned long long score[10], weight[10];
  for (int i = 0; i < 10; i++) {
    p[i] = i;
    int f = countBits(h.a[i]), b = (f + h.s[i] - 3) / 2;
    score[i] = 1 + 4099 * f + 257 * (b + 2) + 13761;
  }
  for (int i = 0; i < 10; i++) {
    weight[i] = 177701 * score[i];
    for (int j = 0; j < 10; j++)
      if ((h.a[i] >> j) & 1)
        weight[i] += score[j] * score[j];
  }
  sort(p, p + 10, [&](int i, int j) {
    return weight[i] != weight[j] ? weight[i] < weight[j] : i < j;
  });
  Key key = 1;
  for (int i = 0; i < 10; i++) {
    assert(-10 <= h.s[p[i]] && h.s[p[i]] <= 10);
    key = key * 32 + (h.s[p[i]] + 10);
    for (int j = 0; j < i; j++)
      key = 2 * key + (h.a[p[i]] >> p[j] & 1);
  }
  return key;
}
void walk(Board h, bool blue, int depth) {
  int p[10];
  Key key = aligned(h, p);
  if (done.count(key))
    return;
  int free = 0;
  for (int a : h.a)
    free += countBits(a);
  assert(free % 4 == 2 * blue);
  if (!free) {
    assert(*min_element(h.s, h.s + 10) + *max_element(h.s, h.s + 10) > 0);
    term++;
    done.insert(key);
    return;
  }
  int code = readByte();
  latest = max(depth, latest);
  if (code == 255) {
    assert(blue && attacked(h));
  } else {
    int q[10];
    for (int i = 0; i < 10; i++)
      q[i] = i;
    if (code == 254) {
      int mask = 0;
      for (int &label : q) {
        label = readByte();
        assert(label < 10);
        mask |= 1 << label;
      }
      assert(mask == 1023);
      code = readByte();
    }
    assert(code < 100);
    int a = code / 10, b = code % 10;
    Board u(10);
    for (int i = 0; i < 10; i++) {
      u.s[q[i]] = h.s[i];
      for (int j = 0; j < i; j++)
        if (h.a[i] >> j & 1)
          u.flip(q[i], q[j]);
    }
    if (blue) {
      assert(!a && !b);
      for (int i = 0; i < 10; i++)
        for (int j = 0; j < i; j++)
          if (u.freeMove(i, j)) {
            visits++;
            Board v = u;
            v.play(i, j, -1);
            walk(v, false, depth + 1);
          }
    } else {
      assert(a != b && u.freeMove(a, b));
      u.play(a, b, 1);
      walk(u, true, depth + 1);
    }
  }
  done.insert(key);
}
int main(int argc, char **argv) {
  assert(argc >= 2);
  source = fopen(argv[1], "rb");
  assert(source);
  Board h(10);
  h.s[0] = h.s[1] = 2;
  for (int i = 3; i < 10; i++)
    for (int j = 0; j < i; j++)
      h.flip(i, j);
  for (int i = 2; i < argc; i++) {
    string s = argv[i];
    assert(s.size() == 2 && s.find_first_not_of("0123456789") == string::npos &&
           s[0] != s[1]);
    h.play(s[0] - 48, s[1] - 48, i % 2 ? -1 : 1);
  }
  walk(h, argc % 2, 0);
  assert(fgetc(source) == EOF && !ferror(source));
  fclose(source);
  printf("Verified %lld bytes %zu states %lld blue responses %lld terminal "
         "victories %lld+%lld+%lld+%lld commitments (%lld pairs), deepest %d "
         "plies\n",
         bytesRead, done.size(), visits, term, targetsAt[1], targetsAt[3],
         targetsAt[5], targetsAt[7], pairCount, latest);
}

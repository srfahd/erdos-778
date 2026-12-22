// Compile with star_cases.cpp in the same directory or on the include path.
// In C::move the last argument now means red, the color with the demands.
#define main star_cases_main
#include "star_cases.cpp"
#undef main

int main() {
  int total = 0, actual = 0, endpoints = 0;
  for (int k = 1; k <= 5; ++k) {
    int valid = 0, balanced = 0;
    for (int x = 1; x <= 10; ++x)
      for (int y = x + 1; y <= 10; ++y) {
        int d[11] = {2};
        m g[11];
        for (int i = 0; i <= 10; ++i)
          g[i] = 2047u ^ (1u << i);
        auto play = [&](int i, int j, int color) {
          if (!(g[i] >> j & 1))
            abort();
          g[i] ^= 1u << j;
          g[j] ^= 1u << i;
          d[i] += color;
          d[j] += color;
        };
        for (int i = 1; i < 2 * k; ++i)
          play(0, i, i & 1 ? 1 : -1);
        play(x, y, -1);
        for (int u = 0; u <= 10; ++u)
          for (int v = u + 1; v <= 10; ++v) {
            m f = 2047u ^ (1u << u) ^ (1u << v);
            int common = pc(g[u] & g[v]);
            // Each unpaired edge counts once per removed endpoint.
            int upper = d[u] + d[v] + pc(g[u]) + pc(g[v]) - 2 * common;
            if (upper > 0) {
              if (u == x && v == y)
                abort();
              continue;
            }
            if (u == 0)
              abort();
            ++valid;

            // Can Alice leave both removed scores at least -2 even
            // if Bob takes all remaining moves incident to them?
            bool safe = false;
            for (int a = 0; a <= common; ++a)
              if (d[u] - pc(g[u]) + 2 * a >= -2 &&
                  d[v] - pc(g[v]) + 2 * (common - a) >= -2)
                safe = true;

            if (u == x && v == y) {
              if (!safe)
                abort();
              ++endpoints;
            }

            // After splitting the common pairs, Alice opens the residual
            // game. An unplayed internal edge uv is ignored.
            C h;
            h.act = 511;
            int p[11], n = 0;
            EACH(i, f) p[i] = n++;
            EACH(i, f) {
              int z = p[i];
              h.st[z] = (g[u] ^ g[v]) >> i & 1;
              EACH(j, g[i] & f) h.g[z] |= 1u << p[j];
              int need = pc(h.g[z]) + h.st[z] - d[i] + (i ? -2 : 4);
              if (need % 2)
                abort();
              h.D[z] = need / 2;
            }
            // On the remaining withdrawals there is one free edge inside
            // the pair and one unmatched crossing. Alice may reserve these
            // two for one red move. The unpaired crossing need not give
            // any red contribution at its surviving endpoint.
            if (!safe) {
              m asym = (g[u] ^ g[v]) & f;
              if (pc(asym) != 1 || !(g[u] >> v & 1) || common != 7 ||
                  min(d[u],d[v]) != -2 || max(d[u],d[v]) != -1)
                abort();
              int x = id(asym);
              if (d[x] > -2) {
                safe = true;
                h.st[p[x]] = 0;
              }
            }
            balanced += safe;
            // Alice takes a free spoke. A single at zero is also a spoke.
            bool ok = false;
            EACH(j, h.g[0] | (h.st[0] ? 1u : 0u)) {
              C q = h;
              q.move(0, j, 1);
              if (q.win()) {
                ok = true;
                break;
              }
            }
            if (!ok) {
              printf("Failure at k=%d xy=%d,%d uv=%d,%d\n", k, x, y, u, v);
              return 1;
            }
          }
      }
    printf("k=%d residual=%d full=%d\n", k, valid, balanced);
    total += valid;
    actual += balanced;
  }
  printf("Total residual=%d full=%d endpoints=%d calls=%llu\n",
         total, actual, endpoints, cc);
  return !(total == 665 && actual == 635 && endpoints == 225);
}

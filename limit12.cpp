// Search experiment for the second task of outside18.md. This probe
// does not export a certificate. An answer must be independently checked.
#define LIMIT12_PROBE
#include "make_joint.cpp"

int main(int argc, char **argv) {
  // Vertex labels p=4, q=5, t=6. Only the first k demands in this order
  // are enforced when k<12. Every edge outside the six missing ones is free.
  int order[] = {0, 1, 3, 4, 5, 6, 2, 7, 8, 9, 10, 11};
  if (argc != 2)
    return 2;
  int k = atoi(argv[1]);
  if (k < 1 || k > W)
    return 2;
  C h;
  h.act = (1u << W) - 1;
  for (int i = 0; i < W; i++)
    h.g[i] = h.act ^ (1u << i);
  for (int i = 0; i < k; i++)
    h.D[order[i]] = 4 - (order[i] == 1);
  for (int e : {1, 3, 13, 14, 45, 16})
    h.move(e / 10, e % 10, 0);
  bool found = h.win();
  printf("demands %d candidate %d calls %llu new %llu seconds %.2f\n", k, found,
         (unsigned long long)cc, (unsigned long long)cn,
         double(clock()) / CLOCKS_PER_SEC);
}

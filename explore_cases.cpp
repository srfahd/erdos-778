// Optional experiment on the five unresolved branches, not used as a proof.
// Run one case per process. Arguments: interruption index 0..4 and horizon 1..16.
// 0 = k1 AB, 1 = k2 AB, 2 = k2 AC, 3 = k2 AA, 4 = k3 AA.
// The initial removed pair already guarantees a witness at -2 or below.
#define main star_cases_main
#include "star_cases.cpp"
#undef main

int main(int argc, char **argv) {
  if (argc != 3 || !argv[1][0] || argv[1][1])
    return 2;
  int index = argv[1][0] - '0';
  LIMIT = atoi(argv[2]);
  if (index < 0 || index > 4 || LIMIT < 1 || LIMIT > 16)
    return 2;
  pair_credit = true;
  for (auto r : cases) {
    if (!r.limited || index-- != 0)
      continue;
    // The pair is the just-claimed blue edge. Both endpoints were
    // untouched by the red interruption, with identical free rows.
    // In all five cases their prior scores sum to zero or less.
    if (!check(r))
      printf("No certificate at this horizon. The outcome is undetermined by this search.\n");
    return 0;
  }
  return 2;
}

# Order twenty and commitments of arbitrary bounded size

Erdős Problem a Day acknowledged receipt under [wv5a5f](https://erdosproblemaday.com/submission/wv5a5f) on 23 December 2026.

**Review of 23 December** · PARTIAL. The reviewer ran part of the checks and read the reductions. Some long computations remain unverified externally.

[The requested list of terminal games](k20games.md) gives the 254 inputs with their sizes and requirements.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [win20.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/win20.md)
* [check20.sh](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/check20.sh)
* [mark16.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/mark16.md)
* [center14.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/center14.md)
* [doublecenter.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/doublecenter.md)
* [mobile.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/mobile.md)
* [hseven.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/hseven.md)
* [diamond12.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/diamond12.md)
* [checkcenters.sh](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/checkcenters.sh)
* [finish10.cpp](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/finish10.cpp)
* [groups.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/groups.md)
* [growinglog.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/growinglog.md)
* [fixedblocks.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/fixedblocks.md)
* [broadgroups.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/broadgroups.md)
* [fouractive.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/fouractive.md)
* [fouractive.cpp](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/fouractive.cpp)
* [thirdmargin.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/thirdmargin.md)
* [eightfinish.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/eightfinish.md)
* [eightgap.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/eightgap.md)
* [chargefive.md](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/chargefive.md)
* [checkgroups.sh](https://github.com/srfahd/erdos-778/blob/28150377b90b1e9ffbd2c059e3d1c9bf11091264/checkgroups.sh)

## Text sent

Erdős 778(iii), partial result. Bob wins the maximum-degree game on twenty vertices. A separate theorem extends the obstruction to early group commitments to all bounded group sizes.

On K_n Alice starts and the players alternately claim single unclaimed edges in red and blue until the board is full. Bob needs his maximum degree to be at least Alice's. For the signed scores d = red degree minus blue degree this is equivalent to max d + min d ≤ 0. See Malekshahian and Spiro, arXiv:2410.18304, and Cambie and Provoost, arXiv:2505.03497, Conjecture 7. The earlier order eighteen and nineteen results are in submission yajjvd. The reduction in vqh3bh left order twenty conditional.

1. Unconditional result for K20. See win20.md. On sixteen vertices Alice can even have an initial bonus of two at a specified vertex in the signed comparison. Bob answers her first move with a fresh spoke from that vertex. The proof reduces the marked game to two interruptions on fourteen, with Bob to move in each. Our four-vertex transfer then gives the ordinary game on twenty.

The reductions include a bound on twelve with four preplayed red edges of maximum degree three, covering the diamond that can arise on a fifth red move. At one interruption we keep two crossings to an outside pair available as moves until we know how two red leaf edges intersect. A second device alternates a leaf between two centers. Repetition strictly increases the number of common leaves. The final strategies on ten vertices can select a target vertex or pair during play. The required commitments, responses to all earlier red choices and subsequent degree requirements are checked by a separate reader.

Use sh check20.sh in the repository with Python 3.10+, assertions enabled and a C++17 compiler supporting unsigned 128-bit integers. Run groups separately with the arguments tables, limits, links, centers and earlier. The older checks include long computations. The seven cases with two free crossings verified 104,561,295 red choices, counting repetitions. The six cases with seven occupied spokes verified 196,151,932. The largest of the eight new adaptive strategies on ten in our run had 83,366 red choices before commitment and 114,611,251 checked replies afterwards.

2. General result for restricted strategies. See groups.md and growinglog.md. A commitment fixes disjoint groups during play, promising a nonpositive final sum on every group against all continuations. Bob may choose the groups adaptively and continue to change his moves. For every fixed maximum group size s and fixed number k of vertices allowed outside, Alice can prevent a commitment compatible with winning the game for a quadratic number of moves in the worst case. The bound also holds in the form n^(2−o(1))/(k+1) for s=o(log n/log log n) and k≤n^(1−η) with fixed η>0.

This extends the mixture of sizes 1 through 7 from vqh3bh. In that special case the delay improves to at least (1−o(1)) n²/(140k+672) moves of both colors for k=o(n). To treat larger groups we use tournaments among untouched groups, a test on four retained vertices per side of a crossing and two ways of controlling the other vertices. Discrete convexity works with an explicit cubic bound on the tournament depth as a function of size b. A second construction sets pairs aside and gives depth O(b log b). Run sh checkgroups.sh for the finite checks. The notes distinguish the exhaustive checks from illustrative computations.

These results leave the all-orders conjecture open. I offer the proofs and code for review without a claim of priority.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, experiments and code. Separate agents reviewed the arguments adversarially, checked reductions and replicated finite checks. No human or proof-assistant verification is claimed. Individual reviewers did not repeat all long calculations.

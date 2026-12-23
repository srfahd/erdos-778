# Projecting the comparison and reversing the compulsory move

Erdős Problem a Day acknowledged receipt under [yjdak6](https://erdosproblemaday.com/submission/yjdak6) on 23 December 2026.

**Review of 23 December** · PARTIAL. The reviewer checked finite results and left the analytic projection bounds unverified.

Submitted as a partial result on problem 778 by Fahd AfwAllah with consent to publish. The contact email is omitted here.

## Links sent

* [prefixes.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/prefixes.md)
* [layerprojection.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/layerprojection.md)
* [layerpeaks.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/layerpeaks.md)
* [peakprojection.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/peakprojection.md)
* [flowprojection.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/flowprojection.md)
* [lowprojection.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/lowprojection.md)
* [sharpenstar.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/sharpenstar.md)
* [starrace.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/starrace.md)
* [switchpeaks.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/switchpeaks.md)
* [forcedswitch.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/forcedswitch.md)
* [forcedswitch.py](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/forcedswitch.py)
* [peakintersection.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/peakintersection.md)
* [secondintersection.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/secondintersection.md)
* [peakintersection.py](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/peakintersection.py)
* [nobluezero.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/nobluezero.md)
* [noleaves.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/noleaves.md)
* [lastsix.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/lastsix.md)
* [lastsix.py](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/lastsix.py)
* [incidence.md](https://github.com/srfahd/erdos-778/blob/3c886a0c4ef493c3f20642f4eb7b28c7cd31b905/incidence.md)

## Text sent

Erdős 778(iii), partial results. The main guide is prefixes.md. Alice opens and the players alternately claim single edges of K_n. Bob wins ties in the final maximum-degree comparison. Put d_i = red degree minus blue degree at i, t = total moves so far, M = max |d_i|. Let D_n be the maximum final excess (own degree minus opposing degree at a vertex) guaranteed by a first player aiming only at that objective, against an opponent minimizing it.

1. An exact smaller game. Set P = {i : |d_i| ≥ D_n}, p = |P| and E = (t+1)^(1/3) log(n+1). For an absolute C, if M > D_n + 2p + CE, the winner is exactly the winner of the following game on P. Keep the scores, free internal edges and next player. Give one extra singleton move at each retained vertex with an odd number of free edges to the complement. At the end test max d + min d only on P. Alice needs this sum positive. The winner can force a witness in P, a vertex beating every opposing degree (allowing ties for Bob). We have p ≤ 2t/D_n. Conversely, if M < D_n − 3s − CE neither side can name s candidates or fewer and guarantee a witness on that list even if the choice among them is deferred to the end. See layerprojection.md for the two proofs and peakprojection.md for an elementary version with explicit constants.

The key estimate is a bound O(√h log^(3/2)(n+1)) on a player's maximum excess on any n-vertex graph with a vertex cover of size h, imposed by the other player. In the bipartite part each column can be promoted repeatedly, and a response in an earlier column can still pay a row in a later layer. This keeps choices nested. See layerpeaks.md. The approach builds on our earlier estimates of degree excess during play. For background on the degree game see Beck, Combinatorial Games, Section 16.

2. At every sufficiently large order two histories with the same labeled degrees of both colors can have opposite winners after just 2D_(n−2)+8 moves. Moreover, for either player to move, two winning positions with identical labeled degrees can have the same two particular edges still available, yet reverse which one is the unique winning move. They differ by one switch of the opponent's edges and use at most 6D_n+83 moves. These are reachable positions. No assertion is made that they are forceable. The unique-move example reduces to four vertices after any possible first move. Run python3 -B forcedswitch.py.

3. The guide also gives a threshold for winning at the center of a star opening and a pairwise intersection restriction on the tight maximum degrees in hypothetical Alice strategies. Run python3 -B peakintersection.py for the five-move extension.

4. In the separate residual game for a transfer between orders (incidence.md), where strict second-player play by Bob coexists with prevention of a heavy result by Alice as second player, every active vertex with free degree l and score s satisfies |s| ≤ l−2 whenever at least six edges remain. The proof in nobluezero.md compares the last four moves of two plays that need not have the same blue order. A complementary six-move classification is checked by python3 -B lastsix.py.

These are partial results toward the question studied by Malekshahian and Spiro (arXiv:2410.18304) and the conjecture of Cambie and Provoost (arXiv:2505.03497, Conjecture 7). The winner from the empty board for general n remains open here. No priority claim is intended.

## AI disclosure sent

OpenAI Codex (GPT-6) and its agents developed the proofs, code and experiments and reviewed the arguments adversarially. We checked the public archive, repeated the three Python checks there and checked the three subsequent rendering corrections. No human or proof-assistant verification is claimed.

# Independent coverage audit for seventeen

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

This [second implementation](audit17.py) checks the strategy tables of the [order-seventeen proof](win17.md). It was written for the [request for a separate coverage test](SUBMISSION17.md). It uses the same five finite proofs P11, W, M, D and J as the original check. The binary continuations are still verified by the existing certificate readers.

Run with Python 3.10 or later and assertions enabled.

```sh
python3 -B audit17.py
python3 -B reject17.py
sh check17.sh win
```

The first command is the independent check. The [second](reject17.py) tests eight deliberate corruptions on temporary copies. The third is the original complete check, including the certificates.

## Scope and counts

A node is a representative position with Red next. A legal red counts once at that node, before multiplying by the number of ways to reach it. Each row represents one class of red choices. The two pending edges of N13 and all 78 clique choices there are handled directly, so that node adds 80 choices and no table rows.

| Part | Nodes | Legal reds | Rows |
| --- | ---: | ---: | ---: |
| Entire opening, including all 136 first edges | 27 | 2,895 | 386 |
| Of these, the branch after 46/16 | 15 | 1,391 | 241 |
| Auxiliary reductions | 10 | 739 | 27 |

In the 46 branch, 14 rows lead to the other nodes, giving 227 terminal lines. The audit also checks the five possible round counts before a first interruption of the marked eleven, with 30 legal red spokes and 225 possible interrupting edges. These interruptions use 23 rows.

Multiplying at each step by the number of legal red choices represented by a continuation gives 19,785,487,536 labeled opening histories. This counts only moves in the active game up to the handoff to an auxiliary or certified game. It excludes any interleaving of already assigned splits. The count is a consequence of the coverage check.

## How the check works

The code imports no program from this repository. It reads the table literals of [close17.py](close17.py), [after15.py](after15.py), [after16.py](after16.py), the raw [46 table](reply46.txt) and the 23 initial interruption records of [replay15.cpp](replay15.cpp) as text. It applies the final choices 46/16 and 78/19. The incident opening and the smaller reductions are encoded directly from the [auxiliary proof](q13.md) and [the nine-vertex preloads](preload.md).

**Coverage.** Start with the entire set of legal edges. For each one find the unique matching row and construct a bijection of *all* live vertices carrying its red edge to the chosen one. Verify that every score and the entire set of free edges are invariant under this bijection. Play the transported red and blue moves, deleting each from the free set. After any withdrawals, invert the bijection. All copies leading to a given continuation must produce exactly the same scores and free graph in its coordinates. Every row must be used. This permits induction on the tables even if previous colors differ.

**Withdrawals.** Build actual move lists for all pairs removed on a line. Each common free neighbor gives one split. For exceptional links respect each coded reservation in the 46 table. For the other tables try the possible reservations. Match an available internal edge to one remaining exceptional link when possible. Concede unpaired moves. Then check in one step that the lists and the residual clique moves partition the entire free edge set.

For a removed pair or individual survivor $C$, let $w_C(e)$ count endpoints of edge $e$ in $C$. The charge for a split of $e,f$ is
```math
 |w_C(e)-w_C(f)|.
```
A concession costs $w_C(e)$. Add the charges directly to the scores before withdrawal. Require each removed sum to be nonpositive and compare surviving scores and free edges with the target. Thus intermediate withdrawal totals in the other readers need not be trusted. At a small named terminal, enumerate permutations of all labels of nonzero score or missing-edge incidence and compare complete profiles. The other vertices are interchangeable.

**Deferred edges.** If two edges are left for N13, they must touch the same removed pair once each and end respectively at the only positive and only negative survivor, scoring one and minus one. Opposite colors give zero total contribution to the removed sum. Check both choices of an initial pending edge, including the shifted continuation, and every initial clique edge. If the clique edge joins the two special vertices, Bob uses the pending edge to the positive vertex and concedes the other. In the remaining clique cases he joins the two special vertices and withdraws them. The same split lists work in both orientations of the pending edges, since at most one unmatched crossing remains and their internal edge has been used.

**Final branch.** After 78/19, rebuild the equal-incidence lists by grouping moves by their two endpoint coordinates. Include the two exceptional splits of [the proof](final17.md), reserving the free clique edge from 7 to a fresh vertex. Check the partition and all charges for the resulting 43 splits. The residual nine must have the two specified edges missing and scores bounded by W.

**Inputs from the certificates.** The audit checks that QX follows by one spoke round in P11 and that T9 occurs at its first AB interruption. The P11 check maps every red spoke to a canonical next round, tests every red leaf edge against the table of replies and removals, and checks the split-star position. The separate readers verify the strategies from those resulting certificate roots and the four nine-vertex preloads. Q9 is covered by giving Red another edge. P9 and its one-round continuation use W or M with a weakly lower score at the blue leaf. Finally, the program requires all reductions to close by induction from the verified inputs, excluding circular dependencies.

## Running against the original submission

To audit just the input data from the [submitted revision](https://github.com/srfahd/erdos-778/tree/4032ef1811ea4f68dd0541d81cddd1ce73a117d6), run these commands from the current repository.

```sh
set -eu
rev=4032ef1811ea4f68dd0541d81cddd1ce73a117d6
work=$(mktemp -d)
git archive "$rev" close17.py after15.py after16.py reply46.txt replay15.cpp | tar -xf - -C "$work"
python3 -B audit17.py "$work" > "$work/submitted"
python3 -B audit17.py > "$work/current"
cmp "$work/submitted" "$work/current"
python3 -B reject17.py "$work"
```

The two reports were identical in our run. The eight rejection tests succeeded on both sets of files.

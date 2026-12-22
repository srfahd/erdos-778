# Interruptions at both ends of the first edge

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778) let Alice open with $xy$. Call the other $m=n-2$ vertices leaves and the edges from the two centers $x,y$ to the leaves spokes. An interruption is a red edge between leaves while at least one spoke is still free.

**Theorem.** For every $n\ge6$, Bob can win if Alice interrupts at most once. Alice may switch between the two centers arbitrarily. Play after the last spoke is unrestricted. This is a different hypothesis from [two interruptions of a single star](two_even.md).

## Spokes and timing

Fix an involution $p$ on the leaves with at most one fixed vertex. At each center separately pair the two spokes going to each two-element orbit. If there is a fixed leaf, pair its two spokes together. Ensure that each spoke pair splits in color.

Bob starts by taking any spoke. Whenever Alice takes a spoke in a fresh pair, Bob takes its mate. If she takes the mate of Bob's unmatched spoke, he opens another fresh pair unless all spokes are taken. Thus until an interruption there is one blue spoke awaiting its red mate at each Alice turn.

Write $d$ for red degree minus blue degree. At the centers the final signed degrees are $1,1$ for even $n$ and $0,2$ in either order for odd $n$. On any pair of leaves the spoke contributions are $t,-t$ where $t$ is zero or $\pm2$. At a fixed leaf the contribution is zero.

If the interruption $uv$ is not the internal edge of a pair of leaves, take its image under $p$. Keep splitting the spokes. The same rule allows arbitrarily many interruptions if **none** is internal to a pair, since whenever an edge is occupied its image is occupied too after the reply. The last spoke is red and Bob then moves first on the remaining leaf board. The free graph is invariant under $p$ and the scores reverse under it, including in the case of no interruptions. In odd order the internal edges of at least two leaf pairs are still free.

For the rest assume the unique interruption $uv$ joins two partners. **Bob can defer the reply on the leaves until he knows all the eventual spoke signs.** If there is a fresh spoke pair, he opens one, leaving two blue spokes awaiting red mates. On a fresh pair played by Alice answer with its mate. When Alice takes one of the pending red mates, replace it by opening a fresh pair if possible. All subsequent Alice moves are spokes until they run out. Thus Bob reaches his turn with just one pending spoke and no fresh pair. This also covers an interruption when just that one spoke was left.

The remaining spoke will be red. Bob makes his deferred move on the leaves, Alice takes the last spoke, and Bob plays again. We may choose **two consecutive blue edges on the leaves** with full knowledge of the final spoke signs.

## The comparison on the remaining board

Put $F(d)=\max d+\min d$ on any specified set of at least two vertices. We use three elementary facts from the [single-center proof](starinterrupt.md).

* If a permutation preserves the free board and reverses the initial scores, Bob as first player can guarantee $F\le0$ by strategy stealing.
* Increasing one score by two increases $F$ by at most two.
* A first player Bob who can force $F\le0$ can also exclude a final vector of all zeros when there are at least two moves left. At the final two moves, or final three on an odd board, if some completion with the required numbers of each color gives all zeros, take its red edge in blue. This exchanges the colors on two distinct edges and yields maximum two and minimum minus two.

We will ensure $F\le0$ on the last group of leaves still being played. In odd order we also ensure a minimum of at most $-2$ there. In even order the final scores are odd so a minimum of at most $-1$ is automatic. This covers the two centers. Any additional pair withdrawn with nonpositive final sum also has its positive scores covered by its own negative scores.

The case of no internal interruption therefore follows already, using the last exchange in odd order. Suppose now the only interruption was internal. If another leaf pair has the same absolute spoke contributions as the interrupted pair, use its internal edge as the deferred blue move. Interchange the two pairs matching opposite spoke scores. The red and blue internal edges cancel under the interchange. Use $p$ elsewhere. Bob plays first on the remaining leaf game, which now has the required symmetry and at least four free edges.

## The two unmatched cases

All labels below except the centers denote leaves. All scores listed before playing $uv$ are spoke contributions. In each case use a comparison game $G$ on a **complete graph on $m-2$ leaves**, Alice to move with specified initial scores, and Bob aiming for $F\le0$. These initial scores are symmetric as a multiset under sign reversal. We need not determine the winner.

1. The scores on $u,v$ are $2,-2$ respectively, with all other leaves zero. Choose distinct other leaves $w,z$. In $G$ every score is zero.
2. The scores on $u,v$ are both zero and all other leaves are equally divided between $2$ and $-2$ except for at most one fixed leaf of score zero. Choose $w,z$ of scores $2,-2$ respectively. In $G$ use the multiset of scores on all leaves except $u,v$.

### If Bob wins G as second player

In **both** cases take $uw$ and $wz$ in blue. Withdraw $u,w$. Their scores so far sum to zero. Split $vw$ with $uz$. For every other remaining leaf $i$ split $ui$ with $wi$. In each split Bob answers the first move with its mate. These splits give the withdrawn pair sum zero on completion.

On the surviving leaves, the scores of $v,z$ before the splits are $-1,-1$ in the first case and $1,-3$ in the second. Thus the split adds opposite signs and gives upper bounds $0,0$ or $2,-2$ respectively. All other surviving scores are unchanged. This is precisely domination by $G$, with one of the two bounds strict by two. Alice moves next on the free board. Use the second-player win on $G$, interleaving it with the splits. The one strict decrease rules out all zeros on the surviving leaves, since otherwise the comparison scores would have one two and all others zero.

### If Alice wins G as first player

Use the deferred blue move $uw$ in the first case and $uz$ in the second. Denote by $q$ its endpoint other than $u$. Withdraw $v,q$. Their scores so far sum to $-2$ in either case. Concede their internal edge $vq$ to red. Both their edges to $u$ are already played. For each other surviving leaf $i$ split $vi$ with $qi$. This ensures a nonpositive final sum for the pair.

Bob's next move starts the surviving clique. In case 1 the initial scores on it are zero except for $u$ of score two. In case 2 they agree with the multiset of $G$ except that the removed $-2$ at $z$ is replaced by zero at $u$. Each is obtained from $G$ by increasing a single score by two. The strict first-player win of Alice on $G$ gives Bob a strict first-player win on the same initial scores by reversing colors and permuting the labels. A strict win gives $F\le-2$ since the final scores have common parity. Restoring the two points gives $F\le0$. In odd order use the last exchange on this increased game to rule out all zeros. There are at least three surviving vertices in odd order.

In both branches use the [spare-edge simulation](adaptive.md#1-a-stronger-game) if Alice plays a conceded edge or if a part of the strategy runs out of replies. Extra blue moves can only decrease scores. This completes the proof.

## Checks and the failed direct comparison

In the two unmatched cases simply exchanging the interrupted pair with a different pair fails. On the four affected vertices after playing the two internal edges, the scores up to order are $3,-1,-1,-1$ or $1,1,1,-3$. For every permutation preserving those two edges the two largest entries of the vector added to its permuted copy sum to at least four. Thus even the [comparison allowing two points](two_even.md) does not give the result by that choice. With more leaves the four vertices are still invariant as a set.

Run `python3 -B double.py` for [illustrative checks](double.py) of the timing, both withdrawals, the comparison scores and the failed direct comparison. The proof for all orders is independent of the program.

# Pairwise intersecting interruptions

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

For [Erdős 778(iii)](https://www.erdosproblems.com/778), answer the initial red edge $xy$ by blue $xz$ with $z$ fresh. Call the other vertices leaves. The interruptions are the red moves between leaves while some edge at $x$ is free.

**Theorem.** For $n\ge7$, Bob wins if every two interruptions meet. The number of interruptions is unrestricted. Once the star at $x$ fills there are no restrictions.

After two interruptions $vu,vw$, every further one must meet $v$ or be $uw$. If $uw$ occurs the interruptions are exactly the three sides of the triangle. Thus the family consists of edges through one leaf, which need not be specified in advance, or the triangle. We first give the strategy along a star and then treat a possible change into a triangle on the third interruption.

## A common leaf

Odd order follows from [the hub theorem](hub.md). Here is a different timing rule in even order that removes the remaining danger of an interruption between partners.

Use the [even-order assignment and spoke rules](matching_star.md) with $m=n-1$ leaves. Set $k=(m-3)/2$. The first interruption assigns four leaves in two pairs. Even in a shortage the image of the red edge is determined. If there is a second interruption it identifies the common leaf $v$. Every further interruption meets $v$ and thus consumes at most two new leaves. A three-leaf pool is never exhausted by two new endpoints.

**At every ordinary interruption give priority to settling two undecided signs.** Open a split with one spoke blue and promise the other positive. Give priority to settling an ambiguous block. One can arise only on the first interruption, so the mate $v'$ is known by the time the hub is identified. If no split is available, use two undecided pool leaves in the same manner whenever possible. A sole undecided leaf left in the pool is promised positive in the usual normalization. Record the required blue image as a debt. If all signs are already settled, pay an image instead, unless stopping below.

The first image is disjoint from the first red edge and hence protected even before $v$ is known. Every later interruption $vu$ with $u\ne v'$ has image $v'u'$ avoiding $v$. All these targets are therefore protected while a spoke remains free. Distinct images remain distinct. The only possible fixed interruption is $vv'$.

If $vv'$ occurs while the pool is nonempty, use the usual fixed-edge response. Select a positive fixed point $q$ from the pool, promising it positive if necessary, and take $vq$ blue. The free image $v'q$ is protected. No new fixed interruption is possible, since every interruption must be at $v$ and the remaining even pool can never have two new endpoints on an interruption. Use the [ordinary timing and single-correction proof](one_repeat.md#timing) from now on.

Suppose instead there is no such fixed interruption before the pool has a single leaf $q$. To reach this size at least $k$ earlier interruptions were necessary, since $t\ge1$ interruptions assign at most $4+2(t-1)=2t+2$ leaves. Initially there are $m-2=2k+1$ undecided spokes. Each interruption has settled at least two signs as long as two remain. If the count ever reaches one the last undecided sign is in the pool and is promised positive. Consequently **all signs are decided before $q$ is used.**

On the interruption $vq$ stop before Bob replies. Set $q$ fixed and include $v'q$ in the unpaid blue targets. Let $D$ be their number. The intended spoke imbalance is one and its actual value on this Bob turn is $1-D$ by counting turns. There are exactly $D$ promised red spokes free. All targets are protected. Start the remaining leaf game immediately, provisionally counting the promises red and the debts blue. Answer every real promised spoke by paying a debt. The [virtual completion rule](even_free.md#if-hb-becomes-red) applies even if the leaf game runs out before the spokes. In particular the last promised spoke pays the last debt before any unprotected red move.

Bob is first on a leaf board with a score-reversing involution apart from one point at $q$. The [usual symmetry and parity argument](matching_star.md#the-remaining-game) gives the nonpositive comparison, covering the center as well. The edge $vv'$ is now a move of that unrestricted leaf game, so Alice may take it at any time.

If the pool never empties and $vv'$ is never used, the same comparison applies at ordinary completion. All arguments concern an arbitrary legal history and do not require knowing the last interruption in advance.

## Closing a triangle

Suppose now that the third interruption is $uw$ after $vu,vw$. No fourth interruption can meet all three. Every partner needed in this triangle was assigned in the first two interruptions. If the second interruption was within a still ambiguous block, the two possible assignments make it fixed or nonfixed, and the prescribed choice was nonfixed. Otherwise its new endpoint, if any, received a partner outside that block. Thus whether the triangle contains a pair of partners is already determined. In even order the virtual stopping rule has not intervened, since the first move used just four leaves and there were at least seven. In odd order the preventive move from [the hub argument](hub.md#the-preventive-move) could not have been played, because its two red spokes go to the ends of the already blue special edge.

When no two triangle vertices are partners, all three ordinary images are distinct and avoid the triangle. Keep them all as targets and use the ordinary timing rule. When a pair of partners occurs, the red edge joining them is fixed. The other two red edges have ordinary images, both going to the mate of the third vertex of the triangle. There is only one fixed edge. The first interruption was nonfixed.

In even order a fixed edge on the second interruption has already received a correction to a new positive fixed point, outside the triangle. Its image is still free. If the fixed edge appears on the third interruption, choose the positive fixed point now and take a link from one endpoint to this fixed point. The pool is nonempty because only the two pairs containing the triangle have been assigned. A correction from either endpoint works. The two other ordinary images are unaffected.

In odd order if the triangle misses the special pair, the same argument works with a link to the special pair. If it meets that pair, only the unpaired third vertex of the triangle can belong to it, because the special internal edge is blue. In this case make an ordinary pair on two unused pool leaves, by opposite signs or a split. There are at least two such leaves since only the special pair and the pair on the fixed edge have been assigned. Use a link from one endpoint of the fixed edge to a member of the new pair as the correction, taking it immediately.

In the last case an earlier correction, if any, was made after the second interruption on a fixed edge $vv'$. It joined $v$ to the special member other than the first red neighbor $u$. This earlier correction is **exactly the ordinary image** of the new red $v'u$. Retain it as a paid target. Thus even when Alice takes that correction's intended free image, all blue payments are consistent and have the correct count. The new correction has its free image at the opposite member of the new pair. The [single-correction comparison](one_repeat.md#comparison) only uses the two opposite-score partners of the correction endpoint after accounting for the special blue edge. It works for the new ordinary pair as well.

After this last interruption all outstanding targets are protected. The same timing arguments now fill the spokes and pay the debts. Bob starts the leaf comparison, which proves the theorem.

## Checks

Run `python3 -B pure.py` with [the hub simulator](hub.py) and [the even-order simulator](even_free.py). The [test](pure.py) checks 6,091 distinct nonterminal states at order seven and 31,529 at order eight. The 4,069 and 30,165 transitions to terminal comparisons include 548 and 2,264 triangle cases respectively. A further 2,400 sampled plays cover orders nine through 24.

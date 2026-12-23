# Four interruptions with one possible graph left

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [two-center game](doublethree.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The centers are the endpoints of Alice's first edge and the $m=n-2$ other vertices are leaves. An interruption is a red edge between leaves while any spoke at either center remains.

**Theorem.** For $n\ge18$ Bob may choose any pairing of the leaves with one singleton allowed for odd $m$. He can win if there are at most four interruptions, except possibly when they form a triangle with a pendant edge and **two of the interruptions join partners**. In particular four disjoint interruptions are covered. The theorem has no restriction after the spokes fill. For smaller orders down to four the [ordinary wins](win18.md) already cover all plays.

[The extension](allfour.md) handles the remaining graph by choosing the signs of both ends of a correction and comparing different blue payments. This earlier reduction is a computer-assisted partial result. The fourth interruption sometimes requires a change in the permutation used for the final comparison.

## Timing

Use the [two-center spoke rule](doublehub.md), with involution $p$ and fixed edges joining partners. The contribution $s_i$ from the two spokes at leaf $i$ is $-2,0$ or $2$, opposite at partners, zero at a singleton. The centers finish at $1,1$ for even $m$ or $0,2$ in either order for odd $m$.

Apply the [three-interruption policy](doublethree.md) on the first three interruptions, using the choices in [the checker](doublefour.py). In particular when starting or renewing a single correction, use a previously untouched partner pair for its far end. One exception to immediate payment will let Bob orient the third correction. With the notation of that proof, suppose the first three fixed edges are $aa',bb',cc'$ with corrections $aw,a'b$ before the third. Suppose $w$ is outside all three pairs. We want the last correction $b'c$ to have $s_c\ge0$ if the fourth interruption is also fixed.

When both spoke pairs at $c,c'$ have been opened, the future signs are already known. Use the endpoint with nonnegative contribution. Otherwise in place of paying the correction now, open an intact spoke pair there in blue, choosing the mate to favor $c$. This guarantees at least one red spoke at $c$. Keep the correction pending. If a fourth interruption takes $b'c$, choose $b'c'$ as third correction instead. Such a fourth interruption is nonfixed and the sign condition will not be needed. It is the only possible conflict with that payment. Apply the fourth rule on the board counting the chosen third payment as already made.

A fourth reply may itself be delayed until all spoke signs are known. To see the timing explicitly, maintain one more outstanding red spoke mate than unpaid blue leaf moves. Initially both counts are one and zero respectively. When delaying a reply, open a fresh spoke pair, increasing both counts by one. Answer an ordinary red spoke on an intact pair by its mate. On a red outstanding mate open another intact spoke pair if there is one. If none is left, pay a pending leaf move if any. If no such payment is needed, the last spoke is complete and Bob starts the remaining leaf game. At an interruption with no intact spoke pair, all signs are known and Bob can pay immediately. Whenever a fourth interruption occurs with the third correction unpaid, one may pay the third and leave just the fourth pending. All unpaid moves are safe after four interruptions.

## Comparison test

Let $H$ be the occupied leaf edges and $d$ the leaf scores after all spokes and payments. For a permutation $q$ of the leaves, relabel the second of two boards by $q$. Match common free edges identically. Match the remaining free edges of the first board, $q(H)\setminus H$, bijectively to $H\setminus q(H)$. Start the sum vector at $d+q(d)$. For every such match $e\to f$ add the incidence vector of $e$ minus that of $f$ in either sign. One sign may be prescribed positive.

The test accepts if for some such bijection and prescribed sign, every outcome has sum of positive coordinates at most two. This bounds the sum of the two largest entries by two. The [linked play argument](doublethree.md#comparing-the-two-plays) applies since Red can prescribe a first opening if she can win strictly as second player. Thus Bob can force a nonpositive comparison on the remaining leaves. The [last exchange](starinterrupt.md#signed-symmetry-and-terminal-exchanges) is available because at least $\binom{m}{2}-8$ edges remain. This covers the centers as well.

## Finite reduction

The reader `doublefour.py` tries $p$ first, for which the spoke contribution cancels. On an ordinary fourth interruption take its image, preserving the previous test since the two free edges were matched identically after relabeling. For all other fourth moves try the images of outstanding corrections and edges among endpoints of listed fixed edges together with one fresh leaf in a pair. The first reply passing the comparison works.

It suffices to do this at $m=16,17$. Each red interruption and its blue payment use at most two previously untouched partner pairs in total through the first three rounds. An ordinary edge between new pairs and a new fixed edge with a correction to a fresh pair can both attain this bound. When choosing the fourth response after a fixed move or a capture at most one pair has been added by that move. Thus eight pairs suffice to represent any red choice and all required fresh blue endpoints. A singleton is represented separately at seventeen. At a red turn keep all pairs already touched by leaf play, and name unused pairs so that at most the first two are needed for the red move. Use the first endpoint for a single new endpoint, both for a fixed edge, and the first endpoints of the first two pairs if two new pairs occur. This is exactly `reps`. These relabelings respect the partner map. Prior signs on the spokes need not match because all signs are allowed in the check, with just the stated restriction on $c$.

After excluding only fourth choices with degree sequence $3,2,2,1$ on their support and two fixed red edges, two tables suffice in the remaining cases. Each table uses red edges 01, 23, 45, 67, with consecutive pairs starting at even labels as partners. Each line gives a string encoding $s_0,s_2,\ldots$ by digits 0,1,2 meaning $-2,0,2$ respectively, then the blue move, then the permutation $q$ by its images in order. Extend $q$ by $p$ everywhere outside the table. Every occupied leaf edge is inside the table and every other paired contribution cancels.

* With blue 02, 14, 35 the [eight-leaf table](links3.txt) handles all 81 strings.
* With blue 02, 14, 38 the [ten-leaf table](links5.txt) handles 242 of the 243 strings. The missing string `21010` requires $s_4=-2$. The reader checks a relabeling in which the third fixed edge was 45 and the third correction was 14. Its other endpoint 1 belongs to the second fixed pair and the first correction reaches 8 outside the three pairs. Because all four red edges are fixed, the timing rule gives $s_4\ge0$.

Run `python3 -B doublefour.py` with assertions enabled. It verifies all sign strings in the two files, the move sets and the comparison including all unprescribed signs. The fourth-move counts are representatives per previous history and include both choices of the third correction when allowed.

| Leaves | Ordinary | Other replies using $p$ | Eight-leaf table | Ten-leaf table | Excluded |
| --- | ---: | ---: | ---: | ---: | ---: |
| 16 | 9,011 | 1,695 | 1 | 2 | 24 |
| 17 | 21,044 | 3,293 | 1 | 2 | 24 |

The exclusions are limits of this proof. None establishes a win for Alice.

# Three early spokes defeat an independent core comparison

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [core-first notation](corefirst.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The core has $m=n-2$ leaves and $M=\binom m2$ edges. Bob opens on a prescribed core edge $b$ after red $xy$.

**Proposition.** Suppose $m\ge12$. Against any rule that answers every early red spoke immediately with a blue spoke, Alice can play **at most three** early spokes so that **some legal completion** of the core satisfying both the lexicographic comparison and the nonzero condition of [Section 1](corefirst.md#1-breaking-ties-on-the-core) allows her to force a win in the remaining spokes.

The early moves are all played immediately after $b$. The adverse core completion may depend on the replies. Alice cannot choose the blue core moves in the actual game. This obstruction only rules out a guarantee based on every favorable core outcome with immediate spoke responses. In particular it allows the [deferred reply](early2.md) and strategies adapting the core play to early spokes.

## Compatible core colorings

Write $k=\lfloor m/2\rfloor$. We need the following two constructions. Each uses $\lfloor M/2\rfloor$ red core edges avoiding $b$. Hence it can be realized by alternating red and blue in the core after the prescribed blue opening and the early spoke rounds. Each has a nonzero score vector whose sorted list is lexicographically at most its sorted negative.

**High scores at up to three specified leaves.** Use the [bipartite construction](corefirst.md#a-compatible-core) on parts of sizes $k,m-k$, putting the specified leaves and both ends of $b$ in the first part. Delete a matching of $\lceil k/2\rceil$ crossings avoiding the specified leaves, possible since $k-3\ge\lceil k/2\rceil$. The specified scores are $t$, with $t=1$ for even $m$ and $t=2$ for odd $m$. All scores are between $-t$ and $t$.

**Low scores at two specified leaves.** For even $m$ use the same construction but include both specified leaves in the first part among the vertices hit by the matching. They have score $-1$. There are equal numbers of both signs if $M$ is even and two more negatives otherwise.

For odd $m=2k+1$ put the two leaves and both ends of $b$ in the larger part $B$, and call the other part $A$. Start again with all crossings red.

* For even $k$, remove a matching of $k$ crossings hitting both specified leaves. Add a perfect matching within $A$. The scores are $2$ on $A$, $-2$ at the matched vertices of $B$ and zero at its remaining vertex.
* For odd $k$, remove one crossing at every vertex of $B$, meeting one vertex of $A$ twice and all others once. Add a two-edge path within $A$ centered at the twice-hit vertex, and a matching on the remaining $k-3$ vertices of $A$. All scores on $A$ are two and those on $B$ are minus two.

The two specified leaves thus have score $-2$. In the two cases the score sums are zero and minus two, giving exactly the required red edge counts. The blue opening is available in both cases.

## The first two replies

Alice plays at $x$ on a fresh row. If Bob completes it she plays at $x$ on a second fresh row. If he completes that too she stops playing spokes until the core is full.

If Bob ever fails to complete one of these rows, Alice immediately completes it herself and stops playing spokes after the reply. She has now doubled one row in red. At most two other rows contain any blue spokes without a red spoke. Use the high-score construction on all these leaves, including the doubled row.

The doubled leaf finishes at $t+2$. Every leaf with a blue-only row so far finishes at least $t-2$. Alice can split each untouched row with one spoke of each color, so the final leaf minimum is at least $-t$. Indeed the number of unclaimed spokes outside the untouched rows is zero or two. Pair those two if present. The player enforcing splits of this even board can start or respond, by [the usual rule](corefirst.md#2-finishing-with-all-rows-free). The centers have sum two at the end. Hence in each group the maximum plus minimum is strictly positive, giving Alice the win.

## When both replies complete the row

Use the low-score construction on the two completed rows. The centers have scores $3,-1$. Write $s=m-2$ for the number of untouched rows. The following table counts rows of positive and zero core score among them. Here $m$ is either $2k$ or $2k+1$.

| Residue of $m$ modulo four | First on spokes | Positive | Zero | Required red spokes at $x$ among the $s$ rows |
| --- | --- | ---: | ---: | ---: |
| 0 | Bob | $k$ | 0 | $k-1$ |
| 1 | Bob | $k$ | 1 | $k$ |
| 2 | Alice | $k-1$ | 0 | $k-1$ |
| 3 | Alice | $k$ | 0 | $k$ |

Alice can obtain the last column, equal to $\lceil s/2\rceil$, or double a positive row in red. Throughout, she keeps every negative row from receiving two blue spokes.

Whenever Bob opens a negative row she completes it immediately. Ignore these rounds. On her own turn, Alice opens at $x$ in a fresh positive row whenever one remains. Bob must close this threat, possibly after opening negative rows as above. If he plays anywhere else she completes her positive row in red. From then on she only needs to protect still untouched negative rows, by enforcing their splits. Reply to any blue opening in an untouched negative row with its mate. On any free turn Alice may take a spoke in a fresh negative row herself, which protects that row as well.

Thus the only positive row Alice can miss before starting these threats is a row Bob opens when he is first on the spokes, possibly after some negative rows. In this case leave the unfinished spoke in that row alone. Bob cannot use it during a threat. If there is a zero row available after the last threat has been closed, Alice can take its $x$ spoke. If Bob had opened the zero row first instead, all positive rows were available to her. These counts give the last column. After attaining the count she can maintain protection of all remaining negative rows by replying on their mates. On a free turn she can start any fresh negative row herself, which protects that row as well.

Every leaf finishes at least $-t$, including a possible zero leaf since then $t=2$. Doubling a positive gives a score $t+2$. Otherwise the center $x$ finishes at least three. In either case the maximum exceeds $t$, and if the minimum is at a center the opposite center already covers it strictly. This proves the proposition.

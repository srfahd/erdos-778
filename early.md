# One early spoke while playing the leaf clique first

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem for [Erdős 778(iii)](https://www.erdosproblems.com/778).** For every $n\ge5$, after Alice opens $xy$, Bob can prescribe any first blue edge among the other $m=n-2$ vertices and win if at most one red spoke at $x$ or $y$ is played before the clique on these $m$ leaves fills. All later play is unrestricted.

Use the [lexicographic strategy](corefirst.md). In particular Bob answers an early spoke by completing its row. With no early spoke the result is already proved there. Suppose there was one, say red at $x$. The centers now have signed scores $2,0$. The early leaf has its unchanged core score and no available spokes. The sum of leaf scores stays at its core value at the end, since the free rows have an even total number of spokes.

Let $M=\binom m2$ and let $t$ be the negative of the smallest core score. We have $t\ge1$, the largest core score is at most $t$, and the count of $+t$ is at most the count of $-t$. The remaining spokes start with Bob for even $M$ and Alice for odd $M$. The leaf scores sum to zero or minus two respectively. Each has the parity of $t$, which is that of $m-1$.

## Easy cases

For $t\ge4$ use the [early-row criterion](corefirst.md#3-allowing-early-rows) with $k=1$. The same criterion works for $t=3$ unless Alice starts on the spokes, no minimum was played early and the remaining counts of maxima and minima are equal. Indeed the only way the count $g$ of protected rows can exceed one is by reserving a minimum and then having an unmatched maximum. Here and below a maximum means a leaf of score $+t$.

For $t=2$, $m$ is odd. If the leaf sum is minus two, there is one more minimum than maximum before excluding the early row. Match all free maxima to minima. Also pair up all remaining free rows. Split both spokes by center in each pair of rows as in [Section 2](corefirst.md#2-finishing-with-all-rows-free). The centers stay at $2,0$. Any matched opposite pair covers itself, the other leaves finish at most two and the negative sum ensures some leaf finishes at most minus two.

If $t=2$ and the leaf sum is zero, Bob starts on the spokes. If no minimum was played early, match the free maxima to minima and pair the rest, opening with a blue spoke at a minimum so it cannot increase. If a minimum was played early it is already preserved. In that case there is one excess free maximum. Split that row by itself and also one leftover row by itself, starting with the blue $x$ spoke of the excess maximum. Pair all other rows as before. Both centers finish at most two since the two single rows together cannot increase the score of $x$. This again suffices.

For $t=1$ and even $M$, Bob starts on the spokes. The two signs are equally frequent in the core. Pair opposite signs among free rows, leaving a single row on which Bob prescribes the blue $x$ spoke. The centers finish at $1,1$ and the leaves outside opposite pairs have unchanged scores. A negative score exists by the leaf sum.

## Two small endings

Now Alice starts on the remaining spokes. In each of two cases retain three free rows and play a separate game on their six spokes. In addition to the two centers and the three leaves, include an immovable score of $t$ as an upper bound on all unpaired outside scores. Bob needs maximum plus minimum at most zero on this list. Thus the group supplies a minimum of at most $-t$, as well as covering any of its own scores exceeding $t$.

* For $t=1$, $m$ is two modulo four, hence at least six. Before excluding the early leaf the difference of the negative and positive counts is **two**. After excluding the early leaf there are either one or three more negatives than positives, and at least one free positive. Retain two negatives and a positive. Match all remaining positives with negatives and pair any two leftover negatives. These outside pairs have nonpositive sums when split by center.
* In the outstanding $t=3$ case, all minima and all maxima are still free since their remaining counts agree and no minimum was played early. Thus the early score was $1$ or $-1$. The remaining nonextreme scores sum to minus three or minus one, since the total was minus two. Retain one row of each score $-3,3,-1$. Pair the other extrema with their opposites and the remaining rows arbitrarily. In these last rows the initial scores are at most one and can increase by at most two.

The [six-edge check](early.py) verifies both games with Alice starting. Each outside split can be interleaved by answering on its mate. All groups have even length. This proves the theorem.

Run `python3 -B early.py` with assertions enabled.

# An obstruction even with extra blue moves on the core

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [three-spoke obstruction](earlylimit.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The following version also considers moving to the core in answer to early red spokes.

**Proposition.** Suppose $m=n-2\ge14$. Let Bob take a core edge after the opening $xy$. Alice can play a block of at most three consecutive red spokes, starting immediately. Bob may answer each by **any free edge**. After this block require both players to take only core edges until the core is full. For any Bob replies in the block, there exists a legal completion of the core with the following properties.

* The core scores are lexicographically favorable to Bob and nonzero.
* The actual core coloring can be obtained from one satisfying the same conditions with ordinary alternating core counts and the same blue edges prescribed during the opening and block, by changing only the necessary number of red core edges to blue.
* Alice then wins the remaining spokes against arbitrary replies.

This concerns independent use of a terminal comparison. The favorable completion is existential. Bob could control which completion occurs, or play more spokes in response to red core moves.

## Proof

Use the first two attempts in [the earlier construction](earlylimit.md#the-first-two-replies). If both red rows were immediately completed in blue, stop after the second. In this case the earlier proof applies without modification.

If Bob first fails to complete a row, Alice completes it herself and stops after Bob's reply. Call the doubled leaf $u$. Let $d$ be the number of blue core moves in the block, excluding Bob's opening. The case $d=0$ is the earlier argument. Otherwise $1\le d\le2$. Indeed if the deviation is on the first attempt there are just two replies, and if it is on the second the first reply completed a split. At most $2-d$ leaves other than $u$ have blue-only rows.

Let $T$ consist of $u$ and the leaves with blue-only rows. Then $|T|\le3-d$. Write $k=\lfloor m/2\rfloor\ge7$. Put all of $T$ and both ends of all $d+1$ prescribed blue edges in the part of size $k$ of the bipartite construction, using at most $5+d\le7$ places. Delete the matching of $\lceil k/2\rceil$ crossings avoiding $T$. The specified core edges are blue. This gives the ordinary alternating counts, with every score at $T$ equal to $t$, where $t=1$ for even $m$ and $t=2$ for odd $m$.

Alice starts the rest of the core. Hence Bob's number of core moves is
```math
 1+d+\lfloor(M-1-d)/2\rfloor.
```
Let $\epsilon$ be the excess over $\lceil M/2\rceil$. It is zero or one. If it exceeds it by one, change one more crossing to blue. Use endpoints missing the deleted matching, outside $T$. Such endpoints exist since $k-\lceil k/2\rceil\ge3$ and $|T|\le2$. The changed scores were one and one for even $m$, or two and zero for odd $m$. Neither falls below $-t$. The lexicographic comparison is preserved by the decrease. The required coloring is legal by playing out the remaining core edges in the corresponding alternating order.

After the spokes the doubled leaf has score $t+2$. Leaves in blue-only rows at the end of the block finish at least $t-2$. Alice can prevent two blue spokes on any untouched row by replying to a first blue spoke there with its mate. On any free turn she can start another such row herself. This works whichever player resumes spoke play. Thus every leaf finishes at least $-t$. Both centers together have score $2+2\epsilon$, since each additional blue core edge replaces a blue spoke by a red one. As before, each group has strictly positive maximum plus minimum. This proves the proposition.

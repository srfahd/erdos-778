# Leaving the first blue edge free in a three-vertex transfer

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider the [three-vertex transfer](degree.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The core has order $m$. A row is the three edges joining one core vertex to the three exterior vertices. All scores are red degree minus blue degree. Write $H,L$ for the largest and smallest final exterior scores.

A variant of the [independent exterior game](variable.md) could give Bob an additional blue move outside the core. Commit just after a blue move with the core **untouched**. Fix an edge $e$ inside the core. Use a strict first-player strategy on the core as if $e$ were already blue, while keeping the actual $e$ in the other game with the rows and exterior triangle. Alice is next in both games. Mark the two rows at the ends of $e$.

If the actual $e$ is blue, the row contributions to the simulated scores are unchanged. If it is red, add two to the contribution of each marked row. Call the resulting values the adjusted row scores. A sufficient goal for Bob is that every adjusted row score is at most one and that $H\le1$ or $H+L\le0$. Indeed a strict simulated Blue win gives a nonpositive comparison on the core after these adjustments and some score at most minus one.

**Proposition.** For every odd $m\ge7$, on $K_{m+3}$ Alice can prevent this plan, even if Bob chooses the time of commitment, the untouched core and $e$ after seeing the entire opening. In the separate game of the rows, triangle and $e$, Bob can play $e$ in blue at any time it is free.

This concerns $e$ fixed at commitment and the stated sufficient goal. It leaves open a later choice of $e$, an already red $e$, or the use of more information about the core.

## Two marked rows

When $e$ is red each marked row needs at least two blue edges, or equivalently a final unadjusted score at most minus one. If it is Alice's turn and a marked row already has nonnegative score, she can keep taking edges in that row. She obtains at least as many of its remaining edges as Bob, violating the bound.

If Bob moves next, he can lower only one row score and only by one. Thus Alice wins if one marked score is positive or both are nonnegative. She can also use this test when $e$ is free on her turn, by first taking $e$. In particular a commitment before play begins would fail.

## Opening and reduction

Use [the matching opening](variable.md#all-choices-of-the-core). Four disjoint reds exclude every untouched core, and Alice can obtain them unless Bob commits earlier. Suppose he commits after $s$ rounds with $\ell$ internal exterior red edges. The matching uses $s+\ell\le3$ exterior vertices. All $s$ blue edges have been played outside the core. The blue crossings can touch at most $s$ new rows.

Keep the rows touched so far and the two marked rows. Unless the immediate test succeeds, at least one marked row has already been touched. So at most $2s-\ell+1\le7$ rows are kept. If this number is even keep one additional untouched row, possible since $m$ is odd.

Pair off all other rows. At each exterior vertex match the two spokes going to the two rows of each pair. The number of free moves at commitment is $3m+4-2s$, odd even after removing these matched edges. Alice starts and ends the reduced game. Whenever Bob plays a matched edge she takes its mate. After the last reduced move Bob opens any remaining pairs. These pairs do not change any exterior score or either marked row, so a violation on the reduced game still suffices.

## Verification

Run `python3 -B virtual3.py` with assertions enabled. [The test](virtual3.py) numbers exterior vertices $0,1,2$ and rows from 3. The red crossings are $(i,3+i)$ for $0\le i<s-\ell$ and there is also red $12$ if $\ell=1$. Enumerate the $s$ blue choices using the internal edges, the red-touched rows and $s$ further rows. Mark two rows among those touched and two new labels $10,11$. This list may overcount, including two new marks when only one untouched row exists. Such choices are covered by the immediate test.

| $(s,\ell)$ | Choices | Immediate wins for Alice | Remaining classes |
| --- | ---: | ---: | ---: |
| $(1,0)$ | 33 | 27 | 2 |
| $(1,1)$ | 11 | 5 | 2 |
| $(2,0)$ | 741 | 572 | 29 |
| $(2,1)$ | 288 | 169 | 21 |
| $(3,0)$ | 13,953 | 10,518 | 107 |

The checker permutes the three exterior labels and sorts the rows. Each row has red and blue masks and a mark indicator. Together with the free triangle edges, current exterior scores and status of $e$, these data determine the game. The turn is given by the parity of the number of free moves.

For each remaining class the recursion finds a successful red move and requires success against every blue move. It may stop by the marked-row test, a completed all-red row or the ability to complete one immediately. Otherwise at the end it tests $H\ge3$ and $H+L>0$, using the odd parity of the exterior scores. All classes give a violation, proving the proposition.

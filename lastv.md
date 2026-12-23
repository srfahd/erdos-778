# The three-vertex transfer up to the last ordinary spoke

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [Erdős 778(iii)](https://www.erdosproblems.com/778). Let $m\ge7$ be three modulo four and suppose Alice wins on $K_m$. In [case II of the opening](lightcore.md#opening-and-restriction) on $K_{m+3}$ the exterior vertices are $v,p,q$. Two special core vertices $x,y$ have red edges to $v$. The edge $pq$ is blue, and the core contains one blue edge and no red edge. All other edges are free. Alice moves next. Call the other $m-2$ rows ordinary, and their edges at $v$ ordinary spokes.

**Theorem.** Bob wins in case II unless Alice takes the very last free ordinary spoke while the core still has a free edge. This applies to both adjacent second moves 02 and 04 after 01/23. No other order restriction, including on the special rows or on the triangle, is needed. A last-spoke move is a possible exception, not an asserted Alice win.

## Before the core fills

Bob continues the assumed strict first-player victory in the core. Call an ordinary row fresh if none of its three exterior edges have been taken. An open row has only its edge to $v$ taken and is positive or negative according to whether that edge is red or blue. The special rows start open and positive.

* Split $pv,qv$ whenever played.
* In an open positive row, split its two remaining edges.
* On an ordinary spoke, take another ordinary spoke. This creates one open positive and one open negative row. The theorem excludes only the case when there is no other ordinary spoke.
* On $pz$ or $qz$ in a fresh or open negative row, use the immediate win below.

Until the last rule, every ordinary spoke still free belongs to a fresh row and there are an odd number of them. Every open negative row created so far is still open.

**Immediate win.** In a fresh row take $vz$. In an open negative row take any remaining ordinary spoke. This leaves an even number of free ordinary spokes. Split them in pairs, split $pv,qv$ if still free and concede the last edge of row $z$. Split the two edges to $p,q$ at every other remaining row. The outside contribution of each row is at most one, since $vz$ is blue and every other row has a split. The score of $v$ is at most one. The total on $p,q$ starts at minus two, all splits cancel and row $z$ adds at most two. The strict comparison on the core remains nonpositive after adding at most one per vertex. A core score of at most minus one covers $v$. Use [ordinary interleaving](adaptive.md#1-a-stronger-game) for the concession.

## When the core fills

Assume no immediate win was used. The core ends in blue and Alice moves next. Write $c$ for its final scores before counting any rows.

* When $\min c\le-4$ split all remaining pairs to $p,q$, split $pv,qv$ if necessary and pair the remaining ordinary spokes with one conceded. The score at $v$ is at most three, covered by the core minimum. The sum at $p,q$ is nonpositive as before.
* Otherwise $\max c+\min c\le-2$ with all entries even and sum minus two. Hence every score is nonpositive. **Raise all of them to zero** for a harder comparison. This removes any need to locate the minimum.

In this second case the current scores at $v,p,q$ are $2,t,-2-t$ for some integer $t$. There are $f$ fresh rows, $a$ open positive rows and $b$ open negative rows. All full rows have score one after the increase. We have $f$ odd and $a\le b+2$. If $b=0$, all $m-2$ ordinary rows are fresh.

## Retaining at most five rows

If $b=0$, retain three fresh rows and all open positive rows. Otherwise retain just one fresh row. Remove open rows of opposite signs together while there is a positive and at least two negatives, then remove pairs of negatives while at least one negative will remain. This leaves either one negative and at most three positives, or two negatives and no positives.

For every removed pair of fresh rows split their edges in each column separately. Do the same at $p,q$ for removed pairs of open rows. The final scores on each removed pair sum to zero or minus two. Its additional contribution to each exterior vertex is zero.

Let $F,A,B$ count the retained rows in the three classes respectively. If $t$ is outside $[-10,8]$, one of $p,q$ has score at most $-11$. Each has at most six free incidences in the retained game, so the ordinary splits there suffice as in the first case above.

Otherwise run `python3 -B lastv.py` with assertions enabled. [The checker](lastv.py) uses the [direct alternating recursion](lightcore.py), now with one extra fixed score of one to cover every full row. An accepted comparison has a minimum at most minus one, so this extra score cannot supply the minimum. The vertices $v,p,q$ are labeled $0,1,2$. When $j$ indicates that $pv,qv$ are still free, $t+F+A+B+j$ must be odd by final parity. Each triple has nineteen combinations of $t,j$ to check.

| $F$ | $A$ | $B$ | Positions visited |
| ---: | ---: | ---: | ---: |
| 3 | 0 | 0 | 20,942 |
| 3 | 1 | 0 | 144,484 |
| 3 | 2 | 0 | 1,153,378 |
| 1 | 0 | 1 | 1,565 |
| 1 | 1 | 1 | 6,005 |
| 1 | 2 | 1 | 29,006 |
| 1 | 3 | 1 | 158,146 |
| 1 | 0 | 2 | 5,310 |

All 152 games pass. The counts sum distinct visited states with a fresh cache at each root. The [pair completion rule](lightcore.md#at-most-thirteen-remaining-moves) gives the promised splits even if the reduced game fills first. This proves the theorem.

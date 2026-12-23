# Classification with at most fourteen active edges

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider any simple graph of $g>0$ free edges, with $g$ even. Each vertex $i$ has an initial integer score $s_i$ of the same parity as its free degree $l_i$. The scores sum to $-2$. Alice adds one at both ends of a red edge and Bob subtracts one at both ends of a blue edge. They alternate until every edge is colored. The final scores $z_i$ are even and sum to $-2$. A strict win for Bob means
```math
 \max z+\min z\le-2.
```
It is heavy if $\min z\le-4$ and light otherwise. In a light win all scores are zero except one $-2$.

**Theorem.** For $2\le g\le14$ the following two properties hold together exactly for the family below.

1. Bob can force a strict win playing second.
2. Bob cannot force a heavy win playing first.

Delete all isolated vertices, which must have score zero in this family. The free graph is $K_{2,r}$ for $r=g/2$. The vertices on the side of size $r$ have initial score zero. The two vertices on the other side, called centers, have scores
```math
 (-1,-1)\quad\text{for odd }r,\qquad
 (-2,0)\quad\text{for even }r,
```
in either order. The necessity proof is a finite exhaustive check. Sufficiency holds for every $r\ge1$.

## The family and its application

Bob as second player splits the two edges at each noncenter on the side of size $r$. These vertices finish at zero. The centers finish with sum minus two, so their two even scores straddle zero, possibly with one equal to zero. This proves property 1.

Alice as second player pairs the edges separately at each center, leaving one at each when $r$ is odd. Pair the two leftovers together. She takes the mate of each blue edge. Each center finishes at least at minus two and every other vertex does too. This proves property 2.

In [case II after the last ordinary spoke](criticalrows.md) of [Erdős 778(iii)](https://www.erdosproblems.com/778), assume the core order $m\ge11$ is three modulo four and Alice wins on $K_m$. **Bob wins this continuation whenever at most fourteen core edges remain.** Indeed the case of zero is [already covered](lastv.md) and the remaining number is even. Bob has property 1. If property 2 fails, Bob starts in the core for a heavy win and splits the exterior pairs. Otherwise he uses the family strategy as second player in the core. In every heavy outcome the maximum and minimum are at the two centers. It suffices to protect their open positive rows. This works since there are at most two of them and $b+T\ge(m-3)/2>2$ in [the exterior criterion](criticalrows.md#an-exterior-criterion). If there are no permitted positive rows use [the earlier criterion](lastfight.md).

## Reducing to a finite list

Each edge is red in some light outcome by [the prescribed red edge argument](criticaltime.md#a-prescribed-red-edge). Each edge is also blue in some light outcome. Indeed Bob can start with this blue edge and simulate his strict second-player win, against Alice preventing a heavy win as second player. In both applications the simulation gives exactly the actual final coloring.

Write $U_i=(l_i+s_i)/2$ and $W_i=l_i-U_i$. With $h_i$ blue edges at $i$, the final score is $2(U_i-h_i)$. A light outcome therefore gives $U_i=h_i$ except at its unique negative vertex, where $U_i=h_i-1$.

Every nonisolated vertex has $0\le U_i<l_i$, by taking an incident edge blue and red in turn in light outcomes. Thus $W_i\ge1$ there. Isolates have $U_i=0$ except for at most one with $U_i=-1$. Since $\sum_i W_i=g+1$, there are at most $g+1$ nonisolated vertices. Use a single dummy isolate of score zero or minus two. This leaves all comparisons unchanged. Indeed an even vector of sum minus two with at least two entries has maximum at least zero and minimum at most minus two.

## Exhaustion

The [reader](twoactive.cpp) has the following steps.

* `parts` lists the nonincreasing positive degree sequences of sum $2g$ on $n=2,\ldots,g+1$ vertices with largest degree at most $n-1$. In `links` fill the strict upper triangle one row at a time. If two consecutive columns to the right of the diagonal have equal degrees and agree in every earlier row, forbid zero followed by one in this row. Every graph has an allowed labeling. Among decreasing-degree labelings maximize the upper triangle lexicographically in row order. A violation would allow a swap increasing it. The other cuts exclude a degree demand exceeding the remaining available places in a row or column.
* `scanGraph` tries every set of $g/2$ blue edges. Try every position of the unique negative vertex, including the dummy. A vertex at which all edges are blue must be the negative vertex by $U_i<l_i$, so two such active vertices give no candidates. A nonisolated negative vertex must have at least one blue. These rules generate exactly the possible arrays $U$ in the bounds. Their keys use successive radices $l_i$ on active vertices with a top bit for the dummy. For each array accumulate the union of possible blue edges and the union of possible red edges in light outcomes. Require both to be the full set.
* `test` computes strict and heavy outcomes for all balanced colorings. `win` tries all free edges until finding a favorable move for the current player or exhausting the list. A ternary digit per edge records its state. Each initial player and objective has a new cache identifier. The test checks property 1, then property 2, then requires `twoCenters` to recognize the stated graph and scores. The last check tries all pairs of centers.

Run with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 twoactive.cpp -o "$work/check"
for g in 2 4 6 8 10 12 14
do
    "$work/check" "$g"
done
```

Read the last line at each size. Counts allow repeated isomorphism types. The third column counts candidates before the two color unions are checked. The fourth counts those passing both unions. The remaining columns apply the strategy tests successively.

| Free edges | Graphs | Arrays | Both colors | Strict second | Both properties |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 2 | 1 | 1 | 1 | 1 | 1 |
| 4 | 7 | 13 | 8 | 4 | 4 |
| 6 | 57 | 238 | 64 | 3 | 1 |
| 8 | 621 | 5,419 | 837 | 4 | 2 |
| 10 | 8,443 | 173,157 | 19,080 | 34 | 1 |
| 12 | 132,381 | 6,765,646 | 611,576 | 2,178 | 2 |
| 14 | 2,327,669 | 314,701,630 | 24,570,499 | 141,376 | 1 |

[The comparison of two boards](linked.md) extends necessity, and hence the application above, to arbitrarily many free edges.

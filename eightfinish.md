# Finishing groups of eight after separated crossings

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the signed comparison and commitment convention](rectangles.md). At an Alice turn suppose there are $h$ disjoint groups of eight, each with current sum zero and with Bob promising nonpositive final sums. Assume all edges among the $8h$ vertices are free. Write $Q$ for all other vertices, $q=|Q|$, $n=8h+q$ and $B$ for the greatest present deficit on $Q$ or zero if none. Assume
```math
    h\ge 3(B+n^{3/4}).
```
In each rectangle from one group to $Q$, allow any even number of complete columns to be already played, with all other columns free. The missing columns may depend on the group. Within the grouped vertices each red move forces the blue reply in the same block as usual.

**Conditional lemma.** Suppose Alice can complete every crossing between groups of eight, leaving the following properties in ordinary signed scores.

1. The maximum $H$ among these groups is at least $h-1$.
2. In every group the three lowest scores in increasing order, after adding $H$ to each, dominate $(0,4,4)$ or $(2,2,4)$ coordinatewise. The choice may depend on the group.

Then Alice wins under Bob's promises for all sufficiently large $n$. We do not assume restrictions on how he plays inside any block. For one way to force the crossing properties see [the reduced attack](fouractive.md).

## An internal check

Inside an untouched eight, Alice can meet any of the following red degree requirements, in any prescribed order of the vertices, with no demands at the other vertices.
```math
 (4,4,2,2,2),\qquad (4,3,3,2,2),\qquad (4,3,3,3).
```
Indeed when $m$ vertices have a requirement, at each of these split its edges to the other $8-m$ vertices in pairs except for one single if necessary. Subtract $\lfloor(8-m)/2\rfloor$ from each requirement. Split the edges among the $8-m$ others in pairs too, except for one neutral move if needed. This leaves $K_5$ with one single per vertex and one neutral move, needing $(3,3,1,1,1)$ or $(3,2,2,1,1)$, or $K_4$ needing $(2,1,1,1)$. All reduced boards have even size. On a blue interruption in a pair Alice takes its mate. If the reduced board finishes first, she splits the remaining pairs by opening one pair and taking mates or opening another when her outstanding mate is taken.

Run `python3 -B eightfinish.py` with assertions enabled for the [check](eightfinish.py). It asks for some red choice and success against every blue choice, alternating until no moves remain. The cache uses the complete list of remaining moves and the vector of unmet demands. The counts including terminal positions are 19,910, 11,070 and 30 respectively.

## The group attaining the maximum

Choose one such group $L$. In every group the fifth smallest score is at least $-3H/5$, since the three largest sum to at most $3H$ and the group sum is zero. In $L$ choose the vertex scoring $H$ and the four smallest vertices, taking ties so that these five are distinct. Use the first or second internal check according as the group admits the first or second profile in condition 2. In the indicated order of the five vertices, the first check adds at least $(1,1,-3,-3,-3)$ and the second at least $(1,-1,-1,-3,-3)$ in signed scores. Thus the maximum reaches at least $H+1$ and the minimum at least $1-H$ for large $n$, since any other vertex loses at most seven.

For all groups finish **the internal blocks before the links to $Q$**. Throughout, ignore all missing columns, so each rectangle still has the parity of $q$ in its width. In the block from $L$ to $Q$, play as for the leader in [the rectangle strategy](rectangles.md#playing-the-links), pairing across columns in each row except for one column when $q$ is odd. Split the latter in four vertical pairs and play the high vertex in it first. Write $\epsilon=q\bmod 2$. The high score reaches $H+1+\epsilon$, all eight scores remain at least $1-H-\epsilon$, and each vertex of $Q$ loses at most eight here.

## The remaining groups

For an ordinary group use the third internal check on its four lowest vertices. Irrespective of these moves, the four originally upper vertices remain at least $-3H/5-7$. Among the lower four vertices, the originally lowest two finish at least at $1-H$ and the other two at least at $3-H$. Indeed the check adds at least $(1,-1,-1,-1)$ in the original order. In the group's rectangle to $Q$, play the two marked lists of [the rectangle strategy](rectangles.md#playing-the-links) on the two originally lowest vertices. Here and below ranks refer to the end of the crossing stage. Reserve a column in vertical pairs if $q$ is odd. Every move in this rectangle forces a reply in it since the only edges left incident to the group are links to $Q$.

The two marked rows lose at most $\epsilon$ each. Put positive weights $w_i$ on the columns and use nonincreasing order, reserving the last if necessary. For the other two lower vertices pair vertically in the first two available nonreserved columns, or none if there are no such columns. Pair horizontally within each of those two rows in consecutive positions of the remaining list. These rows lose at most $2+\epsilon$ each, and their horizontal pairs cost at most $2\sum_i w_i/3$ in weighted column score by telescoping the differences starting with the third weight.

For the four upper vertices use the same rule with the first $\ell=\min(q'-\epsilon,2\lceil\sqrt n\rceil)$ columns, where $q'$ is this rectangle's available width, paired vertically in two pairs per column. Each row loses at most $\ell+\epsilon$. This leaves every grouped score at least $1-H-\epsilon$ for large $n$. The cost of the horizontal pairs in the upper rows is at most $2\sum_i w_i/\sqrt n$ by the same telescoping bound. These pairs interleave with the marked lists exactly as in [the protected-column argument](topcolumns.md).

## Scores on the remaining vertices

If $Q$ is empty there is nothing more to prove. Otherwise accumulate the contributions of these $h-1$ ordinary rectangles at $i\in Q$ as $z_i$, starting at zero. Put $w_i=\exp(-\lambda z_i)$ at the start of each rectangle, with $\lambda=\sqrt{(\log n)/n}$. Its changes $a_i$ on $Q$ are zero on missing columns, have absolute values at most eight and
```math
    \sum_i w_i a_i\ge -(2/3+2/\sqrt n)\sum_i w_i.
```
By convexity on $[-8,8]$ the total weight increases by a factor at most $\exp(32\lambda^2+\lambda(2/3+2/\sqrt n))$ per rectangle. Consequently
```math
   z_i\ge -2h/3-O(\sqrt{n\log n}).
```
Play the residual free edges inside $Q$ as in [the final potential estimate](topcolumns.md#weighted-bound-in-the-columns). They cost at most another $O(\sqrt{n\log n})$ at each vertex. Including the possible loss of eight in the first rectangle, the final minimum on $Q$ is at least $-B-2h/3-O(\sqrt{n\log n})\ge1-H$ for sufficiently large $n$. The designated maximum therefore proves the lemma.

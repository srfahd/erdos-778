# Linear separation at the third vertex of each winning group

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the reduced attack on eights](fouractive.md) with its tournament
of nine rounds. No changes to the crossing strategy or the tests are
needed.

**Proposition.** Maintain, in addition to the earlier invariants and
in their units of two,
```math
                  W\ge p/2,\qquad L\ge p/5-6.
```
At the end of the tournament these hold by $p=9$, $W\ge6$ and
$L\ge2p$. If $W'<p'/2$ at a crossing, then
$d'_5-d'_4\ge2p'-2W'>p'\ge9$. The same four vertices remain below
the other four since every score changes by at most three. By the
[change in the fourth margin](fouractive.md#preserving-the-fourth-margin)
we have $W'\ge W+\delta/2$, where $\delta=p'-p$. This contradicts
the assumed failure.

Now $5m_4/2\ge W\ge p/2$, hence $m_4\ge p/5$. If $L'<p'/5-6$ then
$m'_3\le L'$ by nonnegativity, so $d'_4-d'_3=m'_4-m'_3>6$.
The same three vertices remain at the bottom. They and the original
leader are precisely the retained four of constant sum. Writing $t$
for that leader's gain gives
```math
             L'=L+3\delta-t\ge L+2\delta,
```
again a contradiction. This proves the proposition.

Thus $m_3\ge L/3\ge p/15-2$. In ordinary signed scores, if $H$ is
the largest score among the winning groups after the crossings,
every vertex outside each group's lowest two has margin at least
```math
 H+2d_3=H-2p+2m_3\ge H/15-4
```
over $-H$, since $2p\le H$.

## The resulting finish

Use [the finish on eights](eightfinish.md) under the weaker size
condition
```math
                       h\ge B+n^{3/4}
```
and the additional conclusion above. Keep the same interior plays,
the same play in the selected group and the same two marked lists in
every other group. Use the rule of the upper four rows on all **six**
remaining rows, pairing them into three pairs. In each of the first
$\ell=\min(q'-\epsilon,2\lceil\sqrt n\rceil)$ available columns of
highest weight, split those three pairs vertically. Use horizontal pairs
in the remaining nonreserved columns as before. Each of these rows
loses at most seven internally and $\ell+\epsilon$ on the rectangle.
Thus every grouped score is still at least $1-H-\epsilon$ for large $n$.

The total weighted loss on these six rows is at most
$3\sum_i w_i/\sqrt n$ in each rectangle by telescoping. This replaces
$2/3+2/\sqrt n$ by $3/\sqrt n$ in the estimate of relative loss. The
same exponential potential therefore gives $z_i\ge-O(\sqrt{n\log n})$
over all ordinary rectangles. Including the reserved group's rectangle
and play within $Q$ gives a final score at least
$-B-O(\sqrt{n\log n})\ge1-H$ on $Q$, since $H\ge h-1$.
The selected high vertex still reaches at least $H+1+\epsilon$.

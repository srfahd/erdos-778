# A lower bound for the sum of positive exterior scores

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the exterior blue demands](outsideblue.md), including the two strategy hypotheses, and consider only vertices incident with exterior moves. Suppose
```math
 \Delta_i=t_i-\deg_K(i)\ge2
 \qquad\text{whenever } b_i>0\ \text{or }s_i>0.
```
Then the **sum of the positive scores** on these vertices is at least three. If, in addition, no such positive vertex is adjacent to either tree, the sum is at least four.

Here the sum in question equals $h$ in [the exterior test](outsideblue.md) by the bound on scores. Call a positive vertex a peak. Its blue demand is $b_i+s_i$ and its blue slack is $\Delta_i-2s_i$. At every other positive blue demand the slack is at least two.

## Local choices

We will use two facts.

* A demand problem with maximum deficiency at most two and nonnegative slacks, with at most one zero on positive demands and, if there is a zero, at most one slack one, can be solved even when the opponent starts. Give the smallest maximizing set every incident move and pair elsewhere. At one unit the [cycle criterion](tightpath.md) suffices since a tree would need at least two zeros or a negative slack. At two units use [the positive slack lemma](secondboard.md) or [the one-zero lemma](secondzero.md). In the latter case the minimum set has at least four vertices since the deficiency on $m\le3$ vertices is at most $\binom m2-(m-1)<2$. Thus the excess above slack one is at least two.
* For $h=2$, when Bob plays first on the exterior, he can open at any designated peak $v$ so that the maximum remaining blue deficiency is at most two. Indeed the original red deficiency on the exterior is nonpositive. If there are red-tight sets of exterior vertices containing all peaks, take the smallest one by supermodularity. It must include some neighbor $z$ of $v$, since the original red slack at $v$ is $\Delta_v\ge2$ and deleting $v$ cannot create positive deficiency. Open on $vz$. If there are no such tight sets choose any edge at $v$. A set missing a peak had its blue deficiency at most two even before the move. A set of still positive blue demands containing both units of peak score had deficiency at most four, or at most three if not red-tight. The opening costs three units on each such red-tight set and at least one on the others, as desired. Red-tightness in this argument uses $e(X)-\sum_X\Delta_i=0$ and allows zero red demands.

## Two units

By [the exterior test](outsideblue.md) it suffices to rule out $h=2$.

For two peaks of score one, open as in the second fact. The two slacks had been at least zero. Any peak touched by the opening gains a unit of slack or disappears from the positive demands. The first fact now applies, a contradiction.

For a single peak $v$ of score two, if $\Delta_v\ge3$ use the same opening. Its slack becomes nonnegative, so again the first fact applies.

There remains $\Delta_v=2$. In [the asymmetric projection](outsidepair.md#an-asymmetric-projection-test) omit the full exterior and use **the same demands in the two plays**, namely $b_i$ at every vertex other than $v$ and $b_v+1$ at $v$. These demands have maximum deficiency at most two, by increasing the original red demand once. The only possible zero is at $v$ and every other slack on positive demands is at least two. The first fact applies to each color. At $v$ there are exactly $2b_v+2$ exterior moves, so II has at most as many red incidences there as I. At every other affected vertex the original red demand is enough for the floor in I and, since $s_i\le0$, for the blue ceiling in II. Thus the projection test gives a contradiction in this case too.

## No peaks adjacent to the trees

Suppose now $h=3$ under the additional hypothesis. The blue slacks at the peaks equal $2-s_i$. Thus there is at most one zero, and only the peaks have slack at most one. Since the blue deficiency is at most six, by [the independence bound](outsideblue.md#at-most-one-zero) two peaks must be adjacent. If one peak scores two it is one end of this edge, as there are only two peaks then.

Bob opens on the edge between these peaks. A remaining set containing both endpoints has lost three units of deficiency. A set containing just one has lost at least one and started with deficiency at most four. A set containing neither started at most at two. Thus the maximum is now at most three. All slacks on positive demands are positive, with at most three vertices of slack one, so they induce a pseudoforest. Bob meets all remaining demands by [the first reply lemma](thirdboard.md) at three units, the preceding one- or two-unit results otherwise, always pairing outside the smallest maximizer. This is the final contradiction.


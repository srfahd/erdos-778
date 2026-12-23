# Guide to the residual game in problem 778(iii)

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

## Classification

In [the three-vertex transfer](earlygap.md), one difficulty arises when Alice takes the last ordinary spoke before a core game finishes. The following question concerns only that residual position. [The classification](linked.md) now answers this for every size. The question of a Bob win on every complete graph of order greater than three remains.

Use [the signed game](twoactive.md) on any simple graph with $2r>0$ edges and $n$ active vertices. Scores $s_i$ sum to minus two and have the parity of the free degrees $l_i$. Each red or blue edge adds or subtracts one respectively at its ends. The final vector is $z$. Assume both conditions.

1. Bob can force $\max z+\min z\le-2$ as second player.
2. As first player Bob cannot force that inequality together with $\min z\le-4$.

Is the active graph necessarily $K_{2,r}$ with zero at all noncenters, and initial center scores $(-1,-1)$ for odd $r$ or $(-2,0)$ in either order for even $r$? **Yes.** See the [induction with a second board](linked.md) for necessity. This family always works. A light win has one final score minus two and all others zero.

Define $b_i=(l_i-s_i)/2-1$ and $t_i=s_i+2$. Reaching $b_i$ red incidences at every active vertex prevents a minimum below minus two. Write $I(X)$ for the number of moves incident with $X$ and $e(X)$ for its internal edge count. Measure the failure of Hall's condition for assigning $2b_i$ moves at each vertex by
```math
 D=\max_X d(X),\qquad d(X)=2\sum_{i\in X} b_i-I(X)=e(X)-\sum_{i\in X}t_i.
```

[Opposing last rounds](nobluezero.md) show that for $r\ge3$ each active vertex satisfies $|s_i|\le l_i-2$. In particular every degree-two vertex must start at zero. [A six-edge check](lastsix.md) restricts the final rounds of any light play of the strict strategy in which the negative vertex receives at most one red during these rounds.

[Opposition with a blue opening](oppose6.md) or [a red opening](oppred6.md) forces a $K_{2,3}$ or a diamond among the final six moves of Bob's strict strategy. In particular every critical graph with at least six edges contains a four-cycle. The proof compares [the two shifted histories](lastcouple.md).

Each row below gives a sufficient hypothesis for the two-center conclusion.

| Hypothesis | Where to start |
| --- | --- |
| At most fourteen edges | [Direct enumeration](twoactive.md#exhaustion) |
| At most three possible locations for the negative score in light wins | [Two locations](twodefect.md) and [exclusion of three](ternaryrows.md) |
| At most five vertices left by projection | [Deleting small vertices](projective.md) |
| $D\le1$ | [Arbitrary initial scores](allone.md) |
| $D\le3$, scores at least minus two, at most two scores of minus two | [Up to two zeros, with a further case for three](threezeros.md) |
| $D\le4$, scores at least minus two, at most one score of minus two | [A choice of opening and the last cyclic case](fourzero.md) |
| $D\le5$ and all scores at least minus one, with a condition on the edges joining scores of minus one | [The link test](fivetest.md) |
| $D\le6$ and scores at least minus one, with independent negative vertices after at most one edge's endpoints are deleted in the smallest maximizer | [Independent negative vertices](sixindependent.md) |

Here $d(V)=2r+2-2n$ on the active set. This explains why the final row only needs $n\ge r-1$.

## Proof routes

* Start with [Hall's argument and timing](hallactive.md). A strategy meeting all demands in at most $r-2$ moves contradicts strictness. The [one-unit lemma](almosthall.md) applies against Bob starting. With more zero slacks the [exact obstruction is a tree](tightpath.md). The [minimal board of deficiency two](secondboard.md) gives another saving under positive slack.
* With [one unit missing](onefailure.md), an internal opening and a second saving suffice when slacks are positive. [Two units](twofailure.md) work the same way when $n>r$. For $n=r$, [an initial bound of six](thirdsaving.md) is sharpened by [the three unassigned moves lemma](nopending.md), which forces at most two vertices still demanding after two savings. The [choice of opening](borderhall.md) then rules out even these last two. [Allowing a zero](zeroslack.md) and [isolating a negative slack](allone.md) remove the score bound for one unit.
* For [three](threefailure.md) and [four](fourabove.md) units under positive slack, [both sets of links](intactpair.md) survive intact in the only possible two-vertex ending. An opening across appropriate subsets prevents this. With one fewer vertex than rounds the proof also uses [a single unassigned move](onefree.md) and [a small deficient board](smallboard.md). [The last step](fourbelow.md) treats the order of the exterior moves.

At deficiency five with positive slacks, [a local acyclicity argument](lowforest.md) handles the new [first blue move](thirdboard.md) when the scores of minus one induce a pseudoforest. [The proof for five units](fiveforest.md) also allows breaking the extra cycles with an opening. [Allowing a cycle at the zero](lowcycle.md) gives the more general link test above.

At deficiency six [the count for several boards](counttasks.md) and [the fourth local board](fourthboard.md) treat independent negative vertices under the hypothesis above.

## What remains at deficiency two

[Changing the demands](upperhall.md) bounds all initial scores by two. With minimum at least minus three, the vertices of score two are independent. The smallest set attaining maximum deficiency among the demanded vertices is either a single vertex of slack minus two or two disjoint trees. This holds both when [there are more vertices than rounds](twotrees.md) and when [the counts agree](cyclicboard.md), by [excluding an isolated demand next to a cyclic board](lonelycycle.md). Each tree vertex has slack equal to its degree in that tree minus one, including for a one-vertex tree. [Attacking either tree](dualforest.md) imposes Hall inequalities within the tree and violations on its complement. A [link to one tree](pressure.md) can force a particular kind of reply, even for [a singleton on the side of the opening](pressuremore.md). These are necessary conditions only.

A [short path argument](positivepaths.md) works through deficiency eight when all slacks are positive. Initial scores are then at most two and any two vertices with that score are at distance at least four in the positive subgraph. For deficiency at most two and initial scores at least minus three, [the reversed tree attack](dualattack.md) gives a distance bound in terms of the girth.

At deficiency two with nonnegative slacks, [three successive cuts](pathseven.md) also constrain positive paths of length up to seven even in the presence of zero slacks. With two deficient trees, [the exterior must have at least six edges](outsidepair.md). Alice must be able to force a maximum of at least four as second player on the adjusted exterior, while keeping the sum of extremes nonnegative. [The resulting blue demands](outsideblue.md) have deficiency at least two. [Extra slack on exterior vertices](outsidepeaks.md) also bounds their total positive score from below.

With the [extra slack hypothesis](outsidepeaks.md), equality at total positive score three forces [three exterior vertices of score one](peaklinks.md), each with exactly one neighbor in the two trees. They must be [independent](peakfree.md), and each two must have [a common neighbor](peaknear.md) in the exterior. A [unique common neighbor](peakunique.md) forces an induced configuration with four edges on four to six additional vertices. The proofs use [local incidence bounds](fourlocal.md) and [separation of small slacks](isolow.md).

In the single-vertex case at deficiency two, let $v$ have score minus four. Suppose every other demanded vertex $i$ has $s_i+2-\mathbf1_{i\sim v}\ge2$. The [two compulsory sweeps](singlepressure.md) and [the argument excluding a departure](singlefinish.md) force failure of the stated exterior test for some edge. In particular at least two vertices score two, and if exactly two do, at least one must neighbor $v$.

Under that same extra slack hypothesis a [projected exterior attack](singlepair.md) forces a vertex of demand at least two with at least two neighbors capable of reaching six. After a [full sweep of the star](singledistance.md) any two vertices with score two lie at distance at least sixteen within the positive vertices. This restricts which spokes can be taken together. At least [four neighbors of the negative vertex](singlelinks.md) must start at positive scores, with a variant after removing edges assigned within a set.

[Following a shortest path](singlegeo.md) in a nearly tight exterior set forces at least four vertices scoring two away from the neighborhood of the negative vertex. [Three paths to one neutral vertex](singletripod.md) improve the count to at least six. A connected enlarged set has at least three more such vertices than neutral ones, and any nearest neutral serves at most two of them.

[A stronger separation of nearest neutral vertices](singledouble.md) raises the conditional count to seven. A direct [four-edge exchange](noleaves.md) excludes every degree-one vertex with at least four edges. This rules out the entire single-vertex case with the additional slack assumption by applying the [compulsory sweeps](singlefinish.md).

A [minimum exception](sparelength.md) to the two-center classification cannot have a mutually admissible first round in the two opposing strategies. More generally the first return to identical colored edge sets must take at least $(r-1)/5$ rounds.

## Reproducing the checks

[Cutting the trees](cuttrees.md) also gives a [local strategy with one zero and extra slack](secondzero.md). [Counterexamples for local boards](limitboard.md) show why increasing the deficiency or permitting another zero slack can invalidate the strategy. Run `python3 -B limitboard.py` for the finite examples.

The proof of the incidence lemmas is combinatorial. Run `python3 -B hall_mini.py` and `python3 -B tightpath.py` with assertions enabled for independent small minimax tests. The graph enumeration used for the finite base cases has [separate C++ instructions](twoactive.md#exhaustion), as does [the five-vertex projection](projective.md#checking-at-most-five-retained-vertices).

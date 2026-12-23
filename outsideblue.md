# A second deficiency on the exterior

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use both strategy hypotheses of [the incidence game](incidence.md) and the two trees $K$ of [the exterior test](outsidepair.md). Consider only the vertices $i$ incident with exterior edges, those having both ends in $O=V\setminus K$. Write $l_i^O$ for their exterior degrees and put
```math
 \Delta_i=t_i-\deg_K(i)=l_i^O-2b_i,\qquad
 p_i=\max(0,b_i+\min(s_i,\Delta_i)),\qquad
 q_i=l_i^O-2p_i.
```
Here $\Delta_i\ge0$ by [deficiency subtraction](twotrees.md#separating-the-parts). The new quantities $p_i,q_i$ are blue demands and their slacks on the exterior.

Among the vertices of positive blue demand take the maximum deficiency
```math
 D_{\ast}=\max_X\left(e(X)-\sum_{i\in X}q_i\right)
```
and its smallest maximizing set $M$. Put $h=\sum_i\max(0,\min(s_i,\Delta_i))$ on the exterior vertices under consideration.

**Theorem.** We have
```math
 2\le D_{\ast}\le2h,\qquad h\ge2.
```
If $D_{\ast}=2$, either $M$ consists of just one vertex of score two with exactly two links to $K$, or $M$ is the disjoint union of two trees with $q_i=\deg_M(i)-1$ throughout, including possible singletons.

There are stronger bounds when all slacks $q_i$ on $M$ are nonnegative and at most one is zero. Then $D_{\ast}\ge5$. If the vertices of slack at most one in $M$ induce a pseudoforest then $D_{\ast}\ge6$, and if they are independent then $D_{\ast}\ge7$.

## Why these demands

Bob cannot meet all the $p_i$ even as first player in the exterior game. In [the asymmetric projection test](outsidepair.md#an-asymmetric-projection-test) omit the entire exterior, and give Alice the usual pairs for her $b_i$ there in I. At a vertex where $s_i\le\Delta_i$, the demand $p_i$ in II suffices for a ceiling of two under the worst exterior allowance from $K$. At every other vertex the number of red incidences in II would be at most
```math
 l_i^O-p_i=b_i,
```
hence no more than in I. These are precisely the two sufficient comparisons in that test, so Bob would obtain a heavy win.

Relative to the feasible red demands the total of all positive demand increases is $h$, which gives $D_{\ast}\le2h$. In particular every set of positive blue deficiency includes an increased demand.

For the rest use the [local incidence game](almosthall.md) with colors exchanged. Give $M$ all its incident moves and pair the remaining demands outside it on the other moves, by deficiency subtraction. Each connected component of $M$ is minimal for its own positive deficiency, meaning every proper subset has strictly smaller deficiency. Their deficiencies sum to $D_{\ast}$. These boards have no moves in common and Bob can combine a first-player strategy on one with second-player strategies on the others by [interleaving](connected.md#combining-strategies). All local objectives are monotone in blue.

## At most two units

Hall already rules out $D_{\ast}=0$. At one unit Bob can open on any move incident with $M$ and pair thereafter, since every maximum set contains $M$. A singleton has an incidence by the definition of the exterior vertices.

For $D_{\ast}=2$ a singleton must have $q_i=-2$. Since $q_i=\Delta_i-2\min(s_i,\Delta_i)$ at positive demand, $\Delta_i\ge0$ and [scores are at most two](upperhall.md), this forces $\Delta_i=s_i=2$. Thus $\deg_K(i)=2$.

Here and below use the following opening in a connected minimal board of deficiency $d\ge2$ on at least two vertices. A block is a maximal set whose deletion costs one unit of deficiency. These blocks are disjoint by [submodularity](threefailure.md#choosing-the-opening), and each is proper. An internal edge lying in no block therefore exists. Opening on it decreases the maximum by at least two. The whole set loses three and any proper set of deficiency $d-1$ meets the edge. For $d=2$ this gives a pairing, ruling out connected $M$ of size at least two.

The two components remaining at $D_{\ast}=2$ have deficiency one each. In a component of size at least two all slacks are nonnegative by minimality. If either component has a cycle, Bob second there meets its demands by [the cycle criterion](tightpath.md) and can initiate the other component. Thus both are trees, and their slacks are the tree degrees minus one by [the tree characterization](tightpath.md). This also holds for a singleton. Each tree contains an increased demand, and the alternative singleton of deficiency two had an increase by two. This proves $h\ge2$ in all cases.

## At most one zero

Let $L=2$ for the unconditional case of nonnegative slacks on $M$ with at most one zero. Use $L=3$ under the pseudoforest hypothesis and $L=4$ under independence. With **positive** slacks a minimal board of deficiency at most $L$ allows Bob to meet all its demands as second player. These are respectively [one unit](almosthall.md), [two](secondboard.md), [three](thirdboard.md) and [four](fourthboard.md). At deficiency one a single zero is also allowed by the cycle criterion, since a minimal tree with at least two vertices needs at least two zeros.

On a connected minimal board with at most one zero and deficiency $2\le d\le L+2$, Bob can initiate successfully. Use the opening above, choosing it as follows if a zero is present.

* If the zero lies in no block, open at that vertex.
* Otherwise take an edge leaving its block. The complement initially had deficiency $d-1$ and still has deficiency $d-2$.

In the first case all remaining positive demands have positive slack. In the second, for $d>2$, the new smallest maximizer omits the zero. Indeed even if a demand was exhausted its deletion cannot lower deficiency, so a maximizer outside the block still exists. With no zero the unrestricted opening above already suffices. In all cases take a pairing if possible, otherwise the new smallest maximizing set has positive slacks and deficiency at most $L$. Its vertices of slack one belong to the previous set of vertices of slack at most one, since a blue move only increases slacks at still demanded vertices. Thus the relevant sparsity condition is inherited. Invoke the second-player result there and pair separately off that set.

Finally if $D_{\ast}\le L+2$, at most one original component can need the first move. A component with positive slacks needs it only above $L$, and a component containing the zero only from two units up. Give this component the opening, or start any second-player strategy with an extra move if none needs it. This meets all demands, a contradiction.


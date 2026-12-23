# Three missing assignments with zero slacks

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence notation](incidence.md), including the two strategy hypotheses. At each active vertex let $t_i=s_i+2$. Suppose every $t_i\ge0$. Write $D$ for the maximum deficiency and $K$ for the smallest set attaining it within the vertices $Y$ of positive demand. Define
```math
 q=|\{i\in K:t_i=0\}|,\qquad L=\sum_{i\in K}\max(t_i-1,0).
```

**Theorem.** Suppose $D\le3$. If $q\le2$, or if $q=3$ and $L\ge2$, the game belongs to [the two-center family](twoactive.md#the-family-and-its-application). In particular all initial scores may be at least minus two with up to two scores of minus two.

By [the one-unit result](allone.md), it suffices to exclude two and three. We have $2r+2-2n=d(V)\le3$, giving $n\ge r$. For $D=2$ the [case of more vertices](twotrees.md) and [the equal-count case](cyclicboard.md#application-at-two-missing-assignments) require two separate trees, neither a singleton with our slacks. Each leaf has zero slack, giving at least four zeros, impossible.

Assume $D=3$. Take $r\ge8$ by [finite classification](twoactive.md). Give $K$ all incident moves, treating crossings as singles there. The exterior has a Hall assignment on moves missing $K$, since the deficiency there on $X$ is $d(X\cup K)-d(K)\le0$. Every vertex in $K$ has internal degree at least its slack plus one, by minimality.

## The connected case

We first choose an opening edge within $K$ that leaves there either a Hall assignment or maximum deficiency one with a cyclic smallest set. If $L\ge q-1$, [the tree-cutting lemma](cuttrees.md) does this.

Only $q=2,L=0$ remains. As in that lemma, call the maximal sets of cost one blocks, where the cost is the decrease in deficiency on deleting a set from $K$. An edge is good if no block contains both ends.

Fix one zero $z$. If no block contains it, take an incident edge. Otherwise let $P$ be its block. It is connected, since every nonempty component has positive cost and these costs add. Writing $a$ for its number of edges in excess of a spanning tree and $c$ for its number of edges to $K\setminus P$, we have
```math
 1=a-1+|\{i\in P:t_i=0\}|+c.
```
Here every slack is zero or one and $c\ge1$ by connectivity. Hence $P$ contains just one zero and has just one edge to its complement. Take this edge. It is good since distinct blocks are disjoint.

In either case the good opening leaves maximum deficiency at most one on this board. A tree obstruction would require both zeros to remain and be connected. Instead one was touched or the two were separated. This proves the claimed choice by [the cycle criterion](tightpath.md).

In all cases an opening meeting two demands followed by a minimal cyclic board of deficiency one with the other demands pairable is impossible. Indeed if $n>r$ it gives a second saving by the cycle criterion, meeting all demands in at most $r-2$ moves against the original total $2r+1-n\le r$. This contradicts [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible). If $n=r$, there are $r-1$ remaining demands and $2r-1$ free moves, so apply [the cyclic board lemma](cyclicboard.md). In making these applications, pair off the rest of $K$ by deficiency subtraction, retaining the original exterior assignment.

If the opening gives a pairing instead, [one unassigned move](fourbelow.md#scope-of-the-counts) excludes $n=r$, and timing excludes $n\ge r+2$. Thus $n=r+1$. The argument [after one opening with three unassigned moves](zeroslack.md#an-opening-and-three-moves-left-unassigned) leaves at most two demanded vertices. Hence $|K|\le |Y|\le4$.

Deficiency three on at most three vertices requires a triangle with three zeros, which has $L=0$. On four vertices the case $q=3,L\ge2$ would give slack at least three at the remaining vertex, impossible by the internal degree bound. Thus $|K|=|Y|=4$ and $q\le2$. Some demand is at least two since the demands sum to $r$. Every internal edge is good, since a set of deficiency two needs at least three vertices. Open on an edge meeting that larger demand and, if $q=2$, also a zero. This is possible since every positive-slack vertex has at least two neighbors in $K$. At most one zero remains and at least three demands survive. Thus again a cyclic deficient board or a pairing results. The former is impossible and the latter contradicts the two-vertex bound. This completes the connected case.

## Several components

Each component has positive deficiency and is minimal for its own deficiency. The boards obtained by giving each component all its incident moves are disjoint. A component of deficiency one either contains a cycle or is a tree with at least two zeros, by [the tree characterization](tightpath.md). In either case Alice can initiate it by taking any internal edge and pairing the rest.

If there are three components of deficiency one, at most one is a tree. Initiate that tree if present, or any component otherwise. The remaining two cyclic components each give a further saving by the cycle criterion, contradicting timing.

Otherwise the components have deficiencies one and two. If the first contains a cycle, initiate the second with a good edge, using cost on that component alone. Such an edge exists since the component is connected and its maximal cost-one sets are disjoint and proper. It meets every set there of deficiency one, so the remaining demands there can be paired. This leaves the same cyclic contradiction as above.

Finally suppose the first component is a tree. Initiate it with an internal edge, pairing the rest. The second component has at most one zero. If it has one, the tree had exactly two leaves and is a path, contributing nothing to $L$. So the second component has excess at least two. Thus [the positive slack lemma](secondboard.md) or [its extension to one zero](secondzero.md) gives another saving, contradicting timing if $n>r$. For $n=r$ use [the residual consequence](secondzero.md#a-consequence-for-the-residual-game) with $r-1$ demands and $2r-1$ free moves. This proves the theorem.

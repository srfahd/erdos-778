# Two missing assignments when there are more active vertices than rounds

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the residual signed game](twoactive.md) with $g=2r>0$ edges and $n$ active vertices. Assume Bob can force a strict win as second player but cannot force a heavy win as first player. As in [the one-unit case](onefailure.md) use the positive demands $b_i=(l_i-s_i)/2-1$ on $Y$, and put $t_i=s_i+2$. Write
```math
 d(X)=2\sum_{i\in X} b_i-I(X)=e(X)-\sum_{i\in X} t_i.
```

**Theorem.** Suppose $n>r$ and every initial score is at least minus one. If the maximum of $d$ is at most two, the graph and scores are in [the two-center family](twoactive.md#the-family-and-its-application).

The maximum can be taken on subsets of $Y$, since deleting a vertex of demand zero cannot decrease $d$. The cases of maximum zero and one are [already settled](onefailure.md). Suppose the maximum is two. We may assume $r\ge7$ by [the finite classification](twoactive.md).

Choose an inclusion-minimal $M\subseteq Y$ with $d(M)>0$. Every set $A\subseteq Y$ of deficiency two contains $M$. Indeed
```math
 d(A\cap M)\ge d(A)+d(M)-d(A\cup M)\ge d(M)>0.
```
For $i\in M$ the degree within $M$ is at least $t_i+1\ge2$ by removing $i$. There are at least $|M|+1$ edges inside $M$.

Alice opens with any edge $xy$ inside $M$. A set of deficiency two loses three units of deficiency since both demands decrease by one and the edge is removed. No other deficiency increases. Drop the vertices with zero remaining demand, keeping edges to them as single moves. The new maximum is at most one, and all slacks are still positive since those at the retained endpoints increased by one.

If the new maximum is one, [the incidence lemma](almosthall.md) allows Alice to save another move with Bob next. Thus from the initial demand $2r+1-n\le r$ she saves at least two moves. This contradicts [the timing restriction](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible).

If the new maximum is zero and at least two edges still have both endpoints demanded, Alice can also save a second move. As in [the tight intersection argument](onefailure.md#making-a-second-saving), let Bob take $h$. If any tight sets of demanded vertices met $h$ just before that move, their intersection is tight and meets $h$. A nonempty tight set contains at least its cardinality in edges, since every slack is positive. Simplicity gives at least three edges. Take an edge of the intersection other than $h$, or any available edge with two demanded ends if there are no such tight sets. This restores the pairing condition and gives the same timing contradiction.

Consequently for every $xy$ of $M$ at most one edge has both ends still demanded after the opening. The [shape argument](onefailure.md#the-shape-of-the-smallest-set) through the exclusion of extra edges applies verbatim. It uses only minimum degree at least two in $M$, at least $|M|+1$ edges there, and this bound on eligible edges. Thus $M$ has four vertices, each of demand one, and there are no other edges inside $Y$ except those on $M$.

Every vertex in $Y$ outside $M$ costs strictly positive slack and adds no internal edge. Thus $d(M)=2$. This requires all six edges on $M$ and slack one at every vertex there. Each has degree $2b_i+t_i=3$, so $M$ forms an entire component. By [connectivity](connected.md) these six edges are the whole board, impossible for $r\ge7$.

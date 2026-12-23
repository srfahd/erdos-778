# Limits of the separate incidence boards

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider only the [local incidence game](almosthall.md), allowing single moves. Bob starts. The aim for Alice is to meet every positive demand. These examples concern a proposed extension of [the deficiency-two lemma](secondboard.md). They make no claim about the full signed game.

There are arbitrarily large simple boards on which the entire vertex set is the unique maximizer of the deficiency and Alice cannot meet all demands in each of the following regimes.

* The maximum is two, one slack is zero and every other slack is one.
* The maximum is two, one slack is zero, one is two and all others are one, even with every demand equal to one.
* The maximum is three and all slacks are one. Alternatively all slacks can be positive with one or two of them equal to two. With two such slacks every demand can be one.

## Two parallel paths and a direct edge

Join $x,y$ by a direct edge and two other internally disjoint paths of lengths at least two. Set $t_x=0$ and all other slacks to one. Add a single at $x$ and at each internal path vertex. This gives demand two at $x$ and one elsewhere.

The internal graph has one more edge than vertices, so the deficiency is two. Every proper induced subgraph has at most one cycle, hence deficiency at most one.

Bob opens $xy$. Alice must take an incidence at $x$ now, since otherwise Bob can take two of its three remaining moves by playing there whenever possible. This reply returns the slack at $x$ to zero while $y$ also has zero slack. At least one of the two paths still joins them with slack one on its interior. Bob uses [the tree strategy](tightpath.md#bob-against-the-tree) on that path. As usual all free crossings are treated as singles at the path.

## Three arms

First describe the graph just **after** the blue opening. Take three internally disjoint paths from $w$ to $v$. Mark a vertex $z_i$ on each path, at distance at least two from $w$ and at least one from $v$. Give each $z_i$ slack zero and $v$ slack two. Every other vertex has slack one. Add one single at $v$ and each unmarked internal vertex. All demands are one.

The starting board adds the edge $z_1z_2$, retaining the same demands, so $z_1,z_2$ start at slack one. The board after the blue opening has deficiency three, hence the starting deficiency is two. To see minimality, for the graph $H$ after the opening put $`T=\{w,z_1,z_2,z_3\}`$. The cost of deleting a set $P$ of vertices, meaning the decrease in deficiency, is
```math
 c_H(P)=|P|+|P\cap T|-e_H(P).
```
Indeed the internal degree minus slack is two on $T$ and one elsewhere. On the starting board this cost is reduced by one exactly when both $z_1,z_2$ belong to $P$. Every nonempty proper induced subgraph of $H$ is a forest or has a single cycle which passes through $w$ and two marked vertices. Either way the starting cost is strictly positive, proving minimality.

Bob opens $z_1z_2$. If Alice touches $w$, the three arms from $v$ to the marked vertices remain intact. In this tree the slack at each vertex equals its tree degree minus one. Otherwise at least two arms from $w$ to the marked vertices remain untouched, forming a path with the same property. In either case Bob has the tree strategy.

## Joining two boards

Take disjoint copies of either construction and add a single edge joining their two vertices of initial slack zero, keeping all demands unchanged. This raises each of these slacks to one. On the full set the deficiency is $2+2-1=3$. For subsets meeting both sides, the two old deficiencies add with a deduction of one whenever the new edge meets the subset. A proper subset therefore has deficiency at most two, by the strict minimality just proved on each side.

Bob opens the new edge. The original boards are restored and Alice can play on only one. Bob uses the original strategy on the other, ignoring any red moves played elsewhere. The same proof works against such passes.

## Finite examples

Run `python3 -B limitboard.py` with assertions enabled to check the smallest instances given here. The script verifies all subset deficiencies, the local failure by ordinary minimax and the separation after the first blue move. The general construction does not use this computation.

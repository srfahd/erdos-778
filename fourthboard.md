# A first reply at deficiency four with independent negative scores

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](almosthall.md) with positive slacks. Let $M$ be a minimal board of deficiency $p=3$ or $4$, so every proper subset has deficiency less than $p$. Suppose the vertices of slack one are independent.

**Reply lemma.** After a first blue move on this board Alice can take an internal edge, leaving at least one of the designated boards in [the count lemma](counttasks.md), with all demands outside the designated boards pairable separately. If she initiates a board of deficiency four the same conclusion holds. If she initiates a board of deficiency three there is also the possibility of a pairing throughout.

We always assign all moves meeting a smallest set of maximum deficiency to that set, leaving pair assignments outside by [deficiency subtraction](almosthall.md#the-first-reply-on-the-minimal-board). Separate components of such a set are minimal for their own positive deficiencies and have no edges between them.

## Internal openings and positive slacks

For a connected minimal board of deficiency at least two call a maximal subset of deletion cost one a block. As in [the four-unit argument](fourzero.md#a-choice-leaving-positive-slacks-or-separate-cyclic-tasks), blocks are disjoint by submodularity and a good edge, meaning an edge internal to no block, exists by connectivity. Opening on a good edge reduces the maximum by at least two, since every set with deficiency one below the maximum meets the edge. For deficiency four this leaves maximum one or two, since the full set loses three. Thus when Alice initiates at positive slacks she obtains the asserted boards, with a possible pairing throughout at deficiency three.

For a connected board and a blue single, Alice replies by an internal edge at the same vertex. Such an edge exists by minimality. Slacks remain positive, the full board has lost two units of deficiency and the maximum has decreased by at least one. Its new value is therefore between one and three. The vertices of slack one still form an independent set, so every resulting minimal board is of an allowed type.

## An internal blue move leaving the board connected

After an internal blue move $xy$, the new board $H$ is minimal of deficiency $p+1$. There is at most one zero, at $x$ or $y$, since originally vertices of slack one were independent. Select this zero if it exists, otherwise select $x$.

If the selected vertex belongs to no block, take an incident edge. Such an edge exists by minimality and nonnegative slacks. Otherwise take a crossing from its block to the complement. This is possible by connectivity and is good by disjointness. In the crossing case the complement of the block drops from deficiency $p$ to $p-1$, so there is a smallest set of new maximum deficiency outside that block. In the first case the selected vertex regains its positive original slack unless it is dropped.

The new maximum is at least $p-2$ and at most $p-1$ by the good opening. The selected minimal set therefore has positive slacks, and at most one vertex there can have newly become a vertex of slack one, namely the other end of the blue move. Consequently the graph of slack one on this set is a forest, since its edges are all incident to that vertex. We obtain the stated board types.

## A blue bridge

The two components after deleting a bridge are minimal for their own positive deficiencies summing to $p+1$. Each contains only one end of the blue edge. Thus each graph of vertices now of slack one is a forest. Every side of deficiency one is cyclic by the [tree characterization](tightpath.md) since at most one slack is zero.

If the split is one plus three or one plus four, initiate the larger side, keeping the smaller cyclic side. At deficiency three with at most one zero use [the tree-cutting opening](lowforest.md#opening-a-connected-board-of-deficiency-three), leaving a pairing or another cyclic board with the rest pairable. At deficiency four with a zero use the same selection and block rule as above on that side, touching or excluding the zero. This leaves either a minimal board of deficiency two with positive slacks, possibly split into two cyclic components, or a cyclic board of deficiency one, with pair assignments off the remaining boards. With no zero the good opening for positive slacks suffices.

For a split two plus two or two plus three, initiate the side with a zero if there is one, and either side otherwise. The other side has positive slacks and is of type 2 or 3. At deficiency two a good opening restores Hall, while at three use the tree-cutting opening again.

## Several original components

Each component has positive slacks, is minimal for its own positive deficiency, and this deficiency is at most three. On the component Bob entered, use the rule just proved if its deficiency is three. If its deficiency is two, [the minimal board lemma](secondboard.md) allows an internal reply leaving a pairing or a minimal cyclic board of deficiency one and pairs elsewhere. For deficiency one use [the one-unit argument](almosthall.md). Even in its bridge case one can answer internally, since the original positive slacks imply internal degree at least two before the bridge. This leaves a pairing on the repaired side and a minimal cyclic board on the other side. At least one original component remains untouched in every case.

If Alice initiates instead, any component can be started by an internal move leaving a pairing or a cyclic board. Thus again at least one of the stated boards is retained.

## Consequence for the residual game

In [the count lemma](counttasks.md) with $B\le k+1$, a single designated board of deficiency four with positive slacks and independent vertices of slack one is impossible, irrespective of the number of vertices. Answer exterior pair openings by their mates until Bob plays in the board or takes an unassigned exterior move. In either case the reply lemma gives the stated boards while reducing $B$ by two and $k$ by one. Thus $B\le k$ in the new count and the count lemma applies.

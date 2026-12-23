# Allowing a cycle at the zero

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](almosthall.md) with nonnegative slacks. Let $M$ be a minimal board of deficiency two, with just one zero of slack, denoted by $z$. Its low graph is induced by vertices with slack at most one.

**Lemma.** Both conclusions of [the acyclic extension](lowforest.md), including the residual obstruction, hold under just the following condition. The low component of $z$ is a tree, or it has one cycle and no vertex of slack two has three neighbors in it. There is no restriction on the other low components.

As before let $L$ be the sum of slacks above one, counting only the excess. For $L\ge2$ apply [the two-unit result](secondzero.md). If $M$ is disconnected, its two parts are cyclic minimal boards of deficiency one, giving two savings. If $L=0$ and $M$ is connected, its low component would have two edges beyond a spanning tree since $d(M)=2$, impossible here. Thus we need only consider a connected $M$ with just one high vertex $v$, of slack two.

## Removing a pendant zero

If $z$ has internal degree one, assign all its incidences in pairs there **before** play, ignoring any benefit to their other endpoints. After setting those moves aside the deficiency on every subset $X$ of the rest is the old deficiency on $`X\cup\{z\}`$. This leaves a smaller minimal board of deficiency two. If the neighbor was high, all remaining slacks are positive. Otherwise the zero transfers to the neighbor. Its low component can only shrink, preserving the condition in the lemma. Use induction, answering any intervening blue opening of one of these pairs by its mate.

Hence assume the internal degree of $z$ is at least two. Red initiation and blue singles work as in [the proof with one zero](secondzero.md). For a blue internal edge touching $z$ that proof needs only the uniqueness of a possible alternate low path, ensured by the hypothesis.

## When the blue edge misses the zero

Suppose Bob takes $xy$ missing $z$. The remaining board $H$ has deficiency three, all proper subsets having deficiency at most two. If $H$ is connected and has at most two zeros, [the opening argument](lowforest.md#opening-a-connected-board-of-deficiency-three) applies.

Suppose $H$ is connected and has three zeros. Then $x,y$ originally had slack one. The low graph has simply lost the edge $xy$, and $v$ remains the only high vertex.

* If the three zeros are in one low component, this component must be a tree since its deficiency is at most two. Use [the median argument](cuttrees.md#three-zeros-in-one-low-component). The only place that proof used a further high vertex was to exclude a Y branching at $v$ with three neighbors in this tree. But the original low component of $z$ then contained those neighbors and contained a cycle through $xy$, contradicting our hypothesis.
* Suppose two zeros lie in one low component and the third apart. Only the case of a cyclic component containing two zeros with a Y to the third zero needs a further check, by [the proof for these positions](cuttrees.md#two-zeros-together-and-a-third-apart). That component has deficiency two, the third zero's component has nonnegative deficiency, and adjoining $v$ contributes at least one more by its three arms. By minimality these components and $v$ exhaust $H$, the third zero's component is a tree, and $v$ has only the three stated links into the components.

  If $z$ is in the cyclic component, both components belonged to its original low component since $x,y$ now lie in different ones. This violates the condition on $v$. Otherwise $z$ is the third zero. The low tree containing it had just one edge to the rest of $M$, since $x,y$ were both outside that tree. Its other vertices had internal degree at least two in $M$ by minimality and positive slack. Summing degrees in the tree together with the sole exit forces $z$ to have internal degree one in $M$, already excluded.
* For three different low components use [the same route argument](cuttrees.md#three-distinct-low-components), which needs no further high vertex.

For a blue bridge the split is one plus two as in [the acyclic proof](lowforest.md#the-proof-with-one-zero). The only induction case has three zeros with a path of deficiency one on one side and a board of deficiency two containing a single zero on the other. The path joins $z$ to one of $x,y$, say $x$. Thus the remaining zero $y$ lay in the original low component of $z$. Its new low component inherits the hypothesis, proving the induction step.

## Accounting in the residual game

As in [the residual obstruction](secondzero.md#a-consequence-for-the-residual-game), two savings are impossible. Thus no blue bridge requiring the induction above occurs, since it would save once on each side.

The new issue is the preliminary pairing at pendant zeros. We can do all these reductions before starting, including when a vertex is reached several steps down the resulting path. Each reduction sets aside two moves per unit of removed demand, with no change to the number of unassigned exterior moves. There is at most one edge between the set of removed vertices and the final board. Indeed at each reduction the next removed vertex must be the sole neighbor of the last one in the board still present. Ignore any incidental red benefit from this crossing when applying the strategies on the final board.

If there was no removal the original accounting applies. Otherwise the first removed vertex $z$ finishes at minus two, since every incident move is in a pair assigned to it. Alice can keep those splits exact throughout, answering openings of these pairs by their mates and, if only these pairs remain, initiating pairs when necessary. In the case of just one saving the argument with three unassigned moves leaves at least two vertices on the final board with no extra red incidence except possibly via the crossing. More explicitly, choose the unassigned red off the final board and split the remaining pairs. No red from a different list on that board can touch a still demanded vertex there, since such an edge must become blue. At most one of the two vertices can receive the incidental extra from the preliminary pairs. The other and $z$ therefore both finish at minus two while all demands are met, again a contradiction.

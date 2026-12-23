# A link test for five missing assignments

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence notation](incidence.md), with both strategy hypotheses. All initial scores are at least minus one, so all slacks are positive. Call the graph induced by the vertices of slack one the low graph.

**Test.** For every low edge $xy$, delete just that edge temporarily. At least one of $x,y$ must now belong to a component satisfying one of the following alternatives.

* The component is a tree.
* The component has one cycle and no vertex of slack two has three neighbors in it.

The test holds, for example, if each low component has at most two edges beyond a spanning tree and no vertex of slack two has three neighbors in any component with two such edges. Indeed removing a nonbridge cuts the number of excess edges by one. Removing a bridge distributes the excess between the two pieces. Components having just one excess edge before deletion require no neighbor condition, since at least one resulting side is a tree.

**Theorem.** Let $D\le5$ and $K$ be the smallest set attaining the maximum deficiency among the vertices of positive demand. The game belongs to [the two-center family](twoactive.md#the-family-and-its-application) if $K$ is disconnected, or if the test holds on $K$ or can be made to hold there by raising the slacks at both ends of a single edge of $K$ by one. The test after this increase includes **all** vertices now of slack two.

## Preservation under reductions

The test is preserved by deleting vertices and edges and by increasing individual slacks. Consider an edge $xy$ which is still low. The chosen component for that edge after its temporary deletion can only shrink. If it is still cyclic, a new vertex of slack two with three neighbors in it would either have been such a vertex before, or have been low. In the latter case the old component would have included that low vertex, the new cycle and its three links. That gives more than one cycle, impossible.

The same observation works just for one chosen component after deleting $xy$, when $x,y$ acquire slack zero but the low graph now also includes vertices of slack zero. Passing to further induced subgraphs and raising slacks then preserves the condition on the chosen endpoint's component as long as that endpoint is retained with zero slack.

## The local board

In [the first blue move lemma](thirdboard.md) on a minimal board of deficiency three with positive slacks, one can replace the pseudoforest hypothesis by the test. In the second possible conclusion allow a single zero satisfying [the condition on its own component](lowcycle.md) in place of the earlier acyclicity hypothesis. The same saving and the same residual obstruction hold.

Indeed the low graph assumption was used only when a blue edge $xy$ created two zeros. With the new test choose the end whose component satisfies one of the alternatives. In the connected case use the opening from that proof to touch the **other** end or to exclude that other end from the smallest set of maximum deficiency. In the blue bridge case retain the side of the chosen end when both sides have deficiency two. All occurrences of a retained zero therefore satisfy the condition on its own low component by preservation. All remaining arguments in the first blue move lemma apply unchanged.

## Applying the test

By [the previous theorem](fiveforest.md), only connected $K$ with $D=5$ needs attention. As in that proof, call an opening good if no maximal block of deletion cost one contains both ends.

If the test holds on $K$, use any good opening. Otherwise let $e$ be an edge whose slack increase makes the test hold. Use $e$ itself if good. In these cases the test holds on the board of the remaining minimal set $M$ of maximum deficiency, by preservation.

If $e$ is not good, a block $P$ of cost one contains both ends. Play instead on any edge from $P$ to its complement in $K$, possible by connectivity. This edge is good since distinct blocks are disjoint. The deficiency on $K\setminus P$ drops from four to three, so the new maximum three can still be attained outside $P$ even after dropping exhausted demands. Choose $M$ there. The proposed increase on $e$ did not affect any vertex outside $P$. Thus the test held on $K\setminus P$ to start with, and holds on $M$ by preservation.

Now follow [the proof with five missing assignments](fiveforest.md#starting-the-board-of-deficiency-three), using the extended local board result above whenever the remaining maximum is three. The arguments at smaller maxima did not need the pseudoforest condition. This proves the theorem.

# Cutting the tree obstructions after a blue move

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](almosthall.md). Define
```math
 q=|\{i:t_i=0\}|,\qquad L=\sum_i\max(t_i-1,0).
```
Call a vertex low if $t_i\le1$, and high otherwise. A zero is a vertex of slack zero.

**Lemma.** Let $H$ be a connected board with nonnegative slacks and deficiency three, every proper subset having deficiency at most two. Suppose $q\le3$ and $L\ge q-1$. Alice can start with an internal red edge after which either the remaining demands have a pairing, or the maximum deficiency is one with the smallest set attaining it containing a cycle.

## Good edges

For a subgraph $W$ use its own internal edges and the given slacks to compute $d_W(X)=e_W(X)-\sum_{i\in X}t_i$. Write
```math
 c_W(P)=d_W(V(W))-d_W(V(W)\setminus P).
```
This is the number of edges of $W$ meeting $P$ minus the sum of its slacks on $P$. The cost $c_H$ is at least one on nonempty sets. Its maximal sets of cost one are disjoint by submodularity. Call them blocks. An edge is good if no block contains both ends.

Every connected subgraph of positive deficiency contains a good edge. Otherwise all of it lies within one block $P$. Adding this positive subgraph to the complement of $P$, which has deficiency two, gives a set of deficiency at least three. It must be all of $H$, but then connectivity adds a crossing edge and gives more than three.

Here is a useful way to recognize good edges. Suppose $d_W(V(W))\ge2$ and every subset of $`V(W)\setminus\{w\}`$ has nonpositive deficiency in $W$. Then $w$ lies in no block and **all** its incident edges are good. Indeed if a block $P$ contained $w$, then
```math
 1=c_H(P)\ge c_W(P\cap V(W))\ge2.
```
For the first inequality first delete $P\setminus V(W)$ at nonnegative cost. When subsequently deleting the intersection, all edges of $W$ meeting it are counted.

A good red edge meets every set of deficiency two. Its two incidences reduce the deficiency of $H$ by three, and it lowers that of each set it meets by at least one. Thus the new maximum deficiency is at most one. At each retained endpoint the slack increases by one. By [the tree characterization](tightpath.md) the only remaining obstruction would be a tree of deficiency one with each slack equal to its degree in that tree minus one. Such a tree has at most three leaves since every leaf is a remaining zero. A singleton is impossible. The tree is therefore either a path joining two zeros with all interior slacks one, or three paths from a single branch vertex of slack two to three zeros, with every interior slack on the arms equal to one. Call the latter a Y.

When $q\le1$, any good edge works. In what follows $q\ge2$, hence some high vertex exists. Every component of the graph induced by the low vertices is a proper subset of $H$. If it contains $j$ zeros and has $a$ edges in excess of a spanning tree, its deficiency is $j-1+a\le2$.

## Two zeros in one low component

Suppose a component contains exactly two zeros. It is a tree or has just one cycle. If there is a unique path between the zeros, that path has deficiency one and contains a good edge. Taking it prevents every path obstruction there.

If instead there are two paths, take $W$ to be their union. It consists of a cycle with a path from each zero to its attachment on the cycle, allowing a path of length zero. Its deficiency is two. Delete either attachment vertex $w$. The remainder is a forest with at most one zero in any component. By the cost test, every edge at $w$ is good. Take an edge of the path from the zero to $w$ incident with $w$ if that path has positive length. Otherwise take a cycle edge at the zero. Either way no path obstruction between these two zeros survives.

This proves the assertion for $q=2$, since different low components cannot be connected by a new low path. For $q=3$, when two zeros lie in one component and the third in another, the same choices work provided no Y was present. A newly created branch vertex could only be an originally low vertex, and a Y with such a branch requires all three zeros in one original low component. We handle pre-existing Y shapes below.

## Three zeros in one low component

This component is a tree of deficiency two. Take its smallest subtree $W$ connecting the three zeros. There is a vertex $w$ common to the three paths between pairs of zeros. It is either a branch vertex or the middle zero on a path. Removing $w$ leaves at most one zero in each component, hence the cost test shows every edge at $w$ is good. Take one in $W$.

If $w$ was the middle zero, the other two zeros are now separated. Otherwise $w$ has become high, preventing all path obstructions. It cannot be the branch of a surviving Y because the unique routes to the three zeros used the chosen edge. An originally high vertex of slack two cannot be the branch either. Such a vertex would need three neighbors in this component, giving deficiency at least three on adding it. The resulting set is proper since $L\ge2$ guarantees a further high vertex if a vertex of slack two exists.

## Two zeros together and a third apart

Suppose there is a Y with its three arms ending at the zeros, all interiors having slack one and its branch having slack two. The component containing the first two zeros must be a tree. Otherwise its deficiency is two, so adding the component of the third zero and the branch gives at least three on a proper set. The third component here means the component of the third zero, and propriety follows as above from $L\ge2$.

Write $P$ for the unique low path from the first zero to the second. In every such Y the first two arms follow disjoint initial segments from the two ends of $P$ before leaving it for the branch. This follows from the tree property of the low component. Choose a Y whose first arm leaves $P$ as early as possible from the first zero, at $w$. All first arms contain the initial segment to $w$.

The union $W$ of $P$ and this Y has one cycle, three zeros and one vertex of slack two, hence deficiency two. Removing $w$ breaks the cycle and leaves the first zero absent or separated from the other two. Any path linking the other two must pass through the branch of slack two. Thus every subset after removal has nonpositive deficiency. Indeed a tree with at most one zero, or with two zeros and a high vertex, has nonpositive deficiency.

Take an edge of the common initial segment incident with $w$, or if $w$ is the first zero take its edge on $P$. It is good by the cost test. It destroys the low path and every Y, by either removing an arm edge or raising the slack of the first zero.

## Three distinct low components

Only Y shapes are possible. If there are none take any good edge. If there is just one take a good edge in it, which exists since the Y has deficiency one. In either case no new Y can arise with a formerly low branch, as noted above.

Suppose there are two different Y shapes. Choose a zero from which at least two routes to a branch occur among the Y shapes. Take the longest initial segment common to **all** such routes and write $w$ for its last vertex. Two routes diverge at $w$, since a high terminal branch cannot be internal to another route.

If the routes meet again, take one whole Y using the first route and add a detour from $w$ along the second route to its first new intersection with the first. The detour has only low internal vertices and stays within the first zero's low component until it rejoins, possibly at the high branch. The resulting $W$ has deficiency two and the same deletion property at $w$ as the preceding one-cycle witness.

Otherwise the two routes lead to distinct high branches. Keep both routes. In each of the other two low components connect its zero to both branches, with the two routes in that component sharing an initial segment and then separating without meeting again until their respective branches. This is possible by choosing one incident neighbor of each branch in the component and using a spanning tree there. Use only these paths as edges of $W$.

This $W$ has two edges in excess of a spanning tree, three zeros and two vertices of slack two, hence deficiency two. On deleting $w$, the first zero is absent or separated. The only possible cycle uses both high vertices, and every path between the two remaining zeros uses at least one high vertex. Thus every subset after deletion has nonpositive deficiency. For a tree component this follows as above, and a component containing a cycle has at most two zeros and contains both high vertices.

In either case take the edge of the common initial segment at $w$, or if $w$ is the first zero take any incident edge. This good edge destroys all the possible Y shapes, completing the proof.

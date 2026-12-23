# A first blue move on a minimal board of deficiency three

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](almosthall.md) with positive slacks. Let $M$ have deficiency three with every proper subset of deficiency at most two. Let its graph on vertices of slack one be a pseudoforest, meaning each connected component contains at most one cycle.

**Lemma.** If Bob starts on this board, Alice can meet every demand with at least two savings against their sum. More precisely, she has an internal reply leaving one of the following situations, with the remaining demands outside the stated boards pairable on moves missing them.

1. A minimal board of deficiency one containing a cycle.
2. A minimal board of deficiency two with positive slacks, or with one zero and the low graph satisfying [the acyclicity condition](lowforest.md).
3. At least two more savings are possible.

Here a minimal board of deficiency $j$ has all proper subsets of deficiency less than $j$. For any smallest set of maximum deficiency, all moves touching that set go to it, and [deficiency subtraction](almosthall.md#the-first-reply-on-the-minimal-board) pairs the rest. The first two situations give a further saving by [the cycle criterion](tightpath.md) and [the two-unit result](secondboard.md) with its [extension](lowforest.md). Splitting pairs on moves outside this board, or playing additional moves there by Bob, causes no difficulty after the first reply. In particular we need the first blue move to be on this board.

## A connected board

If Bob takes a single, reply on any internal edge at its vertex. An internal neighbor exists by minimality. The slacks remain positive, and the maximum is now at most two. Indeed every set raised from two to three was touched by the red reply. The whole set has deficiency one after both moves, and dropping vertices whose demands are met cannot reduce deficiency. So the maximum is one or two and gives one of the first two situations.

Suppose Bob takes an internal edge $xy$. The resulting board $H$ has deficiency four, and every proper subset has deficiency at most three. It has at most two zeros, which can occur only at $x,y$. When there are two, the low graph has simply lost the edge $xy$ from the original pseudoforest on vertices of slack one. At least one of the two ends now lies in an acyclic low component. Indeed deleting an edge of a pseudoforest either destroys the only cycle in its component or separates the ends, leaving at most one cycle between the two pieces.

First suppose $H$ is connected. If there are zeros, select one $z$ so that the other, if present, lies in an acyclic low component. Use [the block argument for an opening at deficiency four](fourzero.md#a-choice-leaving-positive-slacks-or-separate-cyclic-tasks) in $H$. Namely the maximal sets of deletion cost one are disjoint blocks. Call an edge good if no block contains both ends.

* If there is no zero, take any good edge. One exists by connectivity.
* If $z$ is outside all blocks, take an incident edge.
* If $z$ is in a block, take an edge from the block to its complement. It is good, and the complement now has deficiency two, since it lost just one.

The new maximum is at most two. The full set has deficiency one after the red move. Thus the maximum is one or two even after dropping exhausted demands. A minimal set attaining it omits the selected zero in the block case, and in the other cases that zero, if present, was touched. So at most one zero remains in the selected minimal board. At maximum one this forces a cycle. At maximum two, if a zero remains, there were two after the blue move. Red moves only raise slacks and delete edges. Thus the remaining low graph is a subgraph of the pseudoforest described above, and the remaining zero belongs to an acyclic component. This gives the second situation.

## A blue bridge

If $H$ is disconnected, each side of the blue bridge is minimal for its deficiency. These deficiencies are positive and sum to four. There is at most one zero on either side.

If the split is one and three, the former side contains a cycle. Initiate the other side by [the opening for deficiency three](lowforest.md#opening-a-connected-board-of-deficiency-three). It leaves a pairing or another cyclic minimal board of deficiency one. The former gives situation 1, the latter situation 3.

If the split is two and two, one side either has positive slacks or has one zero in an acyclic component of its low graph, which is a pseudoforest. Indeed if both sides have zeros use the observation about deleting $xy$. Keep that side and initiate the other with a good internal edge for its own deficiency two. This restores Hall there, giving situation 2.

## A disconnected initial board

The components are minimal for their respective positive deficiencies. If there are three components of deficiency one, each gives a saving by the cycle criterion. The first reply can be internal, even in the blue bridge case, since the initial positive slacks give internal degree at least two at every vertex.

Otherwise we have a component of deficiency one and another of deficiency two. On the first component a first blue move can be answered internally with a pairing left over or a further saving available, as in [the one-unit argument](almosthall.md). On the second component the same alternative holds by [the minimal board argument](secondboard.md). Apply the appropriate rule on the component Bob entered. If a pairing remains, the other component is untouched and gives situation 1 or 2. Otherwise both components allow a further saving, giving situation 3.

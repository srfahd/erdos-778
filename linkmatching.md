# The exact matching obstruction for local links

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [local game on any set of links](linkorders.md) at a loose pair $A$, with the last promised spoke $S$ **missing** $A$. There are two copies in common coordinates. A type is a free edge with exactly one endpoint in $A$. Fix a set of $k$ types. Each copy of these links has its own directed graph of forbidden red orders, applying until the spoke in that copy is taken. Ignore all other restrictions. Blue and Red alternate on the union of the two sets of links and two spokes, Blue first. Either color may choose either copy at each turn.

Start the linked sum at $2\mathbf1_A$ with both spokes counted red. Each red link adds one to both endpoints, each blue link subtracts one from both, and each blue spoke subtracts two at its leaf if it has one. The local objective for Blue is to make the two largest entries sum to at most two.

**Proposition.** If the underlying undirected graph in each copy is a matching, Red can prevent the local objective. The matchings can differ, and the arrows need not be symmetric.

Indeed, in each copy pair the two link slots for the endpoints of every edge of its matching. Pair all remaining link slots arbitrarily on the union of the two copies. Their number is even. Pair the two spokes together. Answer every blue choice with the other member of its pair. Red never takes both endpoints of any forbidden order, so this is legal. The two spokes split, and exactly $k$ of the $2k$ links are red. Each link meets $A$ once and neither spoke touches $A$, so the sum of the linked entries on $A$ is still four. This proves the proposition.

## When the two graphs are identical and symmetric

Suppose instead that the restrictions are the same in common labels in both copies and are symmetric. Two types joined in the common graph cannot both be red before the spoke is taken in that copy. Then Blue has a choice of a local set of types attaining the objective **if and only if** the common graph has a vertex of degree at least two.

The necessity follows above, since restricting a matching to any subset leaves a matching. For sufficiency, use a path on three distinct vertices, naming its middle vertex 1 and its other vertices 0 and 2. The [three-type rule](linkorders.md#a-rule-on-three-types) applies. In the first copy types 1 and 2 cannot both be red, and in the second each of the three types forbids at least one successor. Thus both spokes can be made red, exactly one type blue twice and all other types split. This gives the local objective. If the set of available types is prescribed and larger than three, one can also reserve each extra type as a pair formed by its two copies, answering any red interruption there immediately in the other copy. Should the three-type game fill first, the remaining pairs split by opening one in blue and renewing on a capture. All restrictions involving the extra types can be ignored in proving this positive direction.

In particular, when the only local restriction forbids using both entries of each column from $A$ to an exterior vertex, the conflict graph is a matching. The [two-column result](twocolumns.md) exploits an additional restriction within at least one copy.

This obstruction concerns the local game and its objective. It does not show that Alice can choose the order of the two copies in the full games, or force a strict win in either copy. Exterior moves might also improve a linked bound.

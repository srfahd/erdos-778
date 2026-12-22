# One repeated endpoint at an arbitrary time

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem.** In [Erdős 778(iii)](https://www.erdosproblems.com/778), Bob may answer the first red edge $xy$ by $xz$ with $z$ fresh. Let $m=n-1$ be the number of leaves, with $n$ at least seven. Let $R$ be all red edges between leaves taken while any spoke at $x$ is free. Bob can win provided

* at most one leaf occurs twice in $R$, no leaf occurs three times, and
* the number of interruptions is at most $1+\lfloor(m-1)/4\rfloor$ for odd $m$, or $1+\lfloor(m-2)/4\rfloor$ for even $m$.

Thus one two-edge path is allowed among the isolated edges, at any time. No further restriction, such as a prohibition on taking an unpaid blue image, is imposed. Play after the star closes is unrestricted.

Use the pool of unassigned leaves, splits, promises, involution $p$ and ambiguous four-leaf blocks from [the matching construction](matching_star.md) and its [odd version](matching_odd.md). The terms positive and negative refer to spoke colors. A promised positive is still free and will be taken by Alice. For an undecided split either orientation is allowed. All claims about images and payments below hold for **each** compatible choice of all unresolved correspondences.

## The two starts

In **even order** $m$ is odd. Start with the usual pool of all leaves. We will end with one positive fixed leaf $h$, selecting it only if specifically called for or at completion. The pool ordinarily has balanced signed leaves and an odd number of undecided leaves, or all signs decided with one excess positive. When a sole undecided leaf remains there, promise it positive. Once $h$ has been selected, the remaining pool is even with balanced signed leaves and evenly many undecided ones. Every pair apart from $h$ has opposite spoke signs.

In **odd order** $m$ is even. Bob will favor a center score of two from the outset. At Alice's first move after $xy,xz$, create a special pair $s,t$ with two positive spokes and its internal edge blue. Every other pair will have opposite signs. The remaining pool is even with balanced signed leaves and evenly many undecided ones. Here is the full initialization.

* On a red spoke $xs$, choose a fresh $t$, promise its spoke red and take $st$ blue.
* On an interruption, give each endpoint a distinct partner outside the edge, assigning opposite signs to one pair and two positive signs to the special pair. If both endpoints were fresh, give them fresh partners and split the ordinary pair. If exactly one was fresh, pair it with another fresh leaf as the special pair and pair $y$ with $z$. If the edge was $yz$, give each a fresh partner and use the pair containing $y$ as the special pair. Promise the free positive spokes and play the special internal edge $st$ in blue. The ordinary image of the interruption is initially unpaid.

These choices exist since $m$ is at least six. There is no fixed leaf in odd order.

## Assignments and the only fixed interruption

For ordinary assignments follow the earlier pool rules. Each new endpoint is assigned a distinct partner outside the interrupting edge with opposite spoke signs or a new split, using a four-leaf block in either shortage. Thus each ordinary pair contains a red-touched endpoint, possibly depending on the correspondence. For a pool of odd size three with two new endpoints, assign one endpoint as $h$ and match the other to the remaining leaf, promising $h$ positive if needed. A sole remaining leaf in the odd pool is positive and may be fixed. A single new endpoint in an even pool of two can be matched to the other leaf.

Here and below the final interruption refers to the last **permitted index** in the theorem, whether or not Alice reaches it.

* In even order the pool before interruption number $j$ has at least $m-4(j-1)$ leaves, counting an earlier selection of $h$ as removal of at most one leaf on that turn if selected to handle a fixed interruption. Thus before any interruption it has at least one leaf. Unless this is the final interruption it has at least five. A pool of even size two cannot present a shortage after $h$ was selected early, since that selection used only one leaf instead of four on its turn.
* In odd order there are at least $m-2-4(j-1)$ pool leaves, allowing two missing leaves if the special pair was formed on a red spoke. Thus before any interruption except the final one the pool has at least four leaves. If the last two are used together, pair them with each other and use the fixed-interruption rule below. If fresh, their spokes form a split.

If an interruption could be fixed for some choices in an ambiguous block and not for others, force a nonfixed choice now. An edge between corresponding sides of a single unresolved block can be made nonfixed by choosing the orientation of its split. Take its appropriate blue spoke now and promise its mate red. Record the resulting leaf debt as described below, without an additional blue move.

Otherwise a fixed interruption $aa'$ can only join partners in an ordinary assigned pair or exhaust the two-leaf pool in odd order. The special pair is already occupied. In the first case exactly one endpoint, call it $a$, has appeared in an earlier red interruption, so the one repetition is used up. In the second case the final interruption has been reached. There is at most one such interruption. Indeed any fixed interruption using an assigned pair removes no new pool leaf, leaving at least four more leaves than the lower bound on every subsequent turn. No future red interruption can touch $a$ or $a'$.

Respond immediately with a blue edge $g$.

* In even order select $h$ from the pool, choosing an undecided leaf and promising it positive if available, otherwise choosing a positive one. Play $g=ah$. The image $p(g)=a'h$ is also free.
* In odd order play $g=as$ using either member of the special pair as $s$ so that both $g$ and $p(g)=a't$ are free. If $a$ had an earlier red neighbor, choose $s$ distinct from that neighbor. The other endpoint $a'$ had no earlier red neighbor. In particular these links were never a red edge or a mirror of one. A repair of an earlier doubly red orbit, defined below, cannot touch $a,a'$ since such a repair uses only red-touched vertices in complete partner pairs. In the two-leaf final case neither endpoint had an earlier incident edge.

The free edge $p(g)$ stays free. No later ordinary images or repairs use it because no later interruption touches the exceptional pair and the pair is preserved by $p$.

## Captured images

For each compatible $p$ maintain a target set of blue leaf edges. Include the special internal edge in odd order and $g$ if used. For each two-element orbit of leaf edges containing at least one red interruption, use the following rule.

1. If there is a single red edge, include its blue image.
2. If both $ab$ and $a'b'$ are red, where $a'=p(a)$ and $b'=p(b)$, include the two blue edges $ab'$ and $a'b$ instead.

In rule 2 all four endpoints are distinct. An orbit sharing the fixed point $h$ cannot be doubly red. In even order $h$ first enters play on the final interruption or when the repetition has already occurred. A cross edge in rule 2 cannot be red, since that would produce two repeated endpoints among these four. Nor can it be the image of another red edge since its image is the other cross edge. Different repairs use disjoint sets of edges, as the cross orbit uniquely specifies the repaired orbit. The special blue internal edge is fixed and hence distinct. The blue edges of a repair cannot meet the exceptional pair of a fixed interruption, since this would use both of its endpoints on red edges in addition to the fixed red edge.

This proves that all target blue edges are distinct, are disjoint from red, and have precisely the required number, namely $|R|$ in even order or $|R|+1$ in odd order, using the current red set. The two edges of a repair cancel the red contributions on their four leaves and form a complete orbit. The changed rule is legal even if Alice deliberately captures an intended blue reply. In that case the single previous target removed from the set is her new red move, which was necessarily unpaid. Every previously paid blue edge therefore stays a target for every compatible choice. Resolving a block only restricts these choices.

## Timing

Except for the specified responses above, Bob on an interruption pays any common outstanding target if one exists. If none is common, resolve an unresolved block by opening a split blue and promising its mate red. This is possible because absent an unresolved block all targets are determined. Once all targets are common, their number rather than their individual history governs the timing.

When Alice opens a split, take its mate. On an undecided pool spoke, take another such spoke and leave both signed leaves in the pool. When she takes a promised spoke, pay a common outstanding target if possible. If there are debts but no common one, resolve a block as before. If no debts remain, open an intact split in blue or use two undecided pool spokes, taking one blue and promising one positive, while any undecided signs remain.

Let $D$ be the common **number** of unpaid targets. On Alice's turn the actual red minus blue spoke count is $-D$ in even order and $1-D$ in odd order after initialization. This follows by counting turns. The intended final center score is respectively one or two. In particular Alice always has a free spoke left. On Bob's turn following a promised spoke the actual imbalance is one higher, so if no undecided signs remain, precisely $D$ promised spokes are still available. If he has neither a debt nor an undecided sign left the star is complete. Alice therefore takes the last spoke, all payments are made, and Bob starts the leaf game.

## Comparison

Complete the involution on the pool by opposite signs, with the fixed excess positive in even order if needed. Let $c$ be the initial scores of the leaf game and $F$ the sum of maximum and minimum. Except for the fixed interruption, the occupied leaf graph is invariant and scores cancel under $p$, apart from the one positive fixed sign in even order. The two positive spokes on the special pair in odd order cancel its blue internal edge.

Without a fixed interruption the two largest entries of $c+p(c)$ sum to at most two. If there was a fixed interruption, in even order $c+p(c)$ is one on each of $a,a'$ and zero elsewhere. In odd order it is additionally minus one on each of $s,t$. The free board is now carried to itself by $p$ with a single redirection. The free edge $p(g)$ that would map to $g$ is sent to itself instead. This is a bijection. In two plays linked by that bijection with opposite colors, the sum of the two final vectors after relabeling one gains just the difference of the incidence vectors of $g$ and $p(g)$, in either sign. Thus exactly one of $a,a'$ receives two, the other zero, and all other coordinates are nonpositive.

The [comparison inequality](two_even.md) now gives Bob a first-player win with $F$ at most zero. Indeed two strict red strategies as first and second player would force two final values at least two by parity, whose sum exceeds the sum of the largest two entries of their linked vectors. A strict second-player win for Alice would give the first-player strategy by stealing. In even order the minimum score is at most minus one. In odd order exclude the all-zero ending by the [last exchange](starinterrupt.md) so some score is at most minus two. At least two leaf edges are free, since at most twice the interruption bound plus one have been used. This covers the center in both orders.

## Checks

Run `python3 -B one_repeat.py` in the same directory as [the even-order simulation](matching_star.py). The [test](one_repeat.py) exhausts 12,060 permitted continuations at order seven and 36,498 at order eight for its deterministic choices. It also samples 250 plays at each of ten higher orders up to 31. It checks every compatible target set at each sampled position, including captured images, and both signs of the redirected discrepancy at the end. The theorem does not depend on these checks.

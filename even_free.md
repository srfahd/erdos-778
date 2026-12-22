# One repeated leaf in even order, without a numerical bound

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [one-repeat argument](one_repeat.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778).

**Theorem.** For even $n\ge8$, Bob may answer red $xy$ by blue $xz$ with $z$ fresh. He can win if the red moves between leaves while a spoke at $x$ is free form a matching with at most one two-edge path in place of one of the edges. There is no bound on their number beyond this hypothesis. Once the spokes are full, play is arbitrary.

We use the usual pool, reserved splits and promises. An ordinary pair has opposite spoke signs. Every assigned ordinary pair contains a red-touched leaf. Except at a three-leaf exhaustion specified below, the involution $p$ has one positive fixed leaf when complete. The intended final center score is one.

## Before the last three leaves

Apply the even-order rules in the one-repeat proof, with two clarifications.

* Prioritize the immediate image when both endpoints of an interruption are new. Even in an ambiguous block that image is known. Thus, until the sole repetition, every unpaid image meets a red-touched leaf for every compatible correspondence. Indeed the interruption defining such an image had an assigned endpoint. If that endpoint was untouched, its partner was red-touched. In particular with no repetition so far no image has been captured.
* An interruption which could be fixed or nonfixed in an unresolved block is made nonfixed immediately as before. If a red edge $uu'$ is fixed on a previously assigned ordinary pair, precisely one member $u$ was previously red-touched. This consumes the repetition. With an available pool, select the positive fixed leaf $q$ from it as in the one-repeat argument, and answer $uq$ in blue. The remaining pool is now even. Use [the even-pool assignment](matching_odd.md) from now on, including the shortage with exactly two undecided leaves. If both last leaves of this even pool are later used together, pair them with each other, splitting their spokes if fresh. Write $vv'$ for this new fixed edge. Take $uv$ in blue. Both links and their images were available when needed because the pool pair was untouched. No further interruption can touch these two red pairs. The [shared-endpoint lemma](shared.md) applies to $uu',vv'$ with blue $uq,uv$. This is the only possible second fixed edge in this case.

If the odd pool has one leaf left when it is used, it becomes the positive fixed point $q$. The edge $qw$ meets an assigned endpoint. If $w$ was untouched its mate was touched, so an attempted capture $qp(w)$ would repeat two vertices. If $w$ was already touched the repetition has been spent. Thus this shared-point orbit cannot become doubly red. If a fixed edge $uu'$ later appears, use $uq$ as above. The links $uq,u'q$ cannot be occupied by the earlier $qw$ or its image. Indeed the pair of $w$ now has both endpoints touched in the only case where a repetition is still available. Any additional interference at $q$ would repeat $q$ and preclude the later fixed edge.

These cases, ordinary images, four-endpoint repairs of captured images, and the original spoke rules work unchanged when the numerical bound is removed. In particular $q$ selected in response to a fixed edge cannot itself repeat. The only other way a fixed point is selected before completion is the next case.

## The last three leaves

Suppose an interruption exhausts a pool of three by using two new endpoints. These three leaves are either all undecided or have signs $+,+,-$. Write the red edge as $ha$ with $h$ positive, promising it positive if undecided. Let $b$ be the third leaf. Take **the edge $ab$ in blue**. If $a,b$ are undecided, reserve their spokes as a split. Thus their signs are opposite but their roles may still change.

There are two interpretations.

* If $a$ is positive, fix $a$ and pair $h,b$. The two leaf edges are ordinary images of one another.
* If $a$ is negative, fix $b$ and pair $h,a$. The red $ha$ is a fixed edge with blue correction $ab$, whose image $hb$ is free. This fixed edge did not consume the repetition.

If an interruption touches this triple before the split is settled, and is not $hb$, use the second interpretation immediately by taking the spoke at $a$ in blue and promising the spoke at $b$ red. Carry the corresponding ordinary leaf payment as a debt. Such an interruption joins the triple to an exterior leaf, so it cannot require a choice to avoid a fixed outcome inside another block. Other ordinary interruptions do not need the interpretation of the triple. Its split can also be opened or answered by the usual spoke rules.

The exceptional red move **$hb$** is treated separately below. Until it occurs, or if it never occurs, the following checks justify the two interpretations.

1. In the first interpretation a doubly red orbit through the fixed point $a$ is impossible. It would have to contain $ha$, whose mate $ab$ is already blue, since $a$ can occur at most twice. In the second interpretation a doubly red orbit through $b$ would have to use two edges to an ordinary pair. The pair $h,a$ is excluded by the blue edge $ab$. Every other such pair already had a red-touched endpoint, so two different vertices would repeat. A later four-endpoint repair involving the ordinary pair $h,b$ in the first interpretation is handled by the original repair rule. No such repair can involve $h,a$ in the second interpretation, as that would require both to repeat.
2. A fixed edge on an exterior pair $uu'$ must consume the repetition. Answer it by **$au$**, with $u$ the previously touched member. This works even before the signs on $a,b$ are known. In the first interpretation this is the usual single correction with fixed point $a$. In the second there are two fixed red edges $ah,uu'$ and blue corrections $ab,au$. Use the shared-endpoint lemma with fixed point $b$. There has been no earlier interruption between these two pairs. In fact before the fixed move, $h,a$ already had a red incidence, and a previous red edge from $b$ to this exterior pair would have left both members touched or already used the repetition. Hence the corrections and their required images are available, and no future red move can touch either red pair.

In particular the number of blue targets remains equal to the number of red interruptions, and the payment and timing argument applies. The two interpretations always agree on the blue responses already made. A split on the triple is settled separately from any ambiguous four-leaf block.

## If $hb$ becomes red

The only repeated vertex is now $h$. No further red interruption can meet any member of the triple. No exterior vertex had an earlier red link to the triple, since $h,a$ were already red-touched by $ha$ and an earlier red link to $b$ would have used the repetition at $b$ on $hb$. Thus the exterior $W$ consists of ordinary pairs with a red matching and its blue images. There are no earlier repairs and no fixed edges there.

Count one unassigned blue correction $g$ for $hb$ as a debt. Until all signs are settled, Bob answers a red opening of a split by its mate. At his other turns he opens any undecided split in blue and promises the mate red. Record the ordinary images of new interruptions as additional debts. Every such interruption joins previously untouched leaves. Each one's partner has been red-touched. Thus all these payments are protected, as are the previous debts by the priority rule above. The eventual correction will meet $h$ and is also protected.

Stop on a Bob turn as soon as all signs are decided, possibly immediately after $hb$. If Bob himself settled the last split, wait for the next Alice move and add any new interruption and image to the accounts. Write $D$ for the number of unpaid blue leaf moves, including $g$. On Alice's turn the actual spoke imbalance is $-D$ and on Bob's turn $1-D$. The intended imbalance is one. Hence on stopping there are exactly $D$ free spokes, all promised red. Bob can start the remaining leaf game immediately, provisionally counting these spokes as red and all $D$ debts as blue. **Play a free edge of this game first. Keep $g$ reserved for a later payment.**

Indeed, when Alice takes a promised spoke Bob pays a debt. All debts are protected until her last such move, when he pays the last debt immediately. If the leaf game runs out on an Alice move with debts left, Bob pays one debt first and continues while possible. Any extra move in blue on a promised spoke only decreases the actual scores relative to the provisional coloring. Thus a first-player Bob win in the provisional leaf game suffices.

Before choosing $g$, the triangle has signed scores **$3,1,-1$** in some order, with three at $h$. Its internal edges are all occupied. Pair $aw$ with $bw$ for every $w\in W$. These splits keep the sum on $a,b$ zero and have no effect on the scores at $W$. Their interleaving leaves Bob to start the game on $`W\cup\{h\}`$. All edges from $h$ to $W$ are still free before the correction.

## Choosing between two corrections

The occupied graph on $W$ has maximum degree two, being a red matching and its opposite blue matching. Its involution $p$ preserves the graph and reverses the signed scores $c$ there. Choose any $z\in W$. Compare the two possible payments
```math
 g_1=h p(z),\qquad g_2=hz.
```
Both are legal. We show that Bob as first player wins the maximum-plus-minimum comparison on at least one of these two corrected boards.

Relabel the first board by $p$ on $W$ fixing $h$, then swap $h$ and $z$. The sum of the relabeled first score vector and the second score vector vanishes except at
```math
 h:\quad 1-c_z,\qquad z:\quad 1+c_z.
```
Indeed, just before the swap, the first scores there are $2,-c_z-1$, and the second scores are $2,c_z-1$. The edge $hz$ is occupied in both boards. Map each free move of the relabeled first board to the identical move of the second, except that **$zk$ is sent to $hk$ for each occupied neighbor $k$ of $z$ in $W$**. These are precisely the discrepancies, so this is a bijection.

Suppose Bob loses as first on both boards. Red can force a strict win as second on both, hence also as first on either with any prescribed opening by [strategy stealing](adaptive.md#1-a-stronger-game). Link the two plays by the bijection with opposite colors. A redirection contributes $+1$ at $z$ and $-1$ at $h$ if the transformed move is red and the reverse if it is blue. We may prescribe the sign of **one** redirection. For a positive sign open the first board in red on $zk$. For a negative sign open the second board in red on $hk$. In either case use Red's second-player strategy on the other board. The linked Red strategies supply all opposing moves.

Let $d$ be the occupied degree of $z$ in $W$. If $d=1$, then $c_z$ is zero or $\pm2$. If $d=2$, then $c_z=\pm1$ since the two occupied incidences have opposite colors. For nonzero $c_z$ prescribe the sign opposite to it, and for zero either sign. When $d=1$ the final two entries are zero and two in some order. When $d=2$ the first redirection makes the entries one each, so either sign of the other again gives zero and two. Even an isolated vertex would already have the required two entries from $c_z=\pm1$.

The two largest entries of the linked sum therefore add to two. All final scores are odd. Two strict Red wins would give two maximum-plus-minimum values each at least two, contradicting [the comparison inequality](two_even.md). Bob can choose a winning correction by finite determinacy. A leaf score of at most minus one covers the center. This completes the exceptional case.

In every other case the single-correction or shared-endpoint arguments give the same conclusion. There are at most $(m+1)/2$ interruptions for $m=n-1$ leaves, so at most $m+1$ leaf edges have been used. In particular enough edges remain for the cited terminal comparisons.

## Checks

Run `python3 -B even_free.py` with [one_repeat.py](one_repeat.py) and [matching_star.py](matching_star.py) in the same directory. The [test](even_free.py) exhausts 176,692 distinct nonterminal states at order eight for deterministic choices of partners and responses. It checks all 126,997 transitions from those states into the terminal comparisons, including 3,164 into the two-correction comparison. For that case it checks all choices of $z$, both free graphs, the bijection, and both signs of any unprescribed redirection. A further 1,500 sampled plays cover even orders from eight through 26. The tests stop at the comparison and do not replace the game-theoretic proof.

For an independent check run `python3 -B compare_even.py`. This [second script](compare_even.py) uses a fixed involution without fixed points on four or six vertices. It tests all invariant occupied graphs for which the chosen vertex has degree at most two, and all indicated scores and allowed redirection signs. Relabeling puts every such involution and designated vertex in this form. There are 52 and 992 tests respectively.

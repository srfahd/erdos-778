# Two arbitrary repeated leaves in odd order

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the single-center opening](duelodd.md#opening-and-payments) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The order $n\ge9$ is odd. Start with red $xy$, blue $yt$. Separate the pairs $yu,tu$ for all other vertices $u$ and omit play in those pairs. The $m=n-3$ remaining vertices are the leaves. The other edges at $x$, including $xt$, are the spokes. An interruption is a red edge between leaves while a spoke is free.

**Theorem.** Bob wins when at most two leaves occur more than once among the interruptions. No bound on their degrees or on the number of interruptions is needed. The repeated leaves need not be announced, they need not be adjacent, and the rest of the interruptions may include any disjoint matching. Play touching $y,t$ or after the last spoke is unrestricted.

Call a repeated leaf a hub. The interruption graph $R$ is a forest, since a cycle needs three hubs. It has at most $m-1$ edges. In particular a dominating edge would be the central edge of a spanning double star, possibly a single star. Every other red edge must meet it. Once two hubs are present no other leaf can be touched twice.

## Conventions

Fix an arbitrary pairing of the leaves, writing $a'=p(a)$ for a partner. A red internal edge $aa'$ marks the pair $A$. Other interruptions are ordinary. Use the usual rule on intact spoke pairs $xa,xa'$ and promise $xt$ red. On a red move from an intact spoke pair take its mate. On a promised red spoke open a fresh pair in blue if available, promising its mate red. Defer payment for a new mark by opening a fresh pair in the same way, unless specified otherwise. If a promise or mark requires such an opening but there is no intact pair, this is the **payment turn**. Count every remaining promise as red. The signs in each pair are then opposite units. If $k$ debts are pending there are exactly $k$ promises. Indeed at an Alice turn the number of promises is one plus the number of unpaid blue moves in the leaves.

Unless specified otherwise, answer an ordinary interruption by its image. A previously completed ordinary orbit consists of one red edge and its blue image. A block comprises the four links between two pairs.

We repeatedly use these facts from [the payment proof](doublemany.md#leaf-comparisons). Write $T=c+p(c)$ for the scores in the leaves plus their partner images. Completed ordinary orbits contribute zero. A mark contributes two on its pair. A blue link contributes minus one on each member of each of the two pairs. A full blue orbit therefore cancels the two marks at its ends.

* An effective correction $g=az$ for a mark on $A$ contributes, with the mark, one on $A$, minus one on the pair of $z$. Its free image $a'z'$ is the only free edge whose image is occupied. These data suffice even when the occupied $g$ itself is red. Redirect $a'z'$ to itself in the free-edge bijection, using $p$ elsewhere. Either sign in the linked sum leaves one two and one minus two.
* With that correction and another mark $bb'$ take $f=a'b$ if $b,b'$ are outside both pairs, with $p(f)$ free. Use [the two-link comparison](odd_free.md) with free images $a'z'$ and $ab'$. Exchange them in the free-edge bijection, prescribing the first red opening at $a'z'$. The linked sum is zero or has one two and one minus two.
* A protected debt is a free edge which cannot become red while a spoke remains. If all debts are protected on a payment turn, [start virtual play](even_free.md#if-hb-becomes-red) on the leaves counting them as blue. Pay one on each subsequent red spoke. If the leaf game runs out, pay debts whenever possible and take extra blue spokes if necessary.

With no discrepancy use signed symmetry. Every comparison starts with Bob on the leaves, with at least $\binom m2-2(m-1)\ge5$ moves there. Hence the [comparison inequality](two_even.md#a-comparison-up-to-one-edge) and [last exchange](starinterrupt.md#signed-symmetry-and-terminal-exchanges) give a nonpositive maximum plus minimum and a minimum at most minus two. This covers the center. Extra blue spokes in a simulation can only help.

## Before the first mark

Use ordinary images, except at the **first** double contact in a block. Up to renaming, there are red $az,az'$ and blue $a'z'$, with $az'$ the new interruption. The red edges share an endpoint because an orbit cannot have both its edges red. Play **$aa'$ blue**, leaving $a'z$ free.

This acts as an effective correction $g=z'a$ for a fictitious mark on the pair $Z$ of $z$. Indeed $T$ is one on $Z$ and minus one on $A$, with the sole free image $a'z$. Neither $A$ nor $Z$ can receive a real mark, since $aa'$ is blue and $zz'$ would create a triangle.

Keep answering ordinary interruptions by their images except that on red $a'z$ take $zz'$ blue. The whole six-edge graph on $A,Z$ then cancels, leaving no correction. No further preventive action is needed in this branch.

Defer all real marks. On the payment turn group them two by two and reserve one full blue orbit per group. These links are untouched and protected, since a red link would make two new hubs in addition to $a$. If a real mark $bb'$ remains loose, reserve $bz$. Both links $bz,b'z'$ are free and the payment is protected, since either link in red would make $b$ or $b'$ and a member of $Z$ hubs in addition to $a$. Use virtual play. With the effective correction still present, $bz$ is exactly the second correction of the two-link comparison. Without it $bz$ is an ordinary single correction. This finishes the preventive branch, including the case of no real marks.

## A mark before any double contact

Suppose the first mark is $aa'$. If an earlier interruption missed $A$, then no marked pair can ever dominate. Indeed $A$ has an interruption outside it and every other pair has $aa'$ outside it. Use [grouped payments and the linked comparison](degreeduel.md#an-online-version) with the ordinary rules, including the current mark. The proof there needs the absence of domination only for a marked pair, and its move-count test follows from the forest bound.

If all earlier interruptions meet $A$ and at least one exists, choose one $az$. The other two links $az',a'z$ are free, since no block had two red contacts. Pay **$az'$ blue** immediately. Its free image $a'z$ cannot become red since it would create a triangle. Go to the settled correction below.

Otherwise $aa'$ is the sole interruption. Defer its payment as usual. We will also use this state after a sequence of balanced blocks. Each such block between $A$ and another pair is full, with both red edges disjoint and both blue edges disjoint. They contribute zero to every score separately. There have been no other interruptions, and the one debt for $A$ is still unpaid.

## Keeping the completed blocks balanced

From this state keep the spoke rule. If an interruption misses $A$, return to grouped payments and the linked comparison just as above. This applies also to a second mark. All the previous balanced blocks are invariant under $p$ as occupied sets and each gives zero scores. Although their colors differ from ordinary images, no new mark can touch their exterior pairs, since each such pair is connected through $A$ by a red path. Thus grouping and the linked bound on the free graph are unchanged. No marked pair can dominate.

If instead a new interruption $az$ touches $A$, the block to $Z$ is untouched. Play **$az'$ blue** and transfer the debt to the ordinary image $a'z'$ of $az$. The other link $a'z$ cannot be red by the triangle condition. Continue splitting any intact spoke pair opened by Alice. At the next other move do the following.

* On red $a'z'$ take $a'z$. This completes one more balanced block and restores the debt for $A$.
* On a promised red spoke take $a'z'$. There is now a settled correction $az'$ and no debt.
* On a new mark take $a'z'$ and keep the new mark unpaid.
* On another ordinary interruption $e$ take $a'z'$ and transfer the debt to $p(e)$.

The last three cases all settle the correction $az'$. The one-promise surplus at Alice turns is unchanged. In the last case the block of $e$ was untouched. If Alice takes $p(e)$ before payment, use the other two crosses in that block as the two blue payments, one immediately and one as a debt. The four edges then have zero contribution. Indeed the four endpoints are distinct and the two red edges are disjoint. A third red crossing would create two hubs in that block. If $A$ is absent this gives three hubs counting $a$, and if $A$ is present both $a,a'$ have already repeated and any additional crossing would create a third hub. This also excludes an earlier red crossing by the time of capture. Hence the two replacement edges are free and protected.

## A settled correction

Here $aa',az$ are red, $az'$ is the correction, and $a'z$ is free and protected. There is a hub at $a$. Keep using ordinary images. If a transferred ordinary debt or its replacement is still present, pay it on the next promise or new mark, leaving that mark unpaid when applicable. Thus if an ordinary debt is still outstanding no other mark beyond $A$ needs payment. Images of other ordinary interruptions cannot be that debt, its preimage already being occupied. Once it is paid, defer new marks in the usual way. If the preceding move paid a debt with no intact spokes left, continue until the next promise or mark to reach the payment turn.

On the payment turn group all marks except $A$ two by two as before. No red link between them can coexist with the hub at $a$. If one loose mark $bb'$ remains, proceed as follows.

* If it is on $Z$, reserve $a'z$ to cancel both marks. The two blue edges $az',a'z$ form a full orbit, and the original $az,a'z'$ are a completed ordinary orbit.
* Otherwise reserve $a'b$, naming $b,b'$ to ensure an intact orbit. Any red link between these marked pairs must have the form $ab$, up to this naming. Indeed $a'b$ red would make $a',b$ further hubs, and two links at $a$ would give a triangle. Thus either no link was taken or only $ab,a'b'$ have been used as an ordinary orbit. An earlier balanced block cannot occur here since both its exterior leaves were touched after both hubs became known. The payment $a'b$ is protected by the same count of hubs. It gives the two-link comparison with the settled correction.

Start virtual play. With no loose additional mark the settled correction alone suffices.

## A payment turn with only balanced blocks

It remains to consider the payment turn with $aa'$ unpaid, one promised spoke $S$, and only completed balanced blocks besides $aa'$.

If there is no block, choose another pair $B$. The signs on both pairs are opposite units, including the provisional red $S$. Reassign partners across $A,B$ so that each vertex of $A$ has a mate in $B$ of opposite sign. Take the internal edge of $B$ in blue. It is now the ordinary image of the sole red interruption. No earlier payment or future spoke split conflicts with this reassignment. Resume the procedure before the first mark, with one red promise and no debt. A second reassignment is impossible since a new mark would require a second interruption.

With at least one balanced block, $a,a'$ are the two known hubs. Name the positive one $a$. Their current scores are $2,0$ respectively. **Change $p$ to fix each of $a,a'$ individually**, leaving other partners as before. The free graph is still invariant and $T$ now vanishes outside $a$, where it is four.

If a free link $az$ remains, take it blue now, keeping $az'$ free. Until the last spoke or another mark, use ordinary images under the new involution. If Alice takes $az'$, then $az$ becomes its paid ordinary image. Repeat the rule with another free link at $a$ if possible.

* On the last spoke, compare with $T$ equal to two at $a$ and minus one on $Z$. Redirecting $az'$ to itself gives one two and one minus two.
* On a mark $bb'$ both links $ab,ab'$ were free before the current correction and have no ordinary occupation. Indeed any such red link would now cause a third hub. A blue ordinary image there requires such a red link. Both links are protected for the same reason. If $B=Z$, reserve $az'$, giving $T=0$ and an invariant free graph. Otherwise reserve $ab$. Now $T$ is one on $B$ and minus one on $Z$. Exchange $az'$ and $ab'$ in the free-edge bijection, prescribing the red opening $az'$. The discrepancies are plus one at $z'$ and minus one at $b$, and either sign of plus one at $b'$ and minus one at $z$. This is again a valid comparison. Start virtual play.

## When the positive hub runs out of links

If no new blue link can be chosen, it is Bob's turn with $S$ still free. All leaf edges at $a$ have been taken. The provisional score of $a$ is two and the other leaves have signed symmetry. Bob plays first on these other leaves, treating red $S$ as a pass. A pass cannot hurt him. After a pass take a free leaf edge as an extra blue move, retaining it in the simulated play until the simulated strategy wants it in blue, when another extra blue of his choice replaces it. The resulting scores only decrease. If no extra edge is available simply finish. Thus on the other leaves the final maximum plus minimum is nonpositive.

If $S$ is red, the total score on the other leaves is at most minus two. Indeed $x,a$ score two each and $y,t$ sum to zero. A minimum at most minus two gives the win. If $S$ is blue, $x$ scores zero. When $S$ touches $a$, its score drops to zero as well. If the blue $S$ misses $a$ and is not $xt$, the other leaves again sum to at most minus two since Bob played last and $y,t$ sum to zero.

Only a final blue $S=xt$ and all other leaves scoring zero remain dangerous. There are at least three moves when this procedure starts, since at most $m-1$ interruptions have occurred. At the Bob turn with three moves left, if such a completion exists write its moves as blue $b$, red $e$, blue $S$. Take $e$ in blue instead. On red $S$ take $b$, decreasing both endpoints of $e$ by two. On red $b$ take $S$, exchanging colors on the two distinct edges away from $a$. In either case the maximum is at most two and the minimum at most minus two. This completes the proof.

## Checks

Run `python3 -B twohubs.py`. The [test](twohubs.py) explores 11,565 distinct states at $m=6$, using the number of intact spoke pairs and inferring the number of promises from the debt count. Spoke signs cancel except at the change to two fixed partners, where both choices of positive hub are checked. After reassignment it uses a representative ordinary orbit. The checker verifies the payment and free-image invariants and all unprescribed signs in 2,853 comparisons. It reaches 576 repairs of a transferred debt, 96 isolations and 942 returns to the grouped-payment proof. It also samples 800 paths over four larger orders. Neither the grouped-payment result nor the terminal game comparison relies on these checks.

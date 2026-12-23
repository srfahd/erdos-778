# Any number of disjoint stars of arbitrary sizes

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use either of two openings for [Erdős 778(iii)](https://www.erdosproblems.com/778).

* In [the two-center game](doublemany.md), $n\ge8$, the first red edge is $xy$, the $m=n-2$ leaves exclude $x,y$, and the spokes are the other edges at either center.
* In [the odd single-center game](duelodd.md), $n\ge9$ is odd. Answer $xy$ by blue $yt$. The $m=n-3$ leaves exclude $x,y,t$. Split the crossings at $y,t$ as in that proof and omit these pairs. The remaining spokes are the other edges at $x$, including $xt$.

In the second opening the spoke rule itself works for any even number of leaves.

An interruption is a red edge between leaves while a spoke remains free. Let $R$ be their graph on the $m$ leaves. After the last spoke there is no restriction.

**Theorem.** Bob wins in either setting if $R$ is a star forest. There is no bound on the number of stars, and their centers and degrees need not be known in advance. Isolated vertices are allowed.

## The first phase

Fix a pairing of the leaves with one singleton allowed if $m$ is odd. Write $i'=p(i)$ for the partner, with the singleton fixed. Mark a pair when its internal edge becomes red. A leaf already incident to an interruption is called touched.

Follow [the usual spoke rule](doublemany.md#spokes-and-unpaid-internal-moves), or its [one-center version](duelodd.md#opening-and-payments), answering ordinary interruptions immediately by their images and deferring all internal payments. Stop on the first Bob turn following a promised spoke or internal interruption with no intact spoke pair. With $k$ marks there are exactly $k$ free spokes, all promised red, and $k$ unpaid blue payments. Count the promises as red, giving opposite contributions on paired leaves and zero at a singleton.

There is one earlier stopping rule below. Its purpose is to keep a marked pair from running out of free links in a spanning star.

## Early stop

Before or at the ordinary stop, if an interruption completes a star centered at a nonsingleton leaf, having $m-2$ edges and no other interruptions, let $v$ be its center and $w$ the only isolated vertex. **Take $vw$ in blue immediately** in place of the usual response, even if an intact spoke pair remains. No further interruption is possible. An edge missing $v$ would reuse one of its neighbors, making that neighbor a second center adjacent to $v$.

There is at most one marked pair, necessarily $v,v'$ if it exists. No grouping has occurred, and all prior blue edges among leaves are images of ordinary interruptions, hence avoid $v$.

* If $w=v'$, there is no mark. Write $vz$ for the current interruption. Leave its image $v'z'$ free, with the blue $vv'$ in place of that payment.
* If $w\ne v'$, charge the blue $vw$ to the red mark $vv'$. Its image $v'w'$ is free, since its preimage $vw$ was free, and stays free. If the new interruption is ordinary, defer its usual image in place of the outstanding payment for the mark. If the new interruption is the mark itself, nothing is owed.

Finish splitting the spokes. On Alice's turn the number of red promises is one plus the number of debts. On a promised red spoke open a fresh pair in blue if possible, otherwise pay a debt if one remains, otherwise start on the leaves. On a red move from an intact spoke pair take its mate as usual. Thus Bob starts the comparison on the leaves with all payments made.

With $c$ the scores on the leaves, in the first case $c+p(c)$ is minus one on $v,v'$, one on $z,z'$ and zero elsewhere. In the second it is one on $v,v'$, minus one on $w,w'$ and zero elsewhere. Count a singleton twice in these formulas. Redirect the sole free image to itself in the free-edge bijection, using $p$ on the other moves. Either sign in the linked sum leaves one two, one minus two and all other entries zero.

## Protected payments at the ordinary stop

An interruption cannot join two already touched leaves, since its endpoints would become adjacent centers. Similarly no red link can exist between two marked pairs, even from before they were marked. Such a link together with their two marks would give a path of length three. All links between marked pairs are therefore available and protected, meaning that Alice cannot take them until the spokes are full.

With no marks use signed symmetry. With at least two marks use [the several-mark procedure](doublemany.md#several-marked-pairs). Group the marked pairs two by two and reserve one full blue orbit per group. For an odd number of marks reserve one more blue link from the leftover marked pair to any grouped pair. All payments are protected.

For a single marked pair $A$ having a red link to another leaf, all its red links have the same endpoint $v$ in $A$. Its mate $v'$ can never be touched again. Some other leaf $z$ is not joined in red to $v$, by the early rule. Both $vz$ and $v'z'$ are free, since $v'$ had no red link. Reserve $v'z'$ as a protected payment, allowing $z$ to be the singleton.

For a single marked pair $A$ with no red links but at least one other interruption, reserve a link from $A$ to any other touched leaf. Both it and its image are free, and this payment is protected since both endpoints are touched.

In these cases start [virtual play](even_free.md#if-hb-becomes-red) immediately with all payments counted as blue. Answer each real promised red spoke by paying a debt. If the leaf game runs out first, pay a debt whenever possible and take an extra spoke blue if necessary. This only decreases scores. Each full orbit cancels two marks in $c+p(c)$ and leaves the free graph invariant under $p$. A single leftover correction is handled as in the early stop with $w\ne v'$.

## A solitary interruption

The sole remaining case has just one interruption $aa'$ and one red promise. Choose any other nonsingleton pair $B$ with members $z,z'$. Pay $g=az$ immediately. Answer ordinary interruptions by their images, except for the first contact with the remaining three links between $`A=\{a,a'\}`$ and $B$.

* On red $az'$ take $a'z$, the usual image. The correction stays $az$.
* On red $a'z'$ the earlier $az$ becomes its paid image. Take $a'z$ as the new correction.
* On red $a'z$ take $a'z'$. This gives the **same comparison data** as a single correction $a'z$. Indeed $aa',a'z$ red and $az,a'z'$ blue give one on $A$ and minus one on $B$ in $c+p(c)$. The only free image with occupied preimage is $az'$, the image of $a'z$.

After any of these events the only remaining link joins the nonrepeated member of $A$ to $B$ and cannot become red. Thus the effective correction $g$ and the free image $p(g)$ are preserved in all cases. Before the first contact, keep $g=az$.

If Alice takes the last spoke, Bob starts on the leaves with one correction. Otherwise at the next internal interruption $bb'$ start virtual play with one protected debt. Rename the members of $A$ so that the effective correction is $az$.

* If $bb'$ marks $B$, there was no red contact between $A,B$. Reserve $a'z'$ to cancel the two marks.
* Otherwise reserve $a'b$. The links between these two marked pairs were untouched. Use [the two-link comparison](odd_free.md) with free images $a'z'$ and $ab'$. This also works for the third contact case, as it uses only the stated comparison data. In detail $c+p(c)$ is now one on $b,b'$, minus one on $z,z'$ and zero elsewhere. Exchange the two free images in the free-edge bijection. Prescribe a red opening at $a'z'$ in the first play. Its discrepancy is plus one at $z'$ and minus one at $b$. The other free image contributes either sign of plus one at $b'$ and minus one at $z$. The sum vector is zero or has one two and one minus two.

## Conclusion

In every comparison [strategy stealing and the comparison inequality](two_even.md#a-comparison-up-to-one-edge) give Bob a nonpositive maximum plus minimum on the leaves. At most $m-1$ interruptions have occurred, leaving at least
```math
 \binom m2-2(m-1)\ge5
```
moves on the comparison board after payments. At even order the final leaf scores are odd and cover the centers. At odd order the [last exchange](starinterrupt.md#signed-symmetry-and-terminal-exchanges) rules out an all-zero result, so a score at most minus two covers the centers. In the one-center version the two separated vertices cover one another. Any extra blue spoke in virtual play only improves the comparison on the whole board.

## Checks

Run `python3 -B forest.py`. The [test](forest.py) considers the red interruption sets compatible with immediate images on six, seven and eight leaves for a fixed representative pairing. At an early stop it varies the last red edge. With a single interruption at the ordinary stop it uses a representative choice of two pairs and tests subsequent interruption sequences up to the comparison. The script checks protected payments, the free-edge bijections and all unprescribed signs in 614, 2,988 and 16,791 comparisons respectively. The proof does not depend on these counts.

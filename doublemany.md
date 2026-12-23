# Arbitrarily many internal interruptions at two centers

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778), let the first red edge be $xy$ and call the other $m=n-2$ vertices leaves. The remaining edges at $x,y$ are spokes. Fix any pairing of the leaves with one singleton allowed if $m$ is odd. Write $a'$ for the partner of $a$ and $p$ for the involution, fixing the singleton if present. An interruption is a red move between leaves while any spoke remains free. It is internal if it joins partners and ordinary otherwise. Call a two-leaf pair marked once its internal edge has been taken in red.

**Theorem.** For $n\ge8$ Bob wins under the following two conditions, with no numerical bound on either kind of interruption.

1. Between two distinct two-leaf pairs, all ordinary interruptions belong to at most one orbit of links under $p$.
2. An ordinary interruption cannot join two already marked pairs.

The singleton is unrestricted. A leaf may occur in arbitrarily many ordinary interruptions and may itself participate in an internal interruption. In particular every matching of interruptions is covered, as is every set of internal interruptions. All play after the last spoke is unrestricted.

Here is a more general condition replacing condition 1. Call two different pairs compatible when at least one of the two orbits of links between them under $p$ contains no ordinary interruption. Impose the following tests while spokes remain.

* If just one pair is marked, it has a compatible neighbor among the other pairs.
* With at least two marked pairs, the compatibility graph on them admits a matching covering all the marked pairs except possibly one. Any uncovered pair must have a neighbor in that graph.
* In odd $m$ require at least one remaining leaf move at the comparison, or a nonzero score vector if the comparison board is full.

Compatibility uses only ordinary red moves. When condition 1 holds this compatibility graph is complete. There are at least three pairs since $m\ge6$.

## Spokes and unpaid internal moves

Use the [two-center spoke rule](doublehub.md). At each center pair the spokes to each pair of leaves. Pair the two spokes at the singleton with each other. Bob opens any spoke pair in blue. Its mate is promised red. Answer a red opening of an intact spoke pair by taking its mate in blue. On a promised red spoke open a fresh pair in blue if possible.

Answer every ordinary interruption with its image under $p$ throughout this phase. The image is free since each previously used ordinary orbit has been completed and the fixed edges are separate. On an internal interruption **open a fresh spoke pair in blue** if one remains. Make no payment on the leaves for the internal interruption yet. Consequently, on Alice's turn the number of promised red mates is one more than the number of unpaid internal interruptions.

Stop on a Bob turn following a promised spoke or an internal interruption when no intact spoke pair remains. This must occur since the board is finite and Alice always has a free spoke on her turn. At this point all final spoke signs are known. With $k$ marked pairs there are exactly $k$ promised red spokes still free and $k$ unpaid blue moves on the leaves. If $k=0$, Bob starts the leaf comparison below without any debts.

## Several marked pairs

For $k\ge2$ choose the matching in the compatibility test. Each matched pair of pairs $aa',bb'$ gets the two blue payments of one intact orbit, say $ab,a'b'$. An orbit containing no ordinary red interruption is indeed untouched, since ordinary red edges and their blue images were the only noninternal leaf moves. If there is a leftover marked pair $cc'$, choose a compatible matched neighbor, say $aa'$, and assign a single blue payment $ca$ in an intact orbit, renaming endpoints as needed. Its image $c'a'$ stays free in the comparison board. No other payment uses this orbit.

All $k$ payments join already marked pairs. By condition 2 Alice cannot take any of them until the spokes are full. Use [virtual completion](even_free.md#if-hb-becomes-red), counting the promises red and the payments blue. Bob starts the game on the remaining leaf board immediately. Answer any real red spoke by paying a debt. All other moves are in the comparison game, with no additional rule needed for any later internal interruption. When the last spoke is red the last debt is paid before any unrestricted red choice. If the leaf board runs out first, pay a debt on a Bob turn if possible and take an extra spoke blue if necessary. This can only decrease scores relative to the simulation.

## One marked pair and captures

If $k=1$ there is exactly one free spoke. Write $aa'$ for the marked pair. Pay **immediately** with $g=az$ in an intact orbit to a compatible different pair. Keep $g$ as a single correction and $a'z'$ free.

* When Alice takes the last spoke, Bob starts the leaf comparison with this correction.
* Answer ordinary interruptions with their images except when Alice takes $a'z'$. In that case $az$ becomes its paid ordinary image. The compatibility test supplies a new intact orbit, so pay a new correction and repeat. There is no need to predict which image Alice will take.
* If Alice makes a second internal interruption $bb'$, start a virtual comparison with the last spoke promised red and one unpaid blue move. If $`z\in\{b,b'\}`$, let the unpaid move be $a'z'$, completing the blue orbit. Otherwise use the compatible pair of marked pairs to choose an intact orbit and use its member $f=a'b$, renaming $b,b'$ if necessary. Keep $g$ in place. In both cases the one debt is protected by condition 2. At this stopping time the image of the earlier correction is either the debt itself or a free move of the comparison game.

This covers a capture even if the blue correction later used in the comparison differs from the original one.

## Leaf comparisons

The two center scores are $1,1$ for even $m$ and $0,2$ in either order for odd $m$. Let $c$ denote the initial scores of the leaf comparison, including the promised spokes and blue payments. The spoke contributions cancel under $p$, as do the ordinary orbits. Two marked pairs with their full blue orbit also give zero at every member. The unpaired possibilities are as follows.

* One marked pair $aa'$ and one blue link $az$ add one at $a,a'$ and minus one at $z,z'$ in $c+p(c)$. This calculation is unchanged if $z,z'$ also belong to a canceled pair of pairs. Redirect the free image $a'z'$ to itself in the free-edge bijection. Either sign in the linked sum leaves one two and one minus two.
* For marked pairs $aa',bb'$ with $az,a'b$ blue and $z$ outside both, use the [two-link comparison](odd_free.md). Here $c+p(c)$ has one at $b,b'$, minus one at $z,z'$, and zeros elsewhere. Exchange the free images $a'z'$ and $ab'$ instead of mapping them to the occupied blue links. Prescribe a red opening at $a'z'$ in the first play. Its contribution to the linked sum is $+1$ at $z'$ and $-1$ at $b$. The other free image contributes either sign of $+1$ at $b'$ and $-1$ at $z$. The linked sum is zero or has one two and one minus two.

Thus [comparison and strategy stealing](two_even.md#a-comparison-up-to-one-edge) give Bob a nonpositive maximum plus minimum in the leaf game. At even $m$ the final scores are odd and cover the centers. At odd $m$ use the [last exchange](starinterrupt.md#signed-symmetry-and-terminal-exchanges) to ensure a minimum at most minus two. The initial score sum on the leaves is zero. With just one remaining move the final sum is minus two, so no exchange is needed. If the leaf board is already full, the required nonzero vector gives the same conclusion.

The move-count requirement is automatic under condition 1. For $r=\lfloor m/2\rfloor\ge3$, ordinary interruptions and their replies between nonsingleton pairs occupy at most $2\binom r2$ edges before the comparison. Moves to a singleton occupy at most $2r$. Internal interruptions and the corresponding payments use at most $2r$ more edges. Thus for odd $m$ at least
```math
 \binom{2r+1}{2}-2\binom r2-4r = r(r-2)\ge3
```
free moves remain. Decreasing any scores through an extra blue spoke in the simulation preserves the resulting global comparison.

## Checks

Run `python3 -B doublemany.py`. The [test](doublemany.py) checks 3,810 spoke-count states for six through thirty leaves. For six through nine leaves it enumerates marked subsets and choices of the occupied ordinary orbit between each two pairs. For six and seven it also allows both orbits to be occupied and checks compatible matchings. Occupy all singleton orbits, the worst case for the free move count, and use one representative color order on each ordinary orbit. The order affects neither the free board nor the linked sum. The test makes 43,578 comparisons under condition 1 and a further 1,724 under the relaxed test, including representative captures and second internal interruptions. It checks both choices of sign on every unprescribed redirection. The general proof is independent of the enumeration.

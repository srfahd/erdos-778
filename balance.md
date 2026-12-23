# A dominating edge in odd order

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [single-center opening](duelodd.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778) with odd $n\ge9$. Answer $xy$ by $yt$, pair the $m=n-3$ leaves in $U$, and separate the pairs $yu,tu$ for $u\in U$. Spokes are the remaining edges at $x$, including $xt$. Let $R$ be the graph of red interruptions in $U$ before the last spoke is taken. An edge dominates if every other leaf is adjacent in $R$ to at least one of its ends.

**Theorem.** Bob wins if every triangle of $R$ is a connected component and every dominating edge joining partners has both endpoints of degree $m/2$. In particular no condition on the degrees of other dominating edges is needed. There are no restrictions after the spokes fill.

Here is a more general online test. Keep the triangle condition. Use the [grouped payments](lastmany.md) and stop just before the first single correction or when no payment is left. Only with a loose pair $A$ and one promised spoke $S$ can there be a degree test. Count $S$ red provisionally. In $A$ one leaf has a red spoke, the other a blue one. **If $A$ dominates in $R$, the leaf of $A$ with provisional red spoke must have degree $m/2$ or $m/2-1$.** This suffices even if a dominating edge would be unbalanced. The test only concerns this particular pair.

For example, the theorem allows interruptions forming a complete balanced bipartite graph. The online version also admits an unbalanced double star when the loose pair consists of its centers and the smaller degree is $m/2-1$ on the provisional red side.

## Initial moves and turn count

As in [the degree argument](degreeduel.md), two red links from different orbits between two marked pairs would make a triangle attached to a fourth vertex. Hence an orbit is available for each group and the usual payment switch is valid. At the stop all groups are paid. Bob moves next, and the free graph on $U$ is invariant under the partner involution $p$. With $S$ provisionally red if present, the leaf scores satisfy $c+p(c)=0$ without a loose pair and $c+p(c)=2\mathbf1_A$ otherwise.

Without a loose pair the leaf board cannot be full. Otherwise all pairs are marked, and two marked pairs in different groups exist since $m/2\ge3$. At least one orbit between them must still be free, as there were no grouped payments there. With a loose pair at least two leaf edges are free. Otherwise at most one pair is unmarked, so another marked pair exists and at least one orbit to $A$ is still free.

With no loose pair use [signed symmetry](starinterrupt.md#signed-symmetry-and-terminal-exchanges). In either case it suffices to obtain a nonpositive maximum plus minimum in $U$. Indeed the all-zero exception with the center at two can be removed by [the terminal exchange](duelodd.md#covering-the-center). It would require $n\equiv3\pmod4$. The number of remaining moves in the reduced game at the stop is then even, thus at least two without a loose pair or at least four including $S$ with a loose pair. Each change in that exchange gives an actual win regardless of remaining restrictions.

## The equality case

Suppose with a loose pair Alice could force a strictly positive comparison in $U$ while respecting both tests. Use [the two-play schedule](duel.md#scheduling-the-moves) with the second play relabeled by $p$. If there is no free link from $A$ initially, take $S$ blue in the first play and use the completion rule with empty difference set.

Write $u,v$ for the final vectors in plays I and II. The [equality argument](duel.md#the-contradiction) gives maxima and minima in $A$, with sum two in each play. All links from $A$ have opposite colors across the two plays. This includes earlier ordinary orbits because $A$ has no grouped payment. The first play takes $S$ in blue after all links are occupied, and $S$ misses $A$.

Call the two links to a given exterior leaf a column. Each column has at most one red link in I. Two would create a triangle at $A$, forcing no further red links in any column, and so at most two red links in total. But the sum two on $A$ requires exactly $m-2\ge4$ red links in I, since the internal edge contributes two and its two spoke signs cancel. Thus every column has exactly one red link, in both plays. In particular $A$ dominates in I. For the member of $A$ with provisional red spoke and interruption degree $d$, the final score is
```math
 1+1+2(d-1)-(m-2)=2d-m+2.
```
The degree test therefore gives two and zero in $A$, reversed in II. All other scores are nonnegative in both plays.

The [total-score argument](duelodd.md#the-last-blue-move) now forces $S=xt$, taken as the last blue move in II. Indeed, red $S$ there would leave leaf sum at most zero. A blue $S$ in II must be last by the schedule, and gives leaf sum zero unless it is $xt$. For $S=xt$ the leaf sum is two, so in II there is one two and all other scores are zero.

## Three moves

On either board with this final vector and ending in blue $S$, write the last three moves as blue $g$, red $h$, blue $S$. The two leaf edges are distinct. Have Bob play $h$ instead of $g$. Red $S$ now loses to blue $g$, since decreasing both ends of $h$ by two gives minimum at most minus two. If $g,h$ are both off $A$, red $g$ loses to blue $S$ by exchanging the two colors away from the maximum. If $g$ is a link and $h$ is outside its column, red $g$ would make a triangle at $A$ with an extra incident red edge, since all other red links except possibly $h$ are already in place. Thus $h$ must be a link.

Apply this conclusion to II. As in [the single-center proof](duelodd.md#the-last-blue-move), this last red link in II must be the capture that exhausted all links just before blue $S$ in I. Indeed until that capture there is one unmatched link at first-board red turns, and immediately after it neither play has any free link. So I also ends in blue $S$, with the same type of final vector. Its last red edge was $g$, copied to blue $g$ in II. The three-move test in I shows that $g$ too is a link. The test in II then puts $g,h$ in the same column, say at $z$.

In II the red link $h$ must touch the vertex scoring two. Otherwise exchanging the colors of $g,h$ would give scores four and minus two in $A$ while leaving it dominant, against the degree test. In using this test in II, the member with provisional red spoke is of course the image under $p$ of the one with that spoke in the actual position.

## Five moves

There were at least five moves at the stop. There were at least three, and exactly three would mean that the only free leaf edges were the two links to $z$. This is impossible because the free board was $p$-invariant and $p(z)\ne z$.

Write the last five moves in II as blue $c$, red $d$, blue $g$, red $h$, blue $S$. Just before $g,h$ the scores on $A$ were $1,1$. **Have Bob play $d$ first instead.**

* On a first red choice of $S$, $g$ or $h$, take $c$. The two links to $z$ must split since they cannot both be red before $S$. Either split gives two and zero on $A$ before the effect of changing $d$ from red to blue. This change decreases both endpoints by two and wins.
* On red $c$ with $c$ outside $A$, if $d$ touches $A$ take the link to $z$ at that same endpoint of $A$. Otherwise take $g$. First suppose the other link becomes red and $S$ blue. If $d$ touches $A$, its endpoint there now has score minus two. Otherwise an endpoint of $d$ outside $c$ has score minus two. In both cases the maximum is at most two since $c$ misses $A$. If instead $S$ is red and the last link blue the leaf scores only decrease.
* On red $c$ with $c$ a link, $d$ must be the other link in its column. Otherwise the existing red link there forbids red $c$. Take the link to $z$ at the endpoint of $d$ in $A$. Switching $c,d$ changes $1,1$ to $3,-1$ with the lower score at that endpoint. If the remaining link is red, $A$ is dominant with scores four and minus two, forbidden by the degree test. On red $S$ the two links to $z$ are both blue, leaving two and minus two in $A$ and only nonpositive scores elsewhere.

This gives a winning alternative on a Bob turn against the supposed forcing strategy, a contradiction.

## Check

Run `python3 -B balance.py`. The [test](balance.py) checks all 306 ordered choices of $c,d$ on seven labels, enough for the two members of $A$, the column at $z$ and the four other possible endpoints. Other leaves have score zero throughout this comparison. Adding or removing zero entries cannot change whether maximum plus minimum is positive. The proof does not depend on the calculation.

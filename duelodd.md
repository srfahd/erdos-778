# Arbitrarily many internal interruptions and one orbit per two pairs in odd order

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

For [Erdős 778(iii)](https://www.erdosproblems.com/778) let Alice open $xy$ on $K_n$. Choose any third vertex $t$ and answer $yt$ in blue. Let $`U=V\setminus\{x,y,t\}`$. Call the remaining edges at $x$ spokes. Fix any pairing of $U$, with partner map $p$ and $a'=p(a)$. An interruption is a red edge in $U$ played while any spoke remains free.

**Theorem.** For odd $n\ge 11$ Bob wins under this condition. Between each two pairs of $U$, all interruptions belong to one orbit under $p$. That is, they may use both $ab,a'b'$ or both $ab',a'b$, but cannot use one from each list. There is no condition on interruptions joining partners, on moves touching $y,t$ or after all spokes are taken.

## Opening and payments

Use [the separation](coverhub.md#separating-the-two-leaves) of $yu,tu$ for every $u\in U$. They split exactly, each with one of each color, leaving the scores on $U$ unchanged. Play on these pairs is omitted below. At the end $y,t$ have sum zero if $xt$ is red and minus two otherwise, so they cover one another. The reduced game has the same parity of move count as the full game.

Promise $xt$ red and split $xa,xa'$ for each pair in $U$. As in [the earlier single-center proof](coverodd.md), on an ordinary red spoke in an intact pair answer by its mate. On a promised red spoke open a fresh pair in blue if possible and promise its mate red.

Answer interruptions between pairs by their images under $p$. On an internal interruption $aa'$ open a new spoke pair if possible, with the same promise and one blue payment due in $U$. At Alice turns there is one more promise than unpaid moves. When Bob must open a new pair but none remains, the number of red promises is the number of unpaid moves. Use [the grouped payment rule](lastmany.md#paying-matched-pairs). It depends only on the count, the free leaf graph and the single-orbit restriction, including when Alice takes an unpaid edge. In particular marked pairs can be grouped two at a time and the corresponding two payments always completed by switching orbits if needed.

Stop immediately before the first single correction, or with all internal edges accounted for and the spokes full. In the first case exactly one loose pair $`A=\{a,a'\}`$ and one promised spoke $S$ remain. In either case it is Bob's turn. The free graph in $U$ is invariant under $p$. With $S$ counted as red when present, the spokes give opposite signs of magnitude **one** at partners. The ordinary interruptions and canceled groups contribute zero in the sum of the initial scores and their partner images. The sole remaining contribution, if present, is two at each endpoint of $A$.

Write $2r=|U|$, so $r\ge4$. Each two pairs have used at most one ordinary red edge and its blue image, in addition to the grouped payments, and there are at most $r$ internal moves and at most $r$ payments. Thus at this point at least
```math
 \binom{2r}{2}-2\binom r2-2r=r(r-2)\ge8
```
moves remain inside $U$.

## Linking two plays

Write $F$ for the sum of maximum and minimum in $U$. With no loose pair [signed symmetry](starinterrupt.md#signed-symmetry-and-terminal-exchanges) gives Bob $F\le0$. Suppose there is a loose pair and Bob cannot guarantee this. Then Alice can force $F\ge2$ by parity. Run her strategy twice, using the [two-play schedule](duel.md#scheduling-the-moves), relabeling the second board by $p$.

Here the links are the edges from $A$ to other vertices of $U$. The schedule works without using any restriction on red moves except at the comparison itself. It gives the following conclusions for the final vectors $u,v$ in the two plays.

1. Their sum is bounded above by two at $a,a'$ and zero elsewhere. Two strict wins force $u_a+u_{a'}=v_a+v_{a'}=2$, with equality pointwise at $A$, by [the equality argument](duel.md#the-contradiction).
2. The first play must have exhausted all its links while $S$ was still free, followed by a blue $S$. Otherwise there is a link blue in both plays, contrary to equality.
3. In the second play $S$ is red or is the very last move in blue. Indeed the schedule never uses $S$ in blue there until the first board fills. Each blue move in the first play except the opening follows a red in the second, and each red in the first is answered in the second. The boards have the same size. If the last first-board move is red, its blue reply leaves the second board one final red move. If the last first-board move is blue, only one blue move remains on the second board.

For every other pair, at most two of its four links to $A$ were red in the first play, since all were taken while $S$ remained. Their contribution to the sum at $A$ is thus nonpositive. As the provisional spokes cancel and $aa'$ contributes two, equality forces **exactly two** red links per pair, and $S$ cannot meet $A$. The two red links form one orbit. Thus each member of $A$ gets zero separately from the four links. Its score is its spoke sign plus one. The scores on $A$ are two and zero, reversed in the other play. In both plays every link has opposite colors, since a double blue at any link would contradict equality at $A$. No link can be red in both plays.

With a zero present and $F\ge2$, the maximum is at least two. It must occur on $A$ by the equality argument. Thus all scores on both boards are nonnegative, with sum at least two in each.

## The last blue move

The total score on the whole board is zero if Bob finishes and two if Alice finishes. If $S$ in the second play is red, then $x$ scores two and $y,t$ sum to zero. This leaves sum at most zero in $U$, impossible. If $S$ is blue at the end, Bob finishes and $x$ scores zero. Again the sum in $U$ is zero unless $S=xt$, in which case $y,t$ sum to minus two.

Thus $S=xt$ and in the second play the final scores in $U$ are **one two and otherwise zeros**. Look at Bob's turn in that play with three moves left. Call the actual moves $b$ blue, $e$ red, $S$ blue. Both $b,e$ lie in $U$. Now let Bob take $e$ in place of $b$. There are only two candidates for the next red move in the reduced game.

* On red $S$, Bob takes $b$. The score vector in $U$ decreases by two at both endpoints of $e$. Its minimum is at most minus two and its maximum is at most two.
* If $b$ touches $A$, it is a link. The other three links to the same pair include two red links from the other orbit, at least one of which was already red before $e$. Hence playing $b$ in red while $S$ remains is forbidden.
* If neither $b$ nor $e$ touches $A$, on red $b$ take $S$. This exchanges the colors of $b,e$ away from the unique maximum. The maximum remains two and an endpoint of $e$ off $b$ drops to minus two.

Consequently $e$ must touch $A$. But $S$ in the second play is still free. Until the first play takes $S$ blue, the difference of free sets consists of one link at each first-board red turn. That blue $S$ in the first play is taken when the second play takes this last unmatched link in red and no other link remains free in the first play. Thus at that instant **neither** play has any free link. Since $e$ is a link and is the last second-board red move, it must be this very capture. The first play also ends with blue $S$.

Apply the very same three-move test to the **first** play. Its last three moves are a blue leaf edge, the red edge $b$ and blue $S$. Indeed the red choice $b$ there was answered by the blue $b$ in the second play. Its vector too has one two and otherwise zeros since $S=xt$ is blue. In each group of links at $A$ there are two red edges of a single orbit. The test therefore forces its last red $b$ to touch $A$. But the second-board test already excluded precisely this. This contradiction proves that Bob can force $F\le0$.

## Covering the center

With $S$ blue, or any extra blue spoke in place of a promised red, $x$ scores at most zero. With all promises red, $x$ scores two. Therefore a nonpositive comparison suffices unless the final scores in $U$ are all zero in the latter case. This would require $n\equiv3\pmod4$, with the last move red. If the spokes are already full when the comparison starts, apply the [last exchange](starinterrupt.md#signed-symmetry-and-terminal-exchanges).

Otherwise consider Bob's turn with four moves free in the reduced game. If $S$ has been played, again use the ordinary exchange on the leaves when needed. If $S$ is free and some completion with red $S$ gives all zeros, it assigns exactly one of the three leaf edges to Red. Take that edge in blue. On the next blue turn take a free leaf edge. The final coloring on $U$ exchanges the colors on two distinct leaf edges from the zero completion, giving extrema two and minus two. This works whichever move Alice takes, including $S$. If there is no such zero completion keep the original strategy. This proves the theorem.

## Checks

Run `python3 -B duelodd.py`. The [local illustration](duelodd.py) fixes eight vertices, varies the maximum and the three link orientations, and tests the exchange for all possible last blue and red leaf edges subject to those link colors. There are 2,016 cases with the blue edge blocked for Red, 3,360 cases covered by an exchange away from the pair and 1,440 cases where the last red is a link. The proof uses the other board to exclude the last case. The test also checks 378 exchanges starting from zero. For the payment and scheduling rules see [the first phase](lastmany.py) and [the two-board test](duel.py). The proofs are independent of these examples.

# Linking the two plays before the last spoke

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Keep the [two-center setup](doublemany.md) and its notation, writing $r=\lfloor m/2\rfloor$ with $m=n-2$ leaves.

**Theorem.** For $r\ge 5$, Bob wins if between any two different nonsingleton pairs there is at most one ordinary red interruption. Interruptions at the singleton and internal interruptions have no restriction. There is no restriction on any red move once all spokes are full.

## Objective on the leaves

It suffices to force $F\le0$ on the leaves alone, where $F$ denotes maximum plus minimum. In even $m$ the final leaf scores are odd and cover the scores $1,1$ at the centers. In odd $m$ the scores at the centers are $2,0$ in either order. If Bob himself takes a final promised spoke in blue these scores only decrease, to $0,0$ or $2,-2$, which cover one another. The analogous decrease in even $m$ also helps.

If Alice takes the final spoke in odd $m$, the [last exchange](starinterrupt.md#signed-symmetry-and-terminal-exchanges) is available on the leaves. Indeed let $j$ be the number of red interruptions. The final spoke is red and there have been $2m$ spokes besides the initial red edge, so exactly $j$ blue leaf moves have also been played. Thus the remaining leaf count is at least
```math
 \binom{2r+1}{2}-2\left(\binom r2+r+2r\right)=r(r-4)\ge5.
```
Bob moves next and can exclude all zeros without losing the comparison. A minimum at most minus two covers the centers.

## The last loose pair

Use the [payment procedure](lastmany.md) up to the point where it needs the late restriction. More precisely, stop **before the first single correction** when there is a loose marked pair $`A=\{a,a'\}`$, all other grouped payments have been made, and exactly one promised spoke $S$ remains. It is Bob's turn. The case without a loose pair already follows from the same procedure with no late restriction.

Count $S$ as red for the moment. The free graph on the leaves is invariant under the partner involution $p$. The score vector $c$ on the leaves satisfies
```math
 c+p(c)=2\mathbf1_A.
```
Indeed the ordinary red-blue orbits and the grouped payments cancel, leaving only the internal red edge of $A$.

Suppose Bob cannot force $F\le0$ on the leaves from here. Alice has a strategy for $F\ge2$ by finite determinacy and parity, obeying the interruption rule so long as $S$ remains. Run this strategy twice, in plays $I$ and $II$, with all leaves in $II$ relabeled by $p$. Names of edges below are in these common coordinates. A blue choice of $S$ on either board reduces the linked sum at its leaf by two relative to the provisional count.

## Scheduling the moves

Call the links from $A$ to all other leaves the **links**. At the start every free link in one board is free in the other. At least one is free because no grouped payment touched $A$ and at most one ordinary interruption and its image occupied links to any particular nonsingleton pair.

Start with any blue link in $I$. Read one red move in $I$, answering it in blue in $II$, then one red move in $II$, answering it in blue in $I$, and repeat. On every red leaf edge answer with that same edge if it is free in the other play. The free leaf set of $I$ stays contained in that of $II$. Every edge in the difference $D$ is blue in $I$ and free in $II$. Initially $D$ contains just the starting link.

* If Red in $II$ takes a link in $D$, delete it from $D$ and take a fresh free link in $I$, adding it to $D$.
* If Red in $II$ takes $S$, again take a fresh free link in $I$ and add it to $D$.
* If Red in $I$ takes $S$, take any member of $D$ in blue in $II$. It is now blue in both plays. Proceed to completion below.
* In either of the first two rules, if no free link remains in $I$, take $S$ blue there and proceed to completion.

Until the third or fourth case, $D$ consists only of links and has size one if $S$ is still free in $II$ and two otherwise, at every red turn in $I$. Therefore the third rule always has a member to take. On a red turn in $II$ every unmatched choice really is in $D$ or is $S$. Neither board can run out of moves prematurely.

**Completion.** The spoke in $I$ is now taken. Continue the same alternating schedule. Every red leaf choice in $I$ can still be answered identically in $II$. Answer a red choice in $II$ identically whenever possible. On a red choice of $S$ or of a member of $D$ in $II$, remove the latter from $D$ if applicable, and take any free leaf edge in $I$ if one remains, adding it to $D$. This preserves the containment and the description of $D$ except that its members need no longer be links. Once $I$ is full, any remaining leaf choices in $II$ are opposite blue edges in $I$, and one can finish $II$ in turn order using arbitrary blue moves. If $II$ fills first the containment shows that $I$ has filled as well.

## The contradiction

Every leaf edge initially free now contributes at most zero to the sum $u+v$ of the two final vectors. The only possible paired colors are opposite colors or two blues. Hence $u+v\le2\mathbf1_A$ coordinatewise. If Red in $I$ took $S$, a link was blue in both plays, so one of the two entries on $A$ is at most zero. The [comparison inequality](two_even.md#a-comparison-up-to-one-edge) then rules out $F(u),F(v)\ge2$.

In the other case, all links in $I$ were taken before Bob took $S$ there. Each other nonsingleton pair contributed at most one red link out of four. Even allowing both links to a singleton to be red, the sum on $A$ in $I$ is bounded by
```math
 u_a+u_{a'}\le 2-2(r-1)+2<2.
```
Here the two spokes at each leaf cancel across $A$ under the original promises, and the internal edge contributes two. Taking $S$ in blue can only help.

But two strict wins with $u+v\le2\mathbf1_A$ would require $u_a+u_{a'}=2$. Indeed, if the maxima of $u$ and $v$ occur at distinct coordinates $i,j$, use
```math
 4\le F(u)+F(v)\le(u_i+u_j)+(v_i+v_j)\le4.
```
Equality requires $`\{i,j\}=A`$ and each summand to be two. If the maxima coincide, choose any second coordinate outside $A$ different from the first to contradict this inequality. This finishes the proof.

## Checks

Run `python3 -B duel.py`. The [test](duel.py) enumerates 5,779 scheduling states at ten leaves and 10,791 at eleven. It allows arbitrary red moves in the second play and tracks the first play's limit on red links only in aggregate. The spare move count in the second play is always one at each paired turn boundary. With five score entries of common parity in the range from minus six through six, the test also finds 450 choices of $u$ allowing two strict wins under the linked upper bound, all with the stated equality. The argument itself uses no finite enumeration.

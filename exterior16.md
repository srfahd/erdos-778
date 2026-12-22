# Other choices of the first exterior

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

This strengthens the [first exterior argument](lift.md#first-exterior). Let $m$ be even and at least six. In $K_{m+6}$ Alice starts with $ux$. If the blue reply meets this edge, name the shared endpoint $u$. If it is disjoint, name either red endpoint $u$. Alice now plays $xa$ with $a$ fresh.

**Proposition.** Allow either kind of first blue move and any legal second blue move. Suppose after the two rounds Bob designates an untouched clique of size $m+2$, a mark in the clique and two pairs $P,Q$ partitioning the four remaining vertices. He must guarantee the [exterior bounds](exterior.md#2-applying-the-theorem-to-a-core) against every play exhausting the exterior. Each pair must have nonpositive sum, and each clique vertex must receive a nonpositive exterior contribution except for an allowance of two at the mark. All bounds include the opening.

Alice can force the mark to receive exactly two, every other clique vertex to receive zero, and each of the four exterior vertices to finish at $1$ or $-1$. Thus she gets the untouched [marked game](adaptive.md#1-a-stronger-game) on $m+2$ with herself to move. The result requires that Bob fix the partition and mark by this point and that the exterior bounds hold independently. It does not impose these choices on an unrestricted Bob.

## Consequence for the marked game

Let $P_{m+2}$ mean the game on the clique alone with two added at a named vertex, Alice first, scored by the sum of the maximum and minimum signed scores. **Bob has a winning strategy on $K_{m+6}$ satisfying the proposition's extra requirement if and only if he wins $P_{m+2}$.** Impose the requirement only when Alice makes the stated second move, for any fresh $a$. In all other lines Bob is unrestricted.

Indeed, once Alice obtains the exact mark as above, the clique ends with odd scores summing to two or four according to the parity of its number of edges. Its size is at least eight, so both a positive and a negative score occur. The removed unit scores leave both extremes unchanged. Thus a blue win with this guarantee requires a win in the marked game. Conversely, [the four-vertex transfer](adaptive.md#2-two-and-four-extra-vertices) from a blue win in the marked game meets the requirement. It uses case 1 below after the stated red moves and handles other second moves separately.

## Classifying the openings

Write $P=uv$ for the pair of vertices $u,v$, and likewise for $Q$. An edge has a type recording its two endpoint coordinates, one coordinate per pair and one per clique vertex. Write $PP$ for the type of the internal edge of $P$. The **slack** $h$ is the vector of allowances less the contributions so far. The exterior has even size, and $h$ has sum two after each whole exterior round. Bob must reply in the exterior while Alice exhausts it, by the [move count](lift.md#first-exterior).

Use the [even multiset theorem](exterior.md#1-an-even-multiset-game) at any such position. Every slack is nonnegative. Either all remaining types have even multiplicity, or exactly two have odd multiplicity. In the latter case the two types differ by moving one incidence to a different coordinate and $h$ is one on each of those two coordinates and zero elsewhere.

Here are all possibilities, up to exchanging pairs and renaming fresh vertices, including exchanging the endpoints of the disjoint blue opening. The last column lists the nonzero entries of $h$, repeating a coordinate if its slack is two.

| Case | First blue | Second blue | $P$ | $Q$ | Mark | Odd types | Slack |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | $uv$ | $xw$ | $uv$ | $xw$ | $a$ | $PQ,Qa$ | $P,a$ |
| 2 | $uv$ | $aw$ | $uv$ | $aw$ | $x$ | $Px,Qx$ | $P,Q$ |
| 3 | $uv$ | $ua$ | $ua$ | $vw$ | $x$ | $PQ,QQ$ | $P,Q$ |
| 4 | $vw$ | $ua$ | $ua$ | $vw$ | $x$ | None | $Q,Q$ |
| 5 | $vw$ | $ua$ | $ua$ | $vz$ | $x$ | $Qw,QQ$ | $Q,w$ |

Indeed the two internal edges cannot both be free, as $PP,QQ$ differ in two incidences. Neither can be red. A pair containing a red edge has at least three red incidences because the red edges intersect. With both blue moves external to that internal edge it gets at most two blue incidences.

If both internal edges have been played, they are the two disjoint blue edges. With first blue $uv$, the second must meet $xa$ to keep the clique untouched. This gives cases 1 and 2. With first blue $vw$, both red edges must meet the second blue edge. If it contains $x$, both $u$ and $a$ are in the clique with strictly positive contributions, which is impossible with only one mark. Thus it is $ua$, giving case 4.

Otherwise let $QQ$ be free. Its odd multiplicity forces slack one on $Q$. Thus the blue edge other than the internal edge of $P$ meets $Q$ and neither red edge meets $Q$. Both red edges must meet $P$. Hence the first blue edge cannot be internal to $P$. If the second blue edge contains $x$, then $u,a$ are in the clique. For disjoint first blue they both have positive contributions. For first blue $uv$ we must have $v$ in $Q$, leaving four odd types $Pu,Pa,Qu,QQ$. This excludes both alternatives. Thus the second blue is $ua$, giving case 3 or 5. The red contributions at the indicated mark force its identity in every row. Counting incidences gives the last two columns, which also show that all five sets of bounds are feasible.

## Forced rows

A row at $y$ consists of the two edges from a specified pair to the clique vertex $y$. In each use below both edges are free. Alice chooses either edge in red and Bob must take the other. The following observations justify these claims.

* If the slack at $y$ is zero Bob must respond at $y$. When both rows are free and the two types there are initially even, answering from the other pair would make both types odd. In cases 1, 2, 3 and 5 this produces four odd types whenever the two previously odd types are elsewhere. In case 4 Alice opens the $P$ row first, and crossing to $Q$ would exceed the bound on $P$.
* In case 5 the $P$ row at $w$ needs separate attention. The slack at $P$ is zero, so Bob must answer at $P$. Any different type at $P$ would produce four odd types together with $Pw,Qw,QQ$.

Completing a row by the mate leaves all slacks and all type parities unchanged. On the rows to be played take all $P$ rows first. Case 1 is proved in [the first exterior argument](lift.md#first-exterior). Write $k=m/2$ for the other cases.

## Finishing the four remaining cases

The following small ending will be useful. On $u,a,v,z$ with respective scores $-1,1,0,0$ and free edges $vz,uv,uz,av,az$, let Bob play next. Alice can finish with one score of one and three of minus one. Up to exchanging $v,z$, the table gives her two red moves. Bob's intervening move is unrestricted.

| First blue | First red | Second red |
| --- | --- | --- |
| $vz$ | $uz$ | $uv$ if free, otherwise $av$ |
| $uz$ | $uv$ | $vz$ if free, otherwise $az$ |
| $az$ | $vz$ | Any free edge at $u$ |

For a direct check, in the first row Bob's middle move is $uv,av$ or $az$, giving the unique final positive score at $a,u$ or $u$ respectively. In the second it is $vz,av$ or $az$, giving it at $a,v$ or $v$ respectively. In the third it is $uv,uz$ or $av$, giving it at $z,v$ or the other endpoint of Alice's last edge respectively. Every other score is minus one.

**Case 2.** Play the $m+1$ rows of each pair away from $x$, taking $k$ red edges at $u$ and $k+1$ at $a$. The scores on $u,a,v,w$ become $-1,1,0,-2$. Alice takes $wx$, forcing $vx$ to protect $x$. After this the only free exterior edges are $ua,uw,va,vw$. Use the first row of the small ending just after its first blue move. Map its ordered vertices $(u,a,v,z)$ to $(w,a,v,u)$ in this case. This maps both the free edges and all four scores.

**Case 3.** Play the $m+1$ rows of $P$ away from $x$ and all $m+2$ rows of $Q$. Take $k$ red edges at $u$ and $k+1$ at $v$. The scores on $u,a,v,w$ become $-2,1,-1,0$. Alice takes $uw$, then $av$ if free and $vw$ otherwise. Bob's reply to $uw$ is $av,aw$ or $vw$, leaving the final positive score at $w,a$ or $a$ respectively and the others at minus one.

**Case 4.** Use the same row counts and orientations as in case 3. The starting scores differ. After the rows $u,a,v,w$ have scores $-1,1,-1,-1$. This again gives the first row of the small ending after its first blue move.

**Case 5.** Play the $m+1$ rows of $P$ away from $x$, including its row at $w$, and the $m+1$ rows of $Q$ away from $w$, including its row at $x$. Take $k$ red edges at $u$ and $k+1$ at $v$. The scores on $u,a,v,z$ are now $-1,1,0,-1$. Alice takes $zw$, canceling the contribution of the initial $vw$ at $w$. The whole small ending applies.

In each case the final exterior contributions to the clique are as asserted. If Bob then uses the specified [second exterior](lift.md#second-exterior-and-comparison), the same $T_m$ follows after naming the mark $a$ afresh. None of the arguments rules out changing the opening inside the marked clique.

Run `python3 -B exterior16.py` to check the cases and small endings. At most six vertices occur in the four moves. The pairs and mark need at most five further labels. Omitting other untouched clique vertices has no effect on the criterion because their exterior types have even multiplicity and zero slack.

# The column obstruction in the prescribed schedule

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider the [all-spoke local game](columnlimit.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The edges at the two centers other than the opening red $xy$ are local, and the edges among the $m$ leaves are exterior. We strengthen the obstruction for $m\ge6$.

Use [the two-copy schedule](tenmoves.md#3-scheduling-two-complete-plays). At simultaneous blue turns while local moves remain, Blue chooses a local move in either copy. A red exterior move is answered by its blue counterpart on the other board. When only exterior moves remain, Blue starts with any spare in either copy, then answers across boards as in that schedule. Here **one player controls both red strategies** and sees both copies. Blue chooses its local moves and spares freely within this protocol.

**Proposition.** The player controlling Red can either prevent a two-two split in some local column or obtain two strict wins, with each copy played in legal turn order. This does not claim that Alice can do so in the original game. The cross-board replies of Blue are prescribed by the schedule.

## Setting up the transfers

Use the [local strategy](columnlimit.md#a-local-strategy), naming the copies and centers by the first blue move. To switch the red turn from one board to the other, take an unused exterior edge in red and use its forced blue reply in the other board. Call this a transfer.

In a fresh column after its first red move in I, if the blue reply is in II then Red can play there immediately, and the closing blue must be in I. If instead the blue reply is in I, use a transfer from I. This allows the desired red move in II. The closing blue is now in II, so use a transfer from II before starting the next column or returning to the initial one. The initial column finishes with red in I, blue in II and red in II. Thus there are equally many transfers $t\le m-1$ from each board.

Choose two candidate leaves $u,v$. For transfers from I use any distinct edges among the other $m-2$ leaves. There are at least $m-1$ available. For transfers from II first use $uv$ and then alternate distinct edges from $u$ and from $v$ to the other leaves. Each candidate is incident with at least $\lceil t/2\rceil$ of these red edges in II.

If Blue departs from a forced response, there are still enough exterior edges to transfer the red turn as needed in the short threat to make three reds in a column. This takes at most two further transfers and no exterior color commitments need be kept once a column is lost. Until then $M-2(m-1)>2$ exterior moves are left in each copy for $M=\binom m2$. No board runs out during the local phase.

## Choosing a red star

Let $e$ be the first exterior spare that Blue chooses after completing the columns. For $t>0$ at least one candidate $w$ misses $e$, since $uv$ is already taken. For $t=0$ choose any leaf $w$ outside $e$.

Prescribe a full **red star at $w$ in II** among the leaves. This agrees with all transfers. If $M$ is odd, prescribe $e$ blue twice. Otherwise prescribe it blue in the chosen copy and red in the other. Give all other exterior edges opposite colors.

We can make these choices with exactly $\lfloor M/2\rfloor$ red exterior edges in II, hence in each copy. Indeed in addition to the $m-1$ star edges at most $\lfloor t/2\rfloor$ other red transfer edges are required in II, and perhaps one red spare for even $M$. The total required is at most
```math
 m-1+\lfloor(m-1)/2\rfloor+\mathbf1_{2\mid M}\le\lfloor M/2\rfloor .
```
For $m=6$ this bound is seven, and for $m\ge7$ the inequality holds even with the extra one. The $t$ blue transfer edges and at most one blue spare in II likewise fit since $m\le\lfloor M/2\rfloor$. Fill arbitrarily to the stated red count.

Every leaf has zero from the spokes in either game. In I the centers score $1+m,1-m$ and give a strict win. In II they score $1+d,1-d$ in some order, with $d$ of the parity of $m$ and $0\le d\le m$. If $d=m$ this is again a strict win. Otherwise $d\le m-2$. The chosen leaf scores $m-1$, and every other leaf has at least one red exterior edge, so every score is at least $3-m$. Thus the maximum plus minimum in II is again at least two.

## Playing the prescribed colors

Name the copy of the first spare $J$ and the other $K$. Before that spare the unplayed exterior red counts were equal. Whenever it is Red's turn in $J$, choose any remaining prescribed red edge there. Its blue reply in $K$ is correct. There choose any remaining prescribed red edge other than the spare for as long as possible. Its blue reply in $J$ is also correct.

For even $M$ the spare is red in $K$. When it is the only red left in $K$, take it there. Both boards are now full. For odd $M$ never take the spare in red. The last red in $K$ has its forced blue reply in $J$, leaving just the last blue spare in $K$. Thus there is no further arbitrary spare that could interfere with the coloring.

## Check

Run `python3 -B columnorder.py`. The [test](columnorder.py) checks 8,100 schedules for six through fourteen leaves, varying the number of transfers, the first exterior spare and its copy. The proof does not depend on these cases.

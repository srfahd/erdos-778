# One spoke round instead of two in the marked thirteen

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

For [Erdős 778(iii)](https://www.erdosproblems.com/778), use the [signed game](win17.md). Consider the game $U_1$ on eleven vertices with scores four at $a$, one at $b$, minus one at $c$, all others zero. Only $ab,ac$ are unavailable. **Bob moves next.**

**Proposition.** A Bob win in $U_1$ would suffice for all three games below, with Alice next.

* P13, with two added at a designated vertex.
* Q15, with one preplayed red edge.
* M17, with two added at a designated vertex and one preplayed blue edge anywhere.

In particular the [two high-center interruptions](high17.md) together suffice. These are the last two of the [earlier five hypotheses](seventeen.md). This reduction avoids all three games with a preplayed triangle, path or star of red edges. The three games still suffice separately for M17 by the [other reduction](m17links.md).

## P13

Use the [one-round rows](win16.md#2-stopping-at-the-interrupted-star) on thirteen with $a$ the mark. On a first move missing $a$, take a fresh spoke and withdraw its endpoints. This leaves Q11. On $ab$ take $ac$ with $c$ fresh.

**Change the reply to a second red spoke.** On $ad$ take $bd$, withdrawing $b,d$. Both have score zero and both have already played at $a$. The only remaining occupied edge is $ac$, with scores three at $a$ and minus one at $c$. This is H01 on eleven. In particular there is no second split spoke round.

On $bd$ or $de$ take $bc$ and withdraw $a,c$. On $cd$ take $ad$ and withdraw $c,d$. The letters $d,e$ are fresh throughout. These cases give Q11.

Only $bc$ remains. The [one-round mixed rule](win16.md#3-changing-the-reply-to-bc) answers $cd$ and uses only H01, H02, H12, H23, S, P, Z on eleven, where P in that list denotes the three-edge game of the table. The Z triangle goes to the marked nine. By the [nine-vertex reductions](preload.md), the only exceptions are nine red moves in H01 and one in H02. They all give $U_1$. Indeed the first adds a red spoke to scores $3,-1$ with only their common edge occupied, and the second joins the vertex of score three to that of score minus two with just one positive spoke already present. The same covers the new H01 row.

Every withdrawal uses the [ordinary splits](q13.md) at each common free neighbor. Thus earlier withdrawn sums do not change and all remaining scores are unaffected.

## Q15

Use the [Q13 opening and five rows](q13.md#2-q13) with two extra fresh vertices. Two incident reds give P13. For disjoint reds 01 and 23 take 02 in blue. The five rows give P13 on 03 and 13, P13 after the split spoke round on 14, a neutral center with two positive leaves on 04, and Q11 on 45. The split round in P13 is the one used above.

In the neutral-center game only $cu,cv$ are occupied. The center $c$ has score zero, $u,v$ have one each and all others have zero. On an edge missing both leaves take $uv$ in blue and withdraw $u,v$. On $ut$ with $t$ fresh take $uv$ and withdraw $c,v$, exchanging $u,v$ when necessary. These withdrawals leave Q11. Finally on $uv$ the occupied triangle has scores two, two and zero with Bob next. This is precisely P13 after $ab/ac$ and $bc$, identifying $a,b,c$ with $u,v,c$. The mixed rule applies.

## M17

Apply [the M15 strategy](q13.md#3-m15) with two extra fresh vertices. If blue meets the mark, the only tasks on fifteen are Q15 and the [ordinary game](fifteen.md). For a disjoint blue edge the same tasks and P13, Q13 suffice, since in the pending case the shifted scores two and minus two followed by red between them go to P13. This proves the proposition.

Run `python3 -B oneround.py` for the [check](oneround.py), which imports [the earlier withdrawal routines](q13.py). P13 gives 846 branches to Q11, 120 to H01 and twelve to the mixed triangle with Bob next. The neutral game has one such triangle and 75 moves going to Q11. The Q15 table gives 2, 1, 22, 22 and 55 cases in row order after disjoint reds. The M17 check covers all 135 opening choices in each case and 105 possible first clique moves in the pending case. The checks concern the reductions only.

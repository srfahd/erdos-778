# Four auxiliary wins on even boards

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Proposition.** Bob wins each of the following games for [Erdős 778(iii)](https://www.erdosproblems.com/778). Alice plays next in every case.

* Q12 and Q14 have one red edge already played on twelve and fourteen vertices respectively.
* M16 has a bonus of two at a specified vertex of the sixteen and one blue edge already played. The edge may meet the mark. This uses the convention of [M15](q13.md).
* N14 has the fourteen-clique with scores $+1$ at $b$ and $-1$ at $z$ and zero elsewhere. Two extra moves are pending, one reaching $b$ and the other $z$. Each also contributes to the same withdrawn sum, and Bob must keep their total contribution there nonpositive.

We use red degree minus blue degree with the specified adjustments. A win requires the maximum plus the minimum to be nonpositive. This is preserved by decreasing scores and by combining parts each satisfying it. Withdrawing a pair means splitting its two free edges to each common free neighbor. Bob takes the mate of whichever edge Alice chooses. Every exception is specified. Withdrawn sums including any concessions are nonpositive. A conceded edge is treated as red. The [spare move argument](adaptive.md#1-a-stronger-game) allows a pass there or on completion of an odd subgame. In particular Alice may have the last move.

## 1. Three replies on the marked ten

Write $P_m$ for the untouched clique with a bonus of two at a marked vertex. We use [P10](joint.md) and [P12](win16.md), including the response to a spoke in P12 specified there. We need three particular first replies in P10 marked at 0. The existence of a winning strategy in P10 alone would not justify prescribing them.

| Name | First red | Blue | Bytes | Blue replies checked |
| --- | --- | --- | ---: | ---: |
| spoke | 01 | 02 | 14,351,554 | 14,177,860 |
| near | 12 | 01 | 14,295,173 | 14,111,454 |
| far | 12 | 03 | 13,351,121 | 13,198,972 |

All three win by the [joint target strategy](joint.md#1-the-two-vertices-can-share-a-target). On ten vertices put $a_0=4$ and $a_i=3$ otherwise. For final blue degrees $B_i$ the adjusted scores are $3+2(a_i-B_i)$. A target pair $i,j$ is chosen during play. Bob guarantees $B_k\ge a_k$ off the pair and $B_i+B_j\ge a_i+a_j+5$. The pair sums to at most minus four in scores. By odd parity its smaller score is at most minus three, enough to cover any outside maximum. The sum covers a maximum on the pair as well.

The [additional driver](extra12.cpp) initializes the marked ten and applies the two moves before generating each proof with the [existing generator](make_joint.cpp). A second build replays it with the [independent reader](replay_joint.cpp), starting after the same two legal moves. No search tables are used by the reader. These are counts from one run. The ordering of search choices can affect proof sizes.

## 2. Two leaves on twelve

Let exactly 01 and 02 be unavailable. Only 1 and 2 have nonzero scores, both one. The following tables reduce this game to the ten-vertex tasks of [the order-sixteen proof](win16.md#3-changing-the-reply-to-bc). In $H(u,v)$ add two at $u$ and subtract two at $v$ and also include the current red move, which remains in the ten. For tasks P, Z and S the listed vertex order matches that proof. P in these tables denotes its path, distinct from the marked games with numerical subscripts.

Interchange the two leaves as needed and permute fresh labels throughout. For red 13, 03 or 34 reply 12 and withdraw 02, 12 or 01 respectively. Each gives Q10. For the only remaining move, red 12, take 03 and continue as follows.

| Red | Blue | Withdraw | Task |
| --- | --- | --- | --- |
| 14, 13 | 23 | 02 | $H(1,3)$ |
| 45, 34 | 13 | 01 | $H(2,3)$ |
| 04 | 14 | wait | next table |

After 04/14 the scores at 0 through 4 are $(0,1,2,-1,0)$. The leaves now have distinct roles.

| Red | Blue | Withdraw | Task |
| --- | --- | --- | --- |
| 24, 25, 23, 45, 56, 34, 35 | 13 | 01 | $H(2,3)$ |
| 15 | 24 | 24 | P on 1,0,5,3 |
| 13 | 23 | 23 | Z on 1,0,4 |
| 05 | 24 | 14 | S on 0,2,3,5 |

Each withdrawn pair has its internal edge occupied, identical free neighborhoods outside the pair and sum zero. For example after 15/24 the pair 24 has scores one and minus one. The four named survivors have scores $(2,0,1,-1)$ with 01, 15 and 03 unavailable. Thus this is exactly P. The enumeration checks 64, 62 and 60 free red choices successively.

## 3. The one-edge openings

Let the preplayed red edge be 01 in Q12 or Q14. If Alice's next edge meets it, join the two leaves in blue and withdraw them. Their sum is zero. This leaves the marked game on two fewer vertices at the common endpoint.

Otherwise name the new red edge 23 and take 02. Interchange 0 with 2 and 1 with 3 simultaneously if needed. The third red move is covered by this table.

| Red | Blue | Withdraw | Task |
| --- | --- | --- | --- |
| 03 | 12 | 02 | Mark at 3 |
| 13 | 03 | 03 | Mark at 1 |
| 14 | 03 | 23 | Mark at 1 after spoke 14/10 |
| 04 | 03 | 23 | Two leaves on twelve or near on ten |
| 45 in Q12 | 12 | 01 | Far on ten |
| 45 in Q14 | 13 | 02 and 13 | Q10 |

All withdrawn sums are zero. In the 04 row the scores at 0, 1 and 4 are zero, one and one, with 01 and 04 unavailable. On ten this agrees exactly with a mark at 1, red 04 and blue 01. In the 45 row of Q12 the remaining missing edges are 23 and 45, with scores minus one at 2 and one at each of 3, 4 and 5. This agrees with a mark at 3, red 45 and blue 23. In the 45 row of Q14 additionally split 03 with 12, which adds zero to both withdrawn sums. All other crossing edges needed here have common-neighbor splits.

## 4. M16 and N14

Apply the [M15 argument](q13.md#3-m15) with two more vertices. Here are the details to specify exactly which auxiliary games are used. Write $x$ for the mark.

If the blue edge is $xy$, take $xw$ with $w$ fresh against red $xz$. Withdraw $y,w$ and concede their free internal edge against their sum of minus two. This leaves Q14. Against red $yz$ take $xz$ and withdraw $y,z$, leaving the [ordinary fourteen](joint.md). Against any other red edge take $xw$ with $w$ fresh, withdraw $x,y$ and concede $yw$, leaving Q14.

If the blue edge is $yz$ disjoint from $x$, allow exchange of $y,z$.

* On red avoiding $x$, take $xw$ with $w$ fresh and withdraw $x,w$ then $y,z$. If red missed both $y,z$ this leaves Q12. Otherwise it was $yv$. Concede $zv$ against the sum of minus one, leaving P12 marked at $v$.
* On red $xy$, take $xz$ and withdraw $x,z$. This leaves the ordinary fourteen.
* On red $xb$ with $b$ fresh, take $xy$ and withdraw $x,y$ of sum zero. The only exceptional moves are $yb,xz$. They are precisely the two pending moves of N14.

In N14, if Alice opens either pending move, answer with the other. The adjustments are now either zero, giving the ordinary fourteen, or $+2,-2$ at $b,z$. In the latter game, if she starts the clique with $bz$, take $bc$ with $c$ fresh, withdraw $z,c$ and concede $zc$. This leaves P12 at $b$. If instead she plays $bz$ with both moves still pending, take the pending move reaching $b$ and concede the one reaching $z$, leaving Q14.

For a first clique edge different from $bz$, split the pending moves if still available. The adjustments at $b,z$ sum to zero. Take $bz$ and withdraw $b,z$. If the red edge missed both, Q12 remains. Otherwise the withdrawn sum is minus one. Concede the unique unmatched crossing edge to the third vertex of these moves, leaving P12 marked there.

## 5. Reproduction

Run `sh check_even14.sh` from the repository root. This checks the [tables](even14.py) and generates and independently replays the three new proofs. It checks all 119 first red moves for each version of M16 and the 91 first clique moves in N14, including the pending orientations. It uses the previously established [P10 proof](joint.md) and [P12 proof and ten-vertex tasks](win16.md). Those earlier results have separate checks in `sh check_joint.sh` and `sh check16.sh win`.

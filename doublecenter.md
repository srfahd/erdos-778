# Alternating a leaf between two centers

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game and interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices)
of [Erdős 778(iii)](https://www.erdosproblems.com/778). On twelve
vertices let precisely the indicated edges be unavailable. All
unlisted scores are zero.

**Proposition.** Bob wins each of the following games with Alice next.

| Game | Missing edges | Scores starting at 0 |
| --- | --- | --- |
| A | 01 02 12 13 | $2,-1,0,1$ |
| B | 01 02 03 04 05 12 14 15 | $3,-2,0,1,0,0$ |
| C | 01 02 03 04 05 12 | $1,-2,0,1,1,1$ |

In withdrawing a pair split the two crossings to each common free
neighbor. Its internal edge has been played. Any unmatched crossings
are split in pairs, conceding the last if necessary. Charge one to each
surviving endpoint of such a crossing, so the pair sum increases by at
most the parity of their count. All withdrawals are at sum zero with
no unmatched crossings unless explicitly stated.

## Tasks on ten

For $0\le k\le8$ let $T_k$ on ten have centers 0,1, their edge
unavailable, and $k$ other vertices with both edges to the centers
unavailable. Call these $k$ vertices common leaves. All other edges
are free. If $k$ is even the two centers score $3,-1$ respectively.
If odd they score $2,0$. All other scores vanish. Bob wins these
games as second player. For $k=0$ this is [H01](win16.md) on ten.
For $k=1$ withdraw 1 and the common leaf, leaving the
[marked eight](adaptive.md). For $k=2$ through 8 see the checks
below.

## A family on twelve

Keep 01 and the spokes to the $k$ common leaves unavailable.
The centers score $2,-1$, respectively, where $1\le k\le9$.
In addition a leaf $p$ scores one and has its edge to one center
$u$ unavailable. Use $u=1$ for odd $k$ and $u=0$ for even $k$.
All other scores vanish and all other edges are free. Alice is next.
This includes A at $k=1$.

* On a red avoiding both centers take the free edge from $p$ to
  the other center. Withdraw the centers. Their outside neighborhoods
  agree and the remaining task is [Q on ten](win16.md) with the latest red.
* If Alice takes the free spoke to $p$, join $p$ to a common leaf
  and withdraw these two. Their scores are now one and minus one.
  This leaves $T_{k-1}$.
* On a red spoke to a fresh leaf at $u$ join the two positive leaves
  and withdraw them. Each has played just the spoke to $u$ and
  their common edge. This leaves $T_k$.
* On a fresh spoke from the other center, take that center's edge
  to $p$. This increases $k$ by one, exchanges the roles of the
  centers with respect to the extra leaf and gives the same family
  with the new leaf as $p$.

A fresh leaf exists only when $k\le8$, so the recursive rule
terminates. This proves A.

## A bound after a withdrawal of sum at most minus four

In this case one endpoint scores at most minus three, since final
scores are odd. Its partner covers any maximum in that pair, and
we only need a ceiling of three on the remaining ten. Split all
remaining spokes at 0 there, conceding one if necessary. Include
the possible cost of one from every free spoke at its other endpoint.
On the nine leaves we use [the two degree tests](upto21.md#checks).

* With one red leaf edge already played, three blue leaf edges at
  each vertex suffice if the external scores are at most one.
* With no such edge, allow one external score up to three, requiring
  four blue incidences there and three elsewhere.

Indeed a score is at most its external bound plus eight less twice
the number of blue incidences on the nine.

## Game B

There are three common leaves 2,4,5 and the extra positive leaf
3 at 0. If the red misses both centers take 13 and withdraw the
centers at zero to Q on ten. On red 13 take 23 and withdraw 23
at zero to $T_2$. On a red spoke 16 to a fresh vertex take 06 to
reach the family just proved at $k=4$.

Otherwise the first red is a fresh spoke at 0. Answer it and each
further red at 0 by a fresh spoke until a red $h$ misses 0.
The center 0 stays at three with an even number of free spokes.
Write $N$ for the new blue neighbors at 0. All score minus one.
Give the first new red and blue leaves labels 6,7 respectively.

If $h=17$ and $N$ consists just of 7, take 36 and withdraw 36
at zero. This leaves $T_4$, with common leaves 2,4,5,7. In all
other cases choose $w$ in $N$ with $1w$ free. Take that edge and
withdraw 1 and $w$.

If $h$ misses the pair, its sum before splits is minus five and
the unmatched crossings from $w$ go to 2,4,5. If $h$ meets the
pair its sum is minus four and $h$ removes one such unmatched
crossing or creates one more at its other endpoint. The resulting
sum is at most minus four either way. The three common leaves
initially score zero, so a charge of one is allowed there. If
$h$ misses the pair it is the only red on the nine, with every
external score at most one. Otherwise there is no red on the nine
and only the other endpoint of $h$ may need the allowance of three.
Use the preceding bound.

## Game C

* If the red misses 1 take $1w$ with $w$ fresh. Withdraw $1w$ at
  minus four, splitting its unmatched crossings $0w,2w$. Including
  the charge, 0 scores two with five free spokes, or three with four
  if the red was a spoke. Each leaf has external bound one, with at
  most one red on the nine. Use the same bound.
* If the red joins 1 to a positive leaf, say 13, reply 23. Withdraw
  13 at zero. This is [the star S on ten](win16.md), with 2 its
  negative leaf and 4,5 its positive leaves.
* On a fresh red 16 take 34 and withdraw 34 at zero. The surviving
  order 0,1,2,5,6 followed by the other fresh vertices gives holes
  01, 02, 03, 12, 14 and scores $1,-1,0,1,1$ followed by zeros,
  Alice next. This last task is denoted by C in the script.

## Verification

Run `python3 -B doublecenter.py` with assertions enabled to check
the [transitions](doublecenter.py). The family gives 405 exits to Q,
36 recursive steps and 45 exits to the tasks on ten. In B there
are 1,242 withdrawals with no red on the nine, 2,808 with one red
and 72 continuations at 0. In C the two types of withdrawals leading
to the bound occur 6 and 45 times.

Use [the earlier degree tests](upto21.md#checks) and run
`sh checkcenters.sh`, optionally giving a subset of `2 3 4 5 6 7 8 C`
as arguments. The [script](checkcenters.sh) generates the eight
remaining strategies on ten and verifies them with the
[standalone reader](tenY.md#verification). For initial score $d_i$
and free degree $f_i$ let $b_i=(d_i+f_i-3)/2$. The reader checks
every red choice up to a commitment to one of the following tasks.

* Require at least $b_i$ blue edges at each vertex with an extra
  three required at a single chosen vertex.
* Replace the two individual bounds on a chosen pair by a joint
  requirement of $b_i+b_j+5$, counting blue incidences.

The ordinary bounds imply scores at most three. The first alternative
gives a score at most minus three, the second a pair sum at most
minus four. The latter both covers a maximum there and supplies a
score at most minus three by parity. Negative requirements are harmless.
The reader checks the continuations for the chosen task. These are
counts in one run.

| Task | Latest round | Bytes | Red choices before commitment | Replies after commitment |
| --- | ---: | ---: | ---: | ---: |
| 2 | 7 | 114,753,995 | 83,366 | 114,611,251 |
| 3 | 6 | 32,862,438 | 27,768 | 32,815,804 |
| 4 | 7 | 3,841,681 | 39,920 | 3,775,745 |
| 5 | 6 | 367,769 | 15,610 | 342,724 |
| 6 | 6 | 293,836 | 10,302 | 277,519 |
| 7 | 6 | 12,040 | 1,884 | 9,251 |
| 8 | 5 | 2,845 | 294 | 2,422 |
| C | 6 | 61,722,146 | 9,440 | 61,706,509 |

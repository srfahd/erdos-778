# A marked seventeen reduced to three red graphs

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game and interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The notation P denotes a mark of two, Q denotes one red edge and M here denotes a mark of two with one blue edge played. Alice moves next in each.

**Proposition.** Suppose Bob wins the three [first-player games on eleven](seventeen.md) with three red edges forming a triangle, path or star. Then he wins M on seventeen. This reduction uses neither a marked thirteen nor the two high-center interruptions of the earlier reduction.

## Reaching a star on fifteen

If the blue edge meets the mark, withdraw that pair with sum zero, splitting all crossings. This leaves the [ordinary fifteen](fifteen.md).

Otherwise call the mark $x$ and the blue edge $yz$. Use the [M15 opening](q13.md#3-m15) with two extra vertices.

* If the first red misses $x$, take $xw$ with $w$ fresh. Withdraw $xw$ and $yz$. When red misses $y,z$ this leaves Q13. On red $yv$ leave $zv$ pending from the pair of sum minus one. This is the [one-link marked game](lean27.md#one-link) on thirteen with the link at the mark $v$.
* On red $xy$, take $xz$ and withdraw $xz$, leaving the ordinary fifteen.
* On red $xb$ with $b$ fresh take $xy$ and withdraw $xy$ of sum zero. Retain the links $yb,xz$. All other crossings split. In the fifteen the scores are one at $b$, minus one at $z$ and zero elsewhere.

If a link is played first, take the other. The resulting scores on $b,z$ are zero, zero or two, minus two. The first gives the ordinary fifteen. For either the second case or both links still pending, on a first clique edge different from $bz$ take $bz$ and withdraw $bz$. Split the links if present. If red missed both vertices this gives Q13. Otherwise the withdrawn sum is minus one. The unmatched crossing to the third vertex supplies the one-link marked thirteen as before.

If $bz$ is red with both links still pending, take $yb$ and retain $xz$. This is [Q with a link](pendingq.md) on fifteen, using Q13. Thus it remains to handle red $bz$ from the scores two, minus two. Answer $bw$ with $w$ fresh. We now have a center $b$ of score two and two negative leaves $z,w$ of score minus one. Only the two corresponding spokes have been played.

## Two extra negative leaves

Call the center $a$. On a further red spoke take a fresh blue spoke, for up to two such rounds. After $k$ rounds write $n_1,\ldots,n_{k+2}$ for all the negative leaves and $p,q$ for the positive leaves as available. These names can be permuted independently within each class. Write $t,u,v$ for distinct fresh vertices. The only occupied edges are the spokes to the named signed leaves and the center still has score two.

In the tables concatenate letters to indicate an edge or pair. Split free exterior moves of the same type using one coordinate per withdrawn pair. The exceptions listed are made before those splits. A single edge in the exception column is conceded to Alice. Two edges are split with each other unless indicated otherwise. All games remaining have Alice next except the last three C games.

For $k=0$ use these replies to a nonspoke.

| Red | Blue | Withdraw | Exception | Task |
| --- | --- | --- | --- | --- |
| $n_1n_2$ | $at$ | $n_1n_2,at$ | — | ordinary 11 |
| $n_1t$ | $n_1n_2$ | $an_2,n_1t$ | — | ordinary 11 |
| $tu$ | $n_1n_2$ | $an_1,n_2v$ | $n_2v$ | Q11 |

For $k=1$ the following table covers all nonspokes.

| Red | Blue | Withdraw | Exception | Task |
| --- | --- | --- | --- | --- |
| $n_1n_2$ | $n_1p$ | $n_2n_3,n_1p$ | $n_2n_3,n_1n_3$ | P11 at $a$ |
| $n_1p$ | $n_2p$ | $n_1n_3,an_2$ | $n_1n_3,n_3p$ | P11 at $p$ |
| $n_1t$ | $n_1n_2$ | $an_2,n_1t$ | keep $n_2p,n_2n_3$ as links | N11 |
| $pt$ or $tu$ | $n_1p$ | $an_1,n_2n_3$ | $n_2n_3$ | Q11 |

In N11 the scores are one at $p$ and minus one at $n_3$, with the two indicated links to a pair of sum zero. Use the [N argument](q13.md#3-m15) with two fewer vertices. It needs the ordinary eleven, Q11, Q9 and P9.

For $k=2$ use these replies.

| Red | Blue | Withdraw | Exception | Task |
| --- | --- | --- | --- | --- |
| $n_1n_2$ | $n_1p$ | $n_2n_3,n_1p$ | $n_2n_3,n_1n_3$ | P11 after a spoke round |
| $n_1p$ | $n_2p$ | $n_1n_3,n_2p$ | $n_1n_3,n_3p$ | P11 after a spoke round |
| $n_1t$ | $pq$ | $pq,n_2n_3$ | $n_2n_3$ | R11 |
| $tu$ | $pq$ | $pq,n_1n_2,n_3n_4$ | concede $n_1n_2$ and $n_3n_4$ | D9 |
| $pq,pt,at$ | wait | $n_1n_2,n_3n_4$ | concede $n_1n_2$ and $n_3n_4$ | C11 |

In the first two rows the surviving mark $a$ has red spoke $aq$ and blue spoke $an_4$ in the [marked-eleven strategy](fifteen.md). In R11 use the order $a,n_1,n_4,t$ with scores $2,0,-1,1$ and missing edges 01, 02, 13. In D9 a mark at $a$ is disjoint from red $tu$. Both [R11 and D9](preload.md) are known. The other small games are in the [order-seventeen proof](win17.md).

In the last row Bob has not spent his move. The only occupied edges on eleven are $ap,aq$ and the current red edge. Every surviving score equals its degree in these three edges. This gives exactly the three stated hypotheses, with Bob to play.

Run `python3 -B m17links.py` for the [checks](m17links.py) of the three tables. There are 103, 101 and 99 possible red moves in the consecutive positions. The last row contributes one triangle, sixteen paths and eight stars. The checker uses the worst score at each coordinate over the two possible orientations of each mixed split.

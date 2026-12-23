# A link in the one-edge game

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [signed scores and interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices) for [Erdős 778(iii)](https://www.erdosproblems.com/778). Let Q denote a clique with a single edge already red, Alice next.

**Lemma.** Suppose Bob wins Q at order $m\ge 2$. On $m+2$ vertices start with the scores and unavailable edge $ac$ of Q, subtract one at any vertex $b$ and add a pending link $bX$ to an exterior pair of sum minus one. Alice plays next. Bob can keep this pair's sum nonpositive and win the comparison on the remaining vertices.

**Proof.** After one reply withdraw the indicated pair and split the two crossings to each common free neighbor. Two exceptional edges remain outside the surviving clique. Split them together. In every case the remaining game is bounded by Q at order $m$. Use fresh vertices $u,v$ as needed.

If Alice opens $bX$, play $au$ and withdraw $uv$, where $u,v$ are distinct vertices off $ac$ and may include $b$. Split $uv$ with $av$. The pair sums to minus one before the split, and the score at $a$ is at most one afterwards.

Suppose $b$ lies off $ac$. Allow exchange of $a,c$.

| Red | Blue | Withdraw | Split | Surviving red |
| --- | --- | --- | --- | --- |
| $f$ missing $b,c$ | $ab$ | $bc$ | $bc,bX$ | $f$ |
| $ba$ | $au$ | $bu$ | $bu,bX$ | $ac$ |
| $bt$ with $t$ off $ac$ | $ab$ | $bt$ | $at,bX$ | $ac$ |

In the first two rows the withdrawn sum is minus one. In the last row it is zero, both split edges count once there and the score at $a$ is at most one. Every edge missing $b$ misses at least one endpoint of the unavailable edge.

Otherwise take $b=a$ by exchanging the labels. Here $t,s$ are off $ac$.

| Red | Blue | Withdraw | Split | Surviving red |
| --- | --- | --- | --- | --- |
| $at$ | $cu$ | $cu$ | $au,aX$ | $at$ |
| $ct$ | $cu$ | $au$ | $au,aX$ | $ct$ |
| $st$ | $as$ | $ac$ | $cs,aX$ | $st$ |

The withdrawn sums are minus one, minus one and zero. The first split cancels at $a$ and costs at most one at the withdrawn pair. The second pairs an internal edge with a crossing. The last cancels at the pair and leaves $s$ at most one. In each table $X$ gains at most one. This proves the lemma.

In particular [Q13](q13.md) and [Q14](even14.md) cover the corresponding linked games on fifteen and sixteen vertices. The same applies whenever an earlier reduction would reach Q after conceding a single crossing to a pair of sum at most minus one and that crossing is still free.

Run `python3 -B pendingq.py` for the [check](pendingq.py). It verifies all $13{,}555$ choices of link endpoint and first red edge for $2\le m\le16$, using the two orientations of each mixed split.

# Playing the clique of leaves first

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778) let Alice open with $xy$. The $m=n-2$ other vertices are the leaves. Call their clique the core. The two spokes $xi,yi$ at a leaf $i$ form its row. A red spoke is early if a core edge is still free when Alice takes it.

**Theorem.** For every $n\ge4$ Bob can open on any prescribed core edge and win if Alice plays no early spoke. After the core fills, Alice may play the spokes in any order. More generally the same strategy wins under the condition on early rows in Section 3.

This complements [playing the spokes first](double.md). The obstruction in Section 4 shows why the result of the core game alone need not suffice if Alice can play spokes early.

## 1. Breaking ties on the core

Write scores as red degree minus blue degree. On the full board the score at a vertex is twice its red degree minus $n-1$. Thus Bob wins precisely when the largest and smallest scores sum to at most zero. Let $c$ count only the edges of the completed core. Write $c^\downarrow$ for the entries in decreasing order. Bob can guarantee
```math
 c^\downarrow\le_{\rm lex}(-c)^\downarrow,\qquad c\ne0.
```
In particular if $t=-\min c$, then $t\ge1$, every score is at most $t$, and at most as many leaves have score $t$ as have score $-t$. The last assertion uses the comparison past the first entry.

Indeed, Bob moves first on the core. If he cannot guarantee the weak lexicographic inequality, determinacy gives Alice the opposite strict inequality as second player. Reversing colors gives Bob a strict win for this comparison as second player. He can also obtain it as first player by taking an extra edge and leaving it free in the simulation. Feed each red move into the simulation. Whenever the simulated reply is already blue, take any spare edge if possible. Finish any remaining simulation hypothetically. Every simulated blue edge is blue in reality. Decreasing coordinates can only decrease the ordered vector and increase its ordered negative. This contradicts Alice's strict guarantee.

Put $M=\binom m2$. The sum of the core scores is $-2$ for odd $M$ and zero otherwise. For even $M$ use the [last exchange](starinterrupt.md) on Bob's turn with two core edges left. If one completion would give all zeros, take its red edge in blue. The exchange of the two colors gives equally many scores $2$ and $-2$, with all others zero. This preserves the comparison and excludes all zeros. Otherwise keep the original strategy. The opening can be prescribed by symmetry of the clique.

Whenever Alice plays an early spoke, Bob takes its mate in the same row. This is always possible since every previously touched row is complete. These two moves leave the core turn unchanged. Thus the core play alternates starting with Bob, whether or not Alice interrupts. If any spokes remain after the core fills, Bob starts on them for even $M$ and Alice for odd $M$.

## 2. Finishing with all rows free

Bob can split any partition of the remaining spokes into pairs, giving one of each color in every pair. As second player he answers with the mate. As first player he opens any pair with either spoke. When Alice takes a spoke in a fresh pair, answer with its mate. When she completes the pair pending from Bob's opening, open another fresh pair unless play has ended. In particular Bob can prescribe one blue spoke when he starts.

There are two ways to use these splits.

* Split a row by itself to keep its leaf score unchanged. One center gains one point and the other loses one.
* Match two leaves $i,j$ and split $xi,xj$ and $yi,yj$. Each center gets zero from these four edges. The two leaf scores change by opposite amounts in $`\{0,2,-2\}`$. If their initial scores are $t,-t$, their final scores sum to zero.

If $t>1$ and Alice starts on the spokes, set aside one leaf of score $-t$ to split its row by itself. Match as many $t$ leaves with $-t$ leaves as possible among the remaining leaves. Split the rows of any unmatched $t$ leaves by themselves. There is at most one such leaf, since only one minimum could have been set aside. Match the other leaves arbitrarily in pairs, splitting the last row by itself if needed.

All leaves outside the matched $t,-t$ pairs finish at most $t$. Indeed a leaf entering an arbitrary match starts at most $t-2$ by parity. There is a final score at most $-t$ as well. If $t>1$ and Alice starts on the spokes this follows from the set-aside row. If $t>1$ and Bob starts, he opens with a spoke at a minimum, which therefore cannot increase. For $t=1$ the final leaf scores are odd and their sum is still at most zero.

Each center starts at one from $xy$. Let $g$ count the rows set aside or split by themselves for being unmatched maxima, before the possible last row. The largest center score is at most $1+g$ plus a possible extra one for that last row. More precisely the bound is
```math
 1+g+((m-g)\bmod 2).
```
It has the parity of $t$, since each core score has the parity of $m-1$. Thus $1+g\le t$ suffices. For $t\ge3$ use $g\le2$. For $t=1$ we have $g=0$. For $t=2$ only $-2,0,2$ occur. If Alice starts on the spokes the core sum is $-2$, so one minimum can be set aside without leaving an unmatched maximum. If Bob starts he sets aside none. Thus $g\le1$.

If a global maximum occurs in a matched $t,-t$ pair, the other member supplies its negative. Otherwise the maximum is at most $t$ and there is a score at most $-t$. This proves the theorem.

## 3. Allowing early rows

Suppose $k$ rows were split early. Let $a$ be the number of these red spokes at $x$ minus the number at $y$. The centers now have scores $1+a,1-a$. All leaf scores are still $c$. Among the rows still free let $h$ and $l$ count the leaves with scores $t$ and $-t$ respectively.

Set $r=1$ if $t>1$, $M$ is odd and no early row has score $-t$. Otherwise set $r=0$. Use the construction of Section 2 on the free rows, setting aside $r$ minima. Now
```math
 g=r+\max(0,h-l+r).
```
**Bob wins whenever**
```math
 |a|+g\le t-1.
```
Indeed the center bound is now $1+|a|+g+((m-k-g)\bmod 2)$, again of the parity of $t$ because $a\equiv k\pmod2$. A minimum on an early row already supplies the required negative score. Otherwise the proof of Section 2 still supplies it. The criterion applies even if all rows are complete.

In particular it suffices that $t\ge1+k+\max(k,2)$. When $r=0$ we have $h-l\le k$ by the core comparison. When $r=1$ every minimum is still available and $h\le l$, so $g\le2$. The condition uses the actual core scores. It gives no unconditional allowance of a positive number of early spokes by itself.

## 4. An obstruction to using the core comparison alone

For $m\ge5$ fix any blue core opening $b$ after $xy$. Suppose Bob plays a separate game on the spokes, answering each red spoke by a blue spoke. **Against every such strategy Alice can play all the spokes immediately so that some legal completion of the core satisfies both guarantees of Section 1 and gives Alice a strict win on the full board.** The completion may depend on the spoke play. This rules out a proof requiring success for every core outcome satisfying those guarantees. It leaves open a strategy controlling which outcomes occur in response to the spokes.

### The order of play

After $b$, Alice takes $xi$ on a fresh row at each turn as long as Bob takes $yi$ in reply. If this continues, Alice owns the entire star at $x$ and wins regardless of the core. A completion satisfying Section 1 exists by playing out the prescribed opening strategy there.

At the first different reply, Alice has just taken $xu$ and Bob has opened a fresh row $v$. Alice takes $yu$. It is now Bob's turn with exactly one incomplete row, containing his spoke at $v$. Whenever he opens a fresh row, Alice takes the other spoke there. Eventually he must complete $v$. Alice then starts on any remaining fresh rows and splits them all by the first-player rule of Section 2. Both spokes at $u$ are red, both at $v$ are blue, and every other leaf has a split.

There were $2m$ consecutive spoke moves beginning with red and ending with blue. The next core move is red, just as it would have been immediately after $b$. Thus any core red graph with $\lfloor M/2\rfloor$ edges avoiding $b$ gives a legal completion by alternating the remaining colors.

### A compatible core

Write $k=\lfloor m/2\rfloor$ in this construction. Except when $m=6$, partition the leaves into $A,B$ of sizes $k,m-k$ with $b$ internal to one part. Start the core red graph with all crossings. Delete a matching of $\lceil k/2\rceil$ crossings. This leaves $k(m-k)-\lceil k/2\rceil=\lfloor M/2\rfloor$ red edges.

* For even $m\ge8$, put $u,v$ and both ends of $b$ in $A$. Avoid $u,v$ in the matching, possible since $k-2\ge\lceil k/2\rceil$. The matched vertices have score $-1$ and the others $1$. There are at least as many negatives as positives, and $c_u=c_v=1$.
* For odd $m\ge5$, put $u$ in $A$. Put both ends of $b$ in $A$ if it contains $u$ and in $B$ otherwise. Avoid $u$ in the matching, and also avoid $v$ if it belongs to $B$. This is possible since $k-1\ge\lceil k/2\rceil$. The unmatched vertices in $A$ have score $2$, the matched vertices in $B$ have score $-2$, and the others zero. Again the negatives are at least as numerous as the positives. Here $c_u=2$ and $c_v\ge0$.

For $m=6$ join $u$ and $v$ in red to three of the other four leaves each. Omit different neighbors $p,q$ respectively and join $p,q$ in red. If $b$ joins $u$ or $v$ to one of the four, omit that neighbor at that endpoint. If $b$ lies among the four choose $pq\ne b$. The edge $uv$ is always absent. These seven red edges give score $1$ at $u,v$ and $-1$ elsewhere.

All these vectors satisfy Section 1. The spokes add two to $c_u$ and subtract two from $c_v$. In even order the leaves now have maximum at least three and minimum at least minus one. In odd order the bounds are four and minus two. The two center scores sum to two. Whether the global minimum is on a leaf or at a center, adding the maximum in that same group gives a strictly positive sum. This proves the obstruction.

## Checks

Run `python3 -B corefirst.py` with assertions enabled. The [script](corefirst.py) checks the core objective by minimax on two through five leaves. For two through eight leaves it tests 269 numerical score types, 80,592 eligible plans including early rows and 1,185,414 orientations. Equal scores are interchangeable when selecting early rows. It also follows all 2,173,500 blue spoke schedules against the stated obstruction strategy on five through eight leaves and reconstructs the alternating core play for 5,446 choices of $b$ on five through 32 leaves, fixing $u,v$ by relabeling. The proofs need no computation.

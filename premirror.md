# Taking an internal edge before completing the last ordinary orbit

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Here is a change to the [mirror rule](mirrorlimit.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). Use the two-center setup with $m=n-2\ge6$ leaves. Assume there is just one promised spoke left, all interruptions so far have been ordinary and every earlier one has its blue partner image. Count the last spoke provisionally as red.

**Proposition.** Suppose Alice now opens the last unused ordinary orbit. Bob wins from here with no further restriction. In particular the counterplays against the mirror rule can be stopped one move before the first internal interruption.

Let $e$ be the new red edge and $h=p(e)$ its free image. Compute the provisional scores by counting $h$ blue. Each pair $i$ has opposite provisional scores of magnitude $U_i$, since the ordinary orbits and the spoke contributions cancel under $p$. A singleton has score zero. Let $U=\max_i U_i$.

* If the maximum is attained by two or more pairs, take $h$ in blue. On the next turn secure an internal edge of a maximizing pair. All its links are already decided. The resulting score $-U-1$ covers every other score.
* If just one pair $A$ attains the maximum, **take its internal edge instead of** $h$. Every other pair has magnitude at most $U-2$ since all the $U_i$ have the same parity. If $h$ misses $A$, count it red in the worst case. Each endpoint gains two over the provisional score and can also gain one on its internal edge. Thus every other score is at most $U+1$ and $A$ supplies $-U-1$.
* If $h$ joins $A,B$, reserve $h$ and the internal edge of $B$ as a split. With $h$ blue the score $-U-1$ at $A$ suffices. With $h$ red, the pair $A$ sums to zero and offers a score at most $-U+1$. The internal edge of $B$ is now blue, so every other score is at most $U-1$.
* If $h$ joins $A$ to a singleton, allow $h$ to be red. Again $A$ then sums to zero and offers a score at most $-U+1$. The singleton reaches at most two.

These statements include the centers. For even $m$ their provisional scores are one and one. For odd $m$ they are zero and two, and each $U_i$ is odd because the two links to the singleton contribute opposite units. Thus $U+1\ge2$ in odd $m$ and $U-1\ge2$ in its unique-maximum case. Any blue play on a promised red spoke only lowers the relevant scores. If a desired split has to be opened by Bob himself, the usual [spare move rule](adaptive.md#1-a-stronger-game) guarantees at least one blue per split, which is sufficient.

The same rule applies in the [odd-order single-center version](duelodd.md). There is no singleton among its paired leaves, and each provisional magnitude is odd because the spoke signs on a pair are opposite units. The center has score at most two and the separated vertices cover one another. Again the stated bounds suffice.

## An earlier test

The unique-maximum rule can be used earlier. Suppose all singleton links, if any, have been played. After provisionally counting the image $h$ blue, let $r_i$ be the remaining degree at either endpoint of pair $i$, excluding its internal edge. These two degrees agree by the partner symmetry of the free graph. If for some $A$
```math
 T=U_A-(r_A\bmod 2)\ \ge\ 2+\max_{i\ne A}(U_i+r_i),
```
take the internal edge of $A$ in blue. Pair the $r_A$ remaining links at each endpoint of $A$ among themselves. If $r_A$ is odd pair the two leftovers together. Here $h$ has already been excluded. Use the same additional split with $h$ and the internal edge of $B$ when $h$ joins $A,B$.

To check the bounds, count every split with one edge of each color. These links preserve the sum at $A$, and its provisionally lower endpoint can rise by at most $r_A\bmod 2$. Each other pair has scores bounded above by $T-2$ before charging its internal edge and the possible change of $h$. Thus the argument above works with $T$ in place of $U$. In odd $m$, each $U_i+r_i$ is odd by final degree parity after excluding the internal edge. In particular $T\ge3$ then. No hypothesis is needed on moves following this test.

One may relax the test on the other pairs by assigning additional splits. Keep $T$ as defined above and require $T\ge2$ in even $m$ or $T\ge3$ in odd $m$. Let $G$ consist of the remaining ordinary edges off $A$, excluding $h$. For a vertex $v$ in a pair $i\ne A$ with provisional score $d_v$, request
```math
 2\max(0,\lceil(d_v+r_i-T+2)/2\rceil)
```
incident edges of $G$. If these requests can be met without assigning any edge twice, split each vertex's assigned edges in pairs. Each split saves two at that vertex compared with counting all $r_i$ links red. Thus its upper bound before charging the internal edge and $h$ is again $T-2$. The assignment can be tested by Hall's criterion, comparing each subset's total request with the number of edges of $G$ incident to at least one of its members.

## Check

Run `python3 -B premirror.py`. The [test](premirror.py) checks the last-orbit rule for 8,796 choices of provisional scores of magnitude at most four and final image, including a singleton in one set of tests. It checks both orientations when a split with the remaining image is needed. The earlier sufficient tests are proved by the bounds above.

# A signed clique with one more positive sign

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Give every vertex of a clique of order $m=4k+3$ an initial sign $1$ or $-1$, with sum one. Bob takes the first edge, then Alice and Bob alternate, with red edges adding one and blue edges subtracting one at each endpoint. Alice is Red. For the vector $d$ of final scores put $F(d)=\max d+\min d$. Ask for a Bob strategy ensuring both $F(d)\le0$ and $\min d\le-3$.

At $m=3$ this fails. After a blue edge joining the positives either red move works. After a mixed blue edge take the other mixed edge in red. Every score ends in $`\{-1,1\}`$.

At $m=7$ Bob can win. The following reduction also describes necessary conditions for failure at any larger order.

## Two smaller games

Assume $m\ge7$. On $t=m-2$ vertices Alice now starts. Use the same scoring convention.

* In game A the signs have sum three. Alice needs $F\ge2$ and maximum at least five.
* In game B the signs have sum minus one. Alice needs $F\ge2$ or all scores in $`\{-1,1\}`$.

A failure of Bob's original goal implies Alice wins **both** games. For A, Bob opens on two negative vertices and splits the two links to every other vertex. The scores on the removed pair sum to minus four. Their larger score is no greater than the magnitude of the smaller score and their smaller score is at most minus three. If Alice misses her goal in A the full board gives both of Bob's requirements. For B use two positive vertices in the opening. The pair now sums to zero, so Bob's win on the rest suffices. In either case Bob can answer in the same part since every part has even size after the opening.

This proves the assertion for order seven. In game A on five vertices label vertices cyclically modulo five and split the outgoing edges of each vertex to its next two neighbors. This partitions the edge set into pairs. Every vertex gets at least one incident blue so even a positive vertex scores at most three.

## Comparing the two strategies

Suppose Alice has both strategies. Fix one of each. In B let $e$ be the first red edge. Select **any** initially positive vertex $r$ in B outside $e$ and relabel A so that the initial score vectors sum to $2\mathbf1_r$. This is possible since B has $2k$ positives, with $2k\ge4$ for the remaining orders.

Omit $e$ from B. From there, supply the strategy in A with every subsequent red move in B as a blue reply. Use the red moves in A as the blue moves in B, replacing the extra free edge $h$ (initially $e$) with any available B edge whenever requested. This replacement becomes the new $h$. At each A turn its free set is the B free set plus $h$. Since $\binom t2$ is even, B ends with blue. Only one edge is free in A, taken in blue there.

Let $u$ be the resulting vector in A and $v$ that in B. Then
```math
 u+v=2\mathbf1_r+2\mathbf1_e-2\mathbf1_h.
```
As $\max u\ge5$ and every entry of the sum is at most two, $\min v\le-3$. Hence both comparisons are at least two. The sum of the two comparisons cannot exceed four. Indeed $\max u+\min v\le2$ and $\max v+\min u\le2$. Thus
```math
 F(u)=F(v)=2,\qquad
 \max u=\max v\ge5,\qquad
 \min u=\min v=2-\max u.
```
Every maximizer of one copy is a minimizer of the other. Every maximizer in either copy must be in $`C=(e\cup\{r\})\setminus h`$, so $|C|\ge2$ and the two sets of maximizers are disjoint. In particular at least one of the two plays has a unique maximizer. If $h$ meets the triple each has a unique maximizer.

The replacement choices may always prioritize an available edge within the triple. With this choice the last extra edge is not internal to the triple, so the first omission and every later extra internal edge must eventually have been played red in A. This is a restriction on the linked histories. An internal edge taken normally in B need not have been an extra edge. No contradiction at general orders is claimed.

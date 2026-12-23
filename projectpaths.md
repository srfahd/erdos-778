# Paths and cycles after projection

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [iterated projection](projective.md) in the residual game. Bob can force a strict win playing second but cannot force a heavy win playing first. At the end of the projection let $G$ have the retained vertices and only the ordinary edges between them. The other moves are single incidences and possibly one move with no endpoints.

**Theorem.** If the maximum degree of $G$ is at most two, the original graph and scores are in [the two-center family](twoactive.md#the-family-and-its-application). There is no bound on the number or length of the paths and cycles.

We may assume some vertices remain. Let $d$ count all moves at a vertex, including its single move if present. By the projection bounds, $d\ge2$, the initial score $s$ satisfies $-d\le s\le d-2$ with the parity of $d$, and $d+|s|>2$. Thus the complete list of types is

| Type | $s$ | $d$ | Degree in $G$ |
| --- | ---: | ---: | --- |
| $P$ | 1 | 3 | 2 |
| $Q$ | −1 | 3 | 2 |
| $R$ | −3 | 3 | 2 |
| $F$ | −2 | 2 | 1 or 2 |

The sum of these initial scores is at least minus two. Recall the two tests on the projected board. Bob second forces $H$ or $L$, and Bob first cannot force $H$, where
```math
 H:\quad\min z\le-4,\qquad\max z+\min z\le-2,
 \qquad
 L:\quad z\le0,\qquad\sum z_i\ge-2.
```
Each remaining move can be blue in a coloring satisfying $L$. In particular two vertices of type $F$ cannot be adjacent. A blue edge between them would give two scores at most minus two.

## Local strategies

We use strategies on disjoint sets of moves. A player may use a first-player strategy on one set and second-player strategies on the others, answering in the same set. If a desired reply is unavailable because its game ended, take a spare move as in [ordinary interleaving](adaptive.md#1-a-stronger-game). In particular a player can ensure a hit on any number of disjoint pairs, taking the mate when the opponent opens a pair. This works even if the player must start, by opening a pair and renewing on a capture. All the guarantees combined this way below are preserved by giving that player extra moves. To see the spare rule directly, leave such a move free in the simulation. If it is requested later, take another spare. Complete the simulation hypothetically if the actual board fills first. The player's actual set contains the simulated one. This argument also allows moves outside every prescribed set.

Only $P$ can score above two, and it does so only when all three of its incidences are red. Bob can prevent this at all $P$ vertices by pairing each single move there with one incident ordinary edge, choosing distinct edges. On a consecutive run of $P$ vertices in a path or cycle choose the edges in the same direction toward one end, using the edge leaving the run at that end. In a cycle consisting entirely of $P$ vertices use a cyclic direction. Thus one of the two edges leaving any run can be reserved for a different purpose.

## Excluding type R

If a vertex of type $R$ exists, Bob as first player opens there and pairs its other two moves. This gives it score at most minus four. Open toward a $P$ neighbor if possible. That neighbor is covered, so at most one edge of the opening vertex is unavailable as an exit from the remaining runs of uncovered $P$ vertices. Pair at all those vertices as just described. This gives $H$, a contradiction.

From now on no score can fall below minus four. Say that a negative vertex, meaning a vertex of type $Q$ or $F$, is covered by Alice if she takes an incidence there. Exactly the uncovered negative vertices end at minus four. Thus $H$ means there is an uncovered negative vertex and no $P$ has all three incidences red.

## Two F vertices separated only by Q vertices

Suppose there is a path
```math
 F_0,Q_1,\ldots,Q_k,F_1
```
in $G$, where $k\ge1$. Reserve all moves incident with these vertices for Bob's attack. Unless their component is a cycle with all remaining vertices of type $P$ forming a nonempty consecutive run, the attack can be combined with the pairs at the $P$ vertices. Indeed, a run with both exits reserved would complete precisely such a cycle.

On the reserved moves Bob starts at $F_0Q_1$. Alice must cover $F_0$ by its other move, or Bob can take that move and finish his attack. Bob continues along the path in order. When he has just taken the second ordinary edge at $Q_i$, Alice must take its single move, or Bob can do so. At the last edge of the path there are two threats, at $Q_k$ and $F_1$, with distinct remaining moves. Hence one negative vertex can be left uncovered. The same-set replies and spare rule above now give $H$ for Bob as first player, a contradiction.

Thus every such path must be in the stated exceptional cycle.

## Two adjacent P vertices

Suppose a component $C$ of $G$ contains two adjacent $P$ vertices. Include all its single moves in $C$. On the rest of the board Alice as second player can prevent an uncovered negative vertex with no all-red $P$. Indeed otherwise Bob as first player would force this on the rest and use his disjoint pairs at all $P$ vertices of $C$, giving $H$ on the whole board.

We show that Alice as first player on $C$ can give some $P$ score at least two while covering every negative vertex in $C$.

* On a cycle entirely of type $P$ take any edge and pair the other two moves at one end.
* If $C$ contains the path of the preceding section, it is the exceptional cycle, with at least two consecutive $P$ vertices. Open on the edge from $F_0$ to its $P$ neighbor. Pair that neighbor's single move with its edge to the next $P$. Pair the two edges at $F_1$ and pair each $Q_i$ single move with its edge toward $F_0$. These pairs are disjoint.
* Otherwise each maximal consecutive run of negative vertices has at most one $F$. Open on an edge joining a negative vertex to the end of a run of at least two $P$ vertices. Pair the single move at that end with its edge to the next $P$. Ignore the negative vertex just covered. In every remaining negative run, if an $F$ occurs pair its two moves. On each side of it pair each $Q$ single move with the edge pointing away from the $F$. In a run with only $Q$ use one common direction. All these pairs exist, since the endpoints of a path component are of type $F$. The edge to the ignored negative vertex on the other side from the opening, if needed, is still available.

Use this strategy in $C$ together with the second-player strategy on its complement. The two objectives are increasing in the set of red moves. A positive score excludes $L$. Either some $P$ on the complement is entirely red or there is no uncovered negative vertex anywhere, so $H$ also fails. This contradicts Bob's second-player guarantee. Hence no two $P$ vertices are adjacent.

## Hall's condition

In each component the number of $P$ vertices is at most the number of negative vertices. Thus every component has nonpositive initial score sum. The exceptional cycle is now impossible. Its run of $P$ vertices could have length only one, so its score sum would be $1-4-k\le-4$ against the global lower bound of minus two. A cycle consisting entirely of negative vertices and containing an $F$ is impossible for the same reason, since it has length at least three. In particular every consecutive run of negatives has at most one $F$.

For any vertex subset consider its induced components separately. In a path on $t$ vertices, including an isolated vertex, write $p,f$ for the numbers of $P,F$ vertices. Then $f\le p+1$, since the $P$ vertices separate the negative runs. Thus
```math
 \sum(s_i+2)=t+2p-f\ge t-1.
```
On a cycle we have $f\le p$, giving a sum at least $t$. This verifies Hall's inequality for every subset of the retained vertices. The [persistence of Hall failures](projective.md#retaining-every-failure-of-halls-condition) proves the theorem.

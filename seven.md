# A seven-clique opening for the one-against-two game

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md)

**Theorem.** In the second game of [Erdős problem 778](https://erdosproblemaday.com/problem/778), Bob wins for every $42\le n\le56$.

Bob first makes a blue seven-clique, then prevents a red one by a potential bound. The critical difficulty is that Alice can already have made more than 21 moves before this defense starts. We use the speed of the local strategy when she plays elsewhere to rule out early concentration of her edges. We then bound the potential without assuming that shifting preserves the absence of a red clique.

## 1. Recruitment

Label Alice's first red edge $02$. Bob takes $01,12$. Call 0 and 1 the anchors. As in [the six-clique opening](extension.md), maintain a set $S$ of $t$ recruits outside $0,1,2$ joined to both anchors in blue. Initially $S$ is empty. Just after Alice's move $A_{t+2}$, look for the following subsets of $S$ in order and stop at the first successful test.

1. Nine vertices with at most one red edge.
2. Ten vertices with a red matching of size at most three and no other red edges.
3. Eleven vertices with a red matching of size at most five and no other red edges.

On failure, recruit another vertex, excluding both endpoints of $A_2$ and requiring all its edges to the anchors and previous recruits to be free. Take its two edges to the anchors. No blue edge has yet been played inside $S$. An internal red edge must have been played after both endpoints were recruited, hence no earlier than $A_4$. There are at most $u-1$ internal red edges at a test on $u\ge1$ recruits.

Give a red graph the score twice its order minus its edge count. **Failure implies score at most 16.** Indeed, delete vertices of current degree at least two until a matching and isolates remain. No deletion lowers the score. A matching of score at least 17 needs at least nine vertices. On nine or ten it has at most one or three edges respectively. On eleven or more keep any eleven. Each outcome contradicts failure on the original vertex set.

Thus failure requires at least $2u-16$ edges and is impossible for $u\ge16$. Recruitment always works up to that point. Among $n-3-u$ candidates, $A_2$ excludes at most two and each later move excludes at most one by a red edge to the anchors or recruits. For $0\le u\le15$ we have $n-3-u>2+u$. The successful test therefore has $9\le t\le16$.

At the **previous** failed test, immediately after $A_{t+1}$, let $u=t-1$, let $m$ count the red edges on these $u$ recruits, and let $s$ count the vertices they touch. We have

```math
 \ell=2t-18\le m\le u-1.
```

Delete vertices of current degree at least three until none remains, say $p$ deletions. The score rises by at least $p$ and stays at most 16 by failure. At most $s-p$ edges remain, by the degree bound of two. Hence

```math
 16\ge\max(2u-m+p,2u-s-p).
```

It follows that $p\le15-u$ and $s\ge3u-31$. In particular $s\ge2t-20$ for $t\ge14$. These lower bounds for the edge and vertex counts continue to hold after further play.

## 2. Why Alice cannot concentrate 21 edges

On the chosen board $B$ use the [local lemma](centers.md), Sections 1–2. Bob takes $L\le9$ blue turns to make a five-clique, which with the anchors gives seven. For $|B|\ge10$ he needs at most eight turns. For $|B|=9$ he also guarantees $L-i\le5$, where $i$ counts Alice's intervening moves inside $B$.

We evaluate the red graph just after $A_{t+2+L}$, the first red move following the local win. There are enough edges for all these turns since $t+2+L\le27$ and $n\ge42$.

Fix a seven-set $H$ avoiding the anchors. Let $r$ be its red edge count just before starting the local game. There are exactly $L$ further red moves up to the evaluation time. If $r\le11$ we are done, so assume $r\ge12$.

Write $a=|H\cap S|$ and let $f$ count red edges in $S$ with at least one endpoint outside $H$ just before the local game. These $f$ edges occur from $A_4$ onwards. Of the first three moves, $A_1$ meets an anchor, $A_2$ avoids $S$, and $A_3$ cannot have both endpoints in $S$. Thus when $7-a=0$ neither $A_2$ nor $A_3$ can count toward $H$, and when $7-a=1$ only $A_3$ can. Consequently

```math
 r\le t-1-f+\min(2,7-a),\qquad t-a-f\ge r-6.
```

Deleting from $S$ one endpoint outside $H$ of each of the $f$ edges leaves $H\cap S$ plus at least $t-a-f$ isolated vertices. The current $S$ cannot have ten vertices with at most one red edge. Removing the latest recruit if necessary and undoing the last red move would yield a successful nine-vertex test one recruit earlier.

In particular $a\ge2$, since for $a\le1$ the first inequality gives $t-a-f\ge r-2\ge10$. Two vertices of $H\cap S$ and the isolates span at most one red edge. Thus $2+r-6\le9$, giving $r\le13$. For $r=13$ this same construction gives a successful nine-vertex test, so Bob necessarily chooses a board of order nine. On larger boards $r\le12$ and $L\le8$ suffice.

On a nine-vertex board let $j=|H\cap B|$. These $j$ vertices and the isolates are disjoint and together span at most one red edge. Thus $j+r-6\le9$. At most $\binom j2$ of the $i$ local replies count toward $H$. Its red edge count at evaluation is at most

```math
 r+L-i+\binom j2\le r+5+\binom{15-r}{2}\le20
```

for $r=12,13$. This proves that the nonanchors contain no red seven-clique.

## 3. Bounding the potential after the opening

At evaluation let $P$ sum $3^r$ over all seven-sets containing no blue edge, with $r$ the number of red edges in the set. We will show $P<3^{21}$, using the following consequences of the opening.

* There are $9\le t\le16$ recruits in $S$, with both edges to the anchors blue, and at most $t+11$ red edges in total. The edges $02,01,12$ are red, blue, blue respectively.
* At least $\ell=2t-18$ red edges are internal to $S$. For $t\ge14$ they meet at least $2t-20$ recruits. The endpoints of Alice's second move do not belong to $S$.
* The red graph on the nonanchors contains no seven-clique.

Pad the board with isolated vertices to 56 for an upper bound. Let $d$ be the sum of red degrees at the anchors, $y$ the red degree at 0, and $q$ the number of red edges among the 54 nonanchors. Then $1\le y\le d$ and $\ell\le q\le t+11-d$. If $q\ge24$ then $t\ge14$ and the number $h$ of nonisolated vertices in the nonanchor red graph satisfies

```math
 h\ge 2q-38.
```

Indeed if $d\ge2$ then $2q-38\le 2t-20$. When $d=1$, Alice's second move supplies two more vertices outside $S$.

## 4. Component bounds

For a red graph $G$, let $F_G$ be the polynomial whose coefficient of degree $j$ is the sum of $3^r$ over all $j$-sets, ignoring blue exclusions. Retain degrees 0 through 7. These polynomials multiply over components. We use the shifts of [the six-clique proof](extension.md) within each connected component. Each shift increases or preserves all coefficients, retains the component's order and edge count, and leads after iteration to a shifted graph described by a strictly decreasing partition. The functions `parts` and `value` in [six.py](six.py) enumerate these partitions and compute coefficients.

We also use marked vertices, counting one mark like an additional red edge in each set containing that vertex. With unrestricted shifts the maximum at fixed numbers of vertices, edges and marks is attained by a shifted graph with marks on an initial segment. For connected graphs we can impose that the first row reaches all other vertices. Indeed shift the marks together with the edges, including when only a mark moves, restricting to pairs at distance one or two. The same convexity argument works, since the preferred set in each paired comparison ends with at least the larger of the two old edge counts and at least the larger of the two old mark counts. The combined sum across both sets is preserved. The sum of endpoint and mark labels decreases at every nontrivial shift. At stability the least vertex is universal by the same shortest-path argument, so all pairs qualify and the marks form an initial segment.

There are five exceptional pairs of order and edge count. Deal with them **on the original component, before shifting**. We need no assertion that a shift preserves the absence of a red seven-clique.

* $(7,21)$ is impossible.
* For $(8,22)$ and $(8,23)$ enumerate all choices of six or five missing edges. The missing edges cannot all be incident to a single vertex, since the other seven vertices would form a clique. Order the vertices by decreasing degree in the missing graph to reduce the enumeration. Take the maximum separately for every coefficient.
* For $(9,23)$ and $(10,24)$ write $a,b$ for the component order and edge count. Delete a vertex of minimum degree $m$, with $1\le m\le\lfloor 2b/a\rfloor$. The remaining graph on $a-1$ vertices has $b-m$ edges and no seven-clique. It has no isolates if $m\ge2$, and is connected if $m\ge3$. In the latter case its minimum degree is at least two, so each component has at least three vertices. A disconnected graph of this kind on eight or nine vertices has at most $\binom32+\binom52=13$ or $\binom32+\binom62=18$ edges respectively, below $b-m$ in each case.

For the last two pairs, bound the sets avoiding the deleted vertex using the component calculation recursively with the smaller edge count. For sets containing that vertex, mark its $m$ neighbors and use the shifted bound for sets of one smaller size, requiring a universal first vertex when $m\ge3$. Add the two bounds and maximize at each degree over the indicated range of $m$.

More explicitly, `coefficients(q)` in [seven.py](seven.py) stores a polynomial upper bound for each support size $h$ on deleting all isolates. Start at $q=h=0$ with polynomial 1. For each possible component with $b$ edges and $a$ vertices, multiply its polynomial bound by each entry for $q-b$ edges, adding $a$ to its support size. Take the maximum separately at each resulting support size and degree. All coefficients are nonnegative, so separate maxima are valid upper bounds. The recursion decreases the edge count, including when evaluating the exceptional components. Restore the isolates with $(1+x)^{54-h}$, take the coefficient of degree seven, and maximize over allowed $h$. Call this bound $U(q)$.

## 5. The anchors and the final check

Let $T(v,e,z)$ be the shifted bound for six-sets on $v$ vertices with $e$ edges and $z$ marks. A live set meeting 0 avoids 1 and $S$. A live set meeting 1 also avoids 2. In either case at most $q-\ell$ red edges among the remaining nonanchors can contribute. Additional edges or marks can only increase the bound. Therefore

```math
 P\le U(q)+T(54-t,q-\ell,y)+T(53-t,q-\ell,d-y).
```

The function `weight_bound` checks all values of $d,q,y$ in the given ranges.

| Recruits | Upper bound |
| ---: | ---: |
| 9 | 7,126,969,968 |
| 10 | 7,807,917,738 |
| 11 | 7,974,572,476 |
| 12 | 8,454,634,970 |
| 13 | 9,688,462,296 |
| 14 | 10,007,867,377 |
| 15 | 10,002,133,540 |
| 16 | 10,043,050,695 |

All entries are strictly below $3^{21}=10,460,353,203$. Bob now takes a free edge of greatest load twice per turn, recomputing each time. The load is the sum of the weights of live seven-sets containing the edge. Blue choices only decrease loads, so Alice's next move adds at most the total just removed. A short last blue turn leaves no free edge. A red seven-clique would contribute $3^{21}$, giving the required strict win.

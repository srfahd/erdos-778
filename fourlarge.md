# A large exterior maximum when adding four vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use red minus blue scores in the [maximum-degree game](degree.md), and let $F$ denote maximum plus minimum. A core has $m$ vertices, and the other four are exterior vertices. The exterior edges are those not entirely in the core. Call the four edges from any core vertex to the exterior its row.

**Theorem.** Fix integers $t\ge4$ and $m\ge34+3t$. On $K_{m+4}$ consider the following plan.

* After any blue move choose a core containing exactly one played blue edge and no played red edge. This permits retaining an earlier blue move as the opening.
* On the free exterior edges, with Alice next, guarantee that the final contribution in every row is nonpositive except possibly one row where it may reach two. The exception need not be named in advance.

All contributions include moves before commitment. Alice can prevent the choice of core or, against any strategy respecting the row bound, force **both** $F>0$ on the four exterior vertices and an exterior maximum greater than $t$.

**Corollary.** For $m\ge192$ Alice wins the full game against any policy under which Bob announces after a blue move a core containing at least one blue edge and no red edge and guarantees this row bound. Bob need not respond to exterior moves in the exterior. His subsequent play and the number of core moves before commitment are unrestricted. No hypothesis on the winner on $m$ vertices is needed.

This strengthens the [exterior comparison obstruction](fourmax.md) at large orders. The row condition is sufficient to preserve the comparison on any core won strictly by Blue, because one increase of two raises $F$ by at most two.

## Exhaust the six internal edges

Alice plays a matching of up to five edges. At least $m-4$ vertices still avoid her first four edges, so a free edge is always available. Five matched edges would prevent the choice of core.

Suppose Bob commits after $s\le4$ rounds. There are $s$ red and $s-1$ blue exterior edges. From now on at every Alice turn the sum of the **positive** row contributions is at most two. Indeed Alice can play in any unfinished positive row as long as one exists. Her move increases this sum by one, and any reply decreases it by at most one. A sum already exceeding two would therefore defeat the row condition.

Alice first takes edges internal to the four exterior vertices until all six are played. Every red move has a blue reply, since many rows are untouched. Write $h$ for the final number of red internal edges. Write $j\le4$ for the number of red crossings, all from the opening. The total number of blue exterior moves is $B=j+h-1$, so there are
```math
b=B-(6-h)=j+2h-7\le9
```
blue crossings. The sum of row contributions $j-b$ is odd and at most two. Hence $h\ge3$. At this Alice turn write $d_i$ for the exterior scores. We have
```math
T=\sum_i d_i=2h-5,\qquad d_i\ge h-3-B=-j-2\ge -6.
```
Indeed at most three internal red edges miss any vertex. The total $T\ge1$ stays the same after each further full round since only crossings remain.

## Playing out fresh rows

Suppose at an Alice turn with $T=2h-5$ that every $d_i\ge -M$, where $M\ge6$. We show that Alice needs at most $M+t+1$ fresh rows if Bob always answers in the row she plays. All partial rows can wait. At any time after whole rows have been played, there is an odd number of free crossings.

For each exterior pair $i,j$ let $L_{ij}$ be zero or one according as the number of free crossings at $i$ or $j$ is even or odd. Set
```math
G_{ij}=d_i+d_j+L_{ij}.
```
Each $G_{ij}$ is even by the parity of the completed pair sum. For complementary pairs $G_{ij}+G_{kl}=T+1\ge2$. Call a pair positive if $G_{ij}>0$. If three positive pairs share an endpoint, they form a positive star. Otherwise the positives form exactly a triangle. Indeed choose a positive from each of the three complementary classes. These three edges intersect pairwise and any further edge added to a triangle gives a star.

Suppose there is a triangle and let $x$ be the remaining vertex. Alice opens a fresh row at $x$. After Bob's reply she can choose between the other two endpoints, say she chooses $i$. Once Bob takes the last edge of the row each $L_{ij}$ is unchanged. This increases $G_{xi}$ by two and decreases its complement by two, leaving all other entries unchanged. Repeat until a pair at $x$ becomes positive. This gives a star centered at its other endpoint, since the two other entries at $x$ are still nonpositive. Initially
```math
\sum_{i\ne x}G_{xi}\ge -2M+T+1=-2M+2h-4.
```
Here the three $L_{xi}$ have odd sum since each free crossing is counted once or three times. Thus at most $M+3-h$ fresh rows suffice.

With a positive star, its center $z$ satisfies $6\le\sum_{i\ne z}G_{zi}\le2d_z+T+3$, so $d_z\ge4-h$. Alice opens each subsequent fresh row at $z$. Its score increases by one per row and none of the three positive entries decreases. While at least two of these entries are two, Bob can block at most one, so Alice raises one to four. After at most $t+h-2\ge2$ more rows we have $d_z\ge t+2$ with at most one entry as small as two. This proves the claimed total of $M+t+1$ rows.

Stop opening rows **as soon as both conditions hold**. Pair all remaining free crossings by exterior endpoint, leaving one or three singletons. Alice takes one singleton first, pairing the other two if present. She answers all subsequent moves by the mate. Thus the center loses at most one. For each exterior pair the contribution is at least $L_{ij}-2$. With three singletons, if exactly one of them meets the possible weak star edge with $G_{ij}=2$, Alice takes that one first. In all other cases her choice is arbitrary. Indeed when zero or two singletons meet that pair the contribution is at least zero, and taking its sole singleton gives one. Thus the center finishes above $t$ with positive sum with every other vertex. This gives $F>0$.

## If Bob leaves the row

Whenever a row is positive on Alice's turn she can play it out. It has at most three free edges and must finish at two. From then on no other row may be positive on Alice's turn, so Bob is forced to answer in each fresh row played as above.

If some row is already positive just after the six internal edges are exhausted, at most $b+2\le11$ rows have been touched, since every touched row without blue is positive. Alice plays out the positive row in at most three rounds. This affects at most three more rows and decreases any exterior score by at most three. Apply the fresh-row argument with $M=9$. There are enough rows since $11+3+9+t+1=t+24\le m$.

Otherwise at most $b\le9$ rows have been touched. Start the fresh-row argument with $M=6$. If Bob always stays in the row, the result follows. At his first departure, suppose $r$ fresh rows of this argument have already been completed. Then $r\le t+6$. The row in progress is positive, whether Bob left on the first or the second reply. Alice plays it out, forcing a completed contribution of two. This exceptional row takes at most three full rounds in all, since the four edges must include one blue. Besides this row at most two other rows have been touched by these replies. Every exterior score is still at least $-6-r-3$ because each prior completed fresh row changed each score by just one. Now restart with $M=9+r$. No further departure is possible. There are enough rows because
```math
9+r+3+(9+r)+t+1\le34+3t.
```
This proves the theorem.

## Winning the full game under the stated policy

Alice uses the same matching opening. Take $t=\lfloor (m-34)/3\rfloor$. If Bob commits with $c\ge1$ blue edges in the core, add $c-1$ fictitious blue exterior edges to the simulation before applying the theorem, retaining just one core opening. Alice follows the exterior strategy in this simulation. Whenever Bob plays a core edge, make a spare simulated blue move in the exterior. If he plays a real exterior edge already taken in blue in the simulation, again take a free simulated exterior edge. All simulated red choices are free in reality.

When the simulated exterior fills, Alice continues to play exterior edges until the real exterior is full. Every real blue exterior edge is blue in the simulation, so all actual exterior scores and row contributions are at least the simulated ones. Thus if Bob respects the row bound in reality, the simulated play has to respect it too, and both strict exterior inequalities hold in reality.

Alice has still played no core edge. Before her first move there, Bob has at most eight core edges. Indeed their number equals the excess of red over blue exterior moves at that point, since both players have made equally many moves. This excess is at most two on the crossings by the row bound and at most six internally. In particular core moves remain.

To bound the maximum blue-minus-red score there, give each core vertex with $u$ blue and $v$ red incidences inside the core the weight
```math
W=(6/5)^u(4/5)^v.
```
Alice takes a free core edge maximizing the sum of endpoint weights. This decreases total weight by one fifth of that sum. The next blue move, if any, increases the total by at most as much, since no weight increased on Alice's turn. At her first core turn at most sixteen vertices have blue incidences and each has weight at most $(6/5)^8$. The total weight at the end is thus at most
```math
m+16(6/5)^8\le m(6/5)^2
```
for $m\ge192$. At each vertex
```math
(24/25)^{m-1}(3/2)^{u-v}=W^2\le m^2(6/5)^4.
```
For $m\ge192$ this gives $u-v<(m-48)/3\le t-4$. Indeed at $m=192$ we have
```math
(24/25)^{191}(3/2)^{48}>192^2(6/5)^4.
```
Increasing $m$ by one with exponent $(m-48)/3$ in place of 48 increases the ratio, since $(24/25)^3(3/2)(192/193)^6>1$.

The four crossings at a core vertex can add at most four to its blue-minus-red score. Hence every core score in red-minus-blue convention is at least $-t$. The exterior maximum exceeds $t$ and has positive sum with every exterior score. Its sum with every core score is positive too, proving a strict red victory.

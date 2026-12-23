# Adding four vertices with a late choice of core

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use red minus blue scores in the [maximum-degree game](degree.md), and let $F$ denote maximum plus minimum. A core has $m$ vertices, and the other four are exterior vertices. The exterior edges are those not entirely in the core. Call the four edges from any core vertex to the exterior its row.

**Theorem.** Fix integers $t\ge4$ and $m\ge t+30$. On $K_{m+4}$ consider the following plan.

* After any blue move choose a core containing exactly one played blue edge and no played red edge. This permits retaining an earlier blue move as the opening.
* On the free exterior edges, with Alice next, guarantee that the final contribution in every row is nonpositive except possibly one row where it may reach two. The exception need not be named in advance.

All contributions include moves before commitment. Alice can prevent the choice of core or, against any strategy respecting the row bound, force **both** $F>0$ on the four exterior vertices and an exterior maximum greater than $t$.

**Corollary.** For $m\ge60$ Alice wins the full game against any policy under which Bob announces after a blue move a core with more blue than red edges and at most
```math
r=\lfloor m/2\rfloor-\lceil \sqrt m/2\rceil-22
```
red edges, and guarantees the same row bound. Bob need not respond to exterior moves in the exterior. No hypothesis on the winner on $m$ vertices is needed.

This strengthens the [exterior comparison obstruction](fourmax.md) at large orders. The row condition is sufficient to preserve the comparison on any core won strictly by Blue, because one increase of two raises $F$ by at most two.

## Exhaust the six internal edges

Alice plays a matching of up to five edges. At least $m-4$ vertices still avoid her first four edges, so a free edge is always available. Five matched edges would prevent the choice of core.

Suppose Bob commits after $s\le4$ rounds. There are $s$ red and $s-1$ blue exterior edges. From now on at every Alice turn the sum of the **positive** row contributions is at most two. Indeed Alice can play in any unfinished positive row as long as one exists. Her move increases this sum by one, and any reply decreases it by at most one. A sum already exceeding two would therefore defeat the row condition.

Alice first takes edges internal to the four exterior vertices until all six are played. Every red move has a blue reply, since many rows are untouched. Write $h$ for the final number of red internal edges. Write $j\le4$ for the number of red crossings, all from the opening. The total number of blue exterior moves is $B=j+h-1$, so there are
```math
b=B-(6-h)=j+2h-7\le2h-3\le9
```
blue crossings. The sum of row contributions $j-b$ is odd and at most two. Hence $h\ge3$. At this Alice turn write $d_i$ for the exterior scores. We have
```math
T=\sum_i d_i=2h-5,\qquad d_i\ge h-3-B=-j-2\ge -6.
```
Indeed at most three internal red edges miss any vertex. The total $T\ge1$ stays the same after each further full round since only crossings remain.

## Playing out fresh rows

Suppose at an Alice turn with $T=2h-5$ that every $d_i\ge -M$, where $M\ge6$. We show that Alice needs at most $M+t+1$ fresh rows if Bob always answers in the row she plays. All partial rows can wait. At each Alice turn there is an odd number of free crossings.

For each exterior pair $i,j$ set $G_{ij}$ to the least even integer at least $d_i+d_j$. Since every completed pair sum is even, $G_{ij}$ equals $d_i+d_j$ plus the parity of the number of free crossings at $i$ or $j$. For complementary pairs $G_{ij}+G_{kl}=T+1\ge2$. Call a pair positive if $G_{ij}>0$. If three positive pairs share an endpoint they form a positive star. Otherwise the positives form exactly a triangle. Indeed choose a positive from each of the three complementary classes. These three edges intersect pairwise and any further edge added to a triangle gives a star.

Suppose there is a triangle and let $x$ be the remaining vertex. Alice opens a fresh row at $x$. After Bob's reply she can choose between the other two endpoints, say she chooses $i$. Once Bob takes the last edge of the row $G_{xi}$ has increased by two and its complement decreased by two, with all other entries unchanged. Repeat until a pair at $x$ becomes positive. This gives a star centered at its other endpoint, since the two other entries at $x$ are still nonpositive. Initially
```math
\sum_{i\ne x}G_{xi}\ge -2M+T+1=-2M+2h-4
```
by rounding up the odd sum $2d_x+T$. Thus at most $M+3-h$ fresh rows suffice.

With a positive star, its center $z$ satisfies $6\le\sum_{i\ne z}G_{zi}\le2d_z+T+3$, so $d_z\ge4-h$. Alice opens each subsequent fresh row at $z$. Its score increases by one per row and none of the three positive entries decreases. While at least two of these entries are two, Bob can block at most one, so she raises one to four. After at most two rows at most one entry is still two. We call such a positive star ready. After at most $t+h-2\ge2$ rows in total from the first positive star, the star is ready with $d_z\ge t+2$. This proves the claimed total of $M+t+1$ rows.

At any Alice turn with a ready star and $d_z\ge t+2$, she can finish **regardless of the remaining row structure**. Pair all remaining free crossings by exterior endpoint, leaving one or three singletons. Alice takes one singleton first, pairing the other two if present. She answers all subsequent moves by the mate. Thus the center loses at most one. For each exterior pair its final sum is at least $G_{ij}-2$. With three singletons, if exactly one of them meets the possible weak star edge with $G_{ij}=2$, Alice takes that one first. In all other cases her choice is arbitrary. Indeed when zero or two singletons meet that pair the contribution is at least zero, and taking its sole singleton gives one. Thus the center finishes above $t$ with positive sum with every other vertex. This gives $F>0$.

## If Bob leaves the row

Whenever a row is positive on Alice's turn she can play it out. It has at most three free edges and must finish at two. From then on no other row may be positive on Alice's turn, so Bob is forced to answer in each fresh row played as above.

If some row is already positive just after the six internal edges are exhausted, at most $b+2\le11$ rows have been touched, since every touched row without blue is positive. Alice plays out the positive row in at most three rounds. This affects at most three more rows and decreases any exterior score by at most three. Apply the fresh-row argument with $M=9$. There are enough rows since $11+3+9+t+1=t+24\le m$.

Otherwise at most $b\le2h-3$ rows have been touched. Start the fresh-row argument with $M=6$, but **stop playing out whole rows as soon as the star is ready**. This uses at most $9-h+2=11-h$ rows.

If Bob leaves a row during this step, let $q\le10-h$ be the number of fresh rows already completed. The current row is positive, whether Bob left on the first or the second reply. Alice plays it out, forcing a completed contribution of two. This exceptional row takes at most three full rounds in all, since the four edges must include one blue. Besides this row at most two other rows have been touched by these replies. Each prior completed fresh row changed each score by just one. Now restart with $M=9+q$. No further departure is possible. There are enough rows since
```math
2h-3+q+3+(9+q)+t+1\le t+30\le m.
```

## Keeping the star

Suppose the star is ready and Bob has yet to leave a row. Until $d_z\ge t+2$, Alice opens a new fresh row at $z$ on **every turn**, leaving incomplete rows for the end. Each answer in the same row raises $d_z$ by one over the round and preserves or increases each of the three pair sums at $z$. Thus the star stays ready. This needs at most $t+h-2$ rows if every reply stays in the row.

At a first departure the row becomes positive. Alice next takes the edge of that row at the other endpoint of the weak star edge, choosing any other endpoint if none is weak. She plays out this row as before. She gets three distinct endpoints including those of the chosen star edge. One blue move was in the row, missing both chosen endpoints, and two were outside it. Thus the chosen pair sum has not decreased and each other star sum has lost at most two. The same holds for the rounded sums. The star stays positive and $d_z$ loses at most one.

All further fresh rows can now be played out with forced replies. At most two are needed to make the star ready again. If $k$ new rows got a reply in the row before the departure, then $k\le t+h-3$ and $d_z\ge4-h+k-1$ after the departure. Thus $t+h-1-k\ge2$ further rows suffice for both requirements. Including the exceptional row and up to two others touched by blue replies, this step uses at most $k+3+t+h-1-k=t+h+2$ fresh rows. Altogether
```math
2h-3+(11-h)+(t+h+2)\le t+22\le m.
```
This proves the theorem.

## Winning the full game under the stated policy

Take $t=m-30$. Alice continues her opening matching for up to $r+5$ moves. Even after $r+4$ rounds there are at least $m+4-2(r+4)\ge\sqrt m+40$ vertices missed by red and fewer than $m/2$ blue edges. Thus another edge of the matching is available. After $r+5$ matched edges commitment would be impossible since at most four can meet the exterior.

Suppose Bob commits with $a\le r$ red and $c>a$ blue moves inside the core. The $s$ red exterior edges form a matching of size at most four. The number of blue exterior edges is $s-(c-a)$. Add $c-a-1$ fictitious blue exterior edges, so that the exterior proof applies with $s$ red and $s-1$ blue edges. That proof only uses the matching and these counts.

Alice follows the exterior strategy in this simulation. Whenever Bob plays a core edge, make a spare simulated blue move in the exterior. If he plays a real exterior edge already taken in blue in the simulation, again take a free simulated exterior edge. All simulated red choices are free in reality.

When the simulated exterior fills, Alice continues to play exterior edges until the real exterior is full. Every real blue exterior edge is blue in the simulation, so all actual exterior scores and row contributions are at least the simulated ones. Thus if Bob respects the row bound in reality, the simulated play has to respect it too, and both strict exterior inequalities hold in reality.

Before Alice's next core move, Bob has at most $a+8$ core edges. Indeed his excess over Alice there equals the excess of red over blue exterior moves at that point, since both players have made equally many moves. This excess is at most two on the crossings by the row bound and at most six internally. In particular core moves remain.

To bound the maximum blue-minus-red score there, give each core vertex with $u$ blue and $v$ red incidences inside the core the weight
```math
W=(3/2)^u(1/2)^v.
```
Alice takes a free core edge maximizing the sum of endpoint weights. This decreases total weight by half that sum. The next blue move, if any, increases the total by at most as much, since no weight increased on Alice's turn.

At the start of this strategy and hence at the end the total weight is at most
```math
m+2((3/2)^{a+8}-1)\le m+2(3/2)^{m/2-18}.
```
Indeed, discarding the initial red moves only increases weights, and blue edge number $i$ then increases total weight by at most $(3/2)^{i-1}$. Also $a\le r\le m/2-26$.

At each vertex
```math
(3/4)^{m-1}3^{u-v}=W^2\le \left(m+2(3/2)^{m/2-18}\right)^2
< (3/4)^{m-1}3^{m-34}.
```
The strict inequality holds by direct substitution for $m=60$. On increasing $m$ by one, the middle expression grows by a factor at most $3/2$, since $61/60<\sqrt{3/2}$. The factor on the right is $9/4$. Thus $u-v<m-34=t-4$.

The four crossings at a core vertex can add at most four to its blue-minus-red score. Hence every core score in red-minus-blue convention is at least $-t$. The exterior maximum exceeds $t$ and has positive sum with every exterior score. Its sum with every core score is positive too, proving a strict red victory.

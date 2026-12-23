# Allowing a positive exterior sum when adding four vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider the [maximum-degree game](degree.md) on $K_{m+4}$. Use red minus blue scores and write $F$ for the sum of maximum and minimum. Suppose Bob has a strict first-player win on $K_m$, for instance by reversing the colors of such a win for Alice. This gives $F\le -2$ on the core before including exterior contributions. Increasing one score by two increases $F$ by at most two, by the [two-coordinate formula](starinterrupt.md#signed-symmetry-and-terminal-exchanges). Thus one core vertex can receive up to two, even with its identity decided during play, if all others receive at most zero. To win on the full board it would suffice to guarantee $F\le0$ on the four exterior vertices. This allows them to have positive total score.

**Proposition.** For $m\ge18$ Alice can prevent the following plan.

* After any blue move choose a core of order $m$ containing exactly one played blue edge and no played red edge. The opening blue edge of the core may already have been played earlier.
* On the free exterior edges with Alice next, guarantee both $F\le0$ on the four exterior vertices and at most one core vertex gaining two from outside, with all others gaining at most zero. No core vertex may gain more than two.

The exterior edges are all those not entirely inside the core. Call the four edges from any core vertex its row. All bounds include the opening. The exterior strategy may be adaptive.

This complements the [four-vertex obstruction](four.md), which requires nonpositive exterior sum but allows arbitrary row contributions subject to winning on the core. Here we put an explicit bound on the rows and need no hypothesis on the winner on $m$ vertices.

## Opening and a completed row

Alice plays a matching of up to five edges. At least $m-4$ vertices still avoid her first four edges, so a free edge is always available. Five matched edges would prevent the choice of core.

Suppose Bob commits after $s\le4$ rounds. Let $\ell$ count red edges internal to the exterior and $k$ count blue crossings. Then $s+\ell\le4$ and $k\le s-1$. The sum of the row contributions is $q=s-\ell-k$.

For $q\le0$ Alice can force $F>0$ on the exterior alone. We give the short finite verification below and [explicit pairings](fourmaxshort.md) as a second check.

For $q\ge1$ some row has one red edge and no blue. Alice takes two more edges in this row in the next two rounds. Bob must use exactly one of his two replies there. Indeed only three edges were free there and if he uses neither Alice can take the fourth red edge. The completed row therefore gives two. From now on, at every Alice turn, every other row must have nonpositive current contribution. Otherwise Alice keeps taking edges in that row until it is full, preserving a positive score.

Alice now takes an internal exterior edge whenever possible until none remain. Let $a$ be her number of such moves. Each has a blue reply, since many rows are untouched. We have $a\le6$. After these replies, still with Alice next, the number of blue exterior moves is $B=s+1+a$. Of the six internal exterior edges, $\ell+a$ are red, so the number of blue crossings is
```math
b=B-(6-\ell-a)=s-5+\ell+2a.
```
Every occupied row has a blue edge. Thus at least $m-b$ rows are fresh. In each fresh row that Alice opens and plays out, **both blue replies must be in that row**. On the first move a reply elsewhere would leave it positive. Once they have one edge each, the same applies to the second move.

## Forcing a positive star

Write $d_i$ for the current exterior scores, including the opening. The current row sum $q'$ is at most two by the completed row and the bounds on the others. It is odd since there have been an odd number of exterior moves and six of them are internal. Thus $q'\le1$. The exterior total is
```math
T=\sum_i d_i=2-q'=b-s+\ell.
```
Here the current number of red crossings is $s-\ell+2$.

Keep the remaining crossing edges of the already occupied rows for the end and call them the remainder. Their count is odd. For each pair $i,j$ of exterior vertices, let $L_{ij}$ be zero or one according as the number of remainder edges at $i$ or $j$ is even or odd. Set
```math
G_{ij}=d_i+d_j+L_{ij}.
```
These quantities are even, since every completed pair sum is even and each fresh row has two incidences at the pair. For complementary pairs
```math
G_{ij}+G_{kl}=T+1\ge2.
```
These facts persist after playing out any fresh row.

Call a pair positive if $G_{ij}>0$. If three positive pairs share an endpoint they form a positive star. Otherwise the positives form exactly a triangle. Indeed choose a positive from each of the three complementary classes. These three edges intersect pairwise, so without a star they form a triangle. Any additional positive edge would give a star.

Suppose there is a triangle and let $x$ be the fourth vertex. In each fresh row Alice takes the edge to $x$ first. After Bob's reply she can choose between the other two endpoints, say she chooses $i$. This increases $G_{xi}$ by two and decreases its complement by two, leaving all other entries unchanged. Stop as soon as one of the three pairs at $x$ becomes positive. This gives a star centered at its other endpoint, since the two other entries at $x$ are still nonpositive.

To bound the cost put $w=\max(0,\ell+a-3)$. Each exterior vertex has at least $w$ red incidences among the internal edges since just three internal edges miss it. Therefore initially $d_x\ge -B+w$. At least one of the three $L_{xi}$ is one, by oddness of the remainder. Thus
```math
\sum_{i\ne x}G_{xi}\ge -2B+2w+T+1=-2s-6+2\ell+2w.
```
Each row raises this sum by two. At most $s+4-\ell-w$ fresh rows suffice.

Once there is a positive star, Alice uses up to two more rows, always opening at its center. While at least two of its three entries are two, Bob can block at most one of them, so she raises one to four. Thus all three entries stay positive with at most one as small as two. Further fresh rows can be exhausted by continuing to open at the center, never decreasing any of these entries. There are enough rows since
```math
b+s+4-\ell-w+2=2s+1+2a-w\le18\le m,
```
using $s\le4$, $a\le6$ and $w\ge a-3$.

## Remainder

Group the remaining crossing edges by exterior endpoint. Pair identical types, leaving either one or three singletons. Alice takes one singleton first, pairing the other two if present. She answers all subsequent moves by the mate. For any exterior pair the contribution is at least $L_{ij}-2$. With one singleton it is exactly $L_{ij}$. With three singletons, if exactly one of them meets the possible weak star edge with $G_{ij}=2$, Alice takes that one first. In all other cases her choice is arbitrary. Indeed when zero or two singletons meet that pair the contribution is at least zero, and taking its sole singleton gives one. Thus all three final pair sums on the star are positive. The center has positive sum with every other vertex, which gives $F>0$.

## Small check for nonpositive row sum

Here only exterior scores matter. Partition the free crossings into pairs at a common exterior endpoint, leaving one singleton at each vertex with an odd number of free crossings. While playing the reduced game Alice answers a blue move in a deleted pair with the other edge, keeping all scores unchanged over those two moves. The reduced game has odd length, so Alice also has the last move there and can keep splitting deleted pairs until the full exterior is exhausted.

Run `python3 -B fourmax.py`. The [check](fourmax.py) chooses internal reds forming a matching, distinct remaining exterior endpoints of red crossings, internal blues avoiding red and an ordered list of $k$ blue crossing endpoints, repetitions allowed. These choices include every opening. Only the parity of $m$ affects the residual crossings. The five triples $(s,\ell,k)$ are
```math
(1,1,0),\ (2,1,1),\ (2,2,0),\ (2,2,1),\ (3,1,2).
```
For each parity there are 174 descriptions and seven reduced positions up to relabeling the exterior. Each has at most nine moves. At a red turn at least one winning child suffices, at a blue turn all children must win, and a terminal red win means $F>0$. All fourteen tests pass.

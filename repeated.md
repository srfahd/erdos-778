# A family of openings with repeated endpoints

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778) let $D$ denote red degree minus blue degree. Alice wins if the maximum plus minimum is positive. We examine a way of trying to avoid the [marked game](strategy15.md) by repeatedly setting aside pairs of vertices.

After $r$ rounds on $K_{m+2r}$ suppose the red edges are $x a_i$ and the blue edges $a_i b_i$ for $1\le i\le r$. All $2r+1$ named vertices are distinct, and $P_i$ denotes the pair $a_i,b_i$. The core consists of the $m$ other vertices after removing the pairs, including $x$. Suppose Bob guarantees at least one blue edge among $a_i y,b_i y$ for each $i$ and each core vertex $y\ne x$, and at least half the edges between different pairs are blue in total. Both requirements must hold against all continuations by Alice.

**Theorem.** Alice beats every strategy with these guarantees in either of the following ranges.

* $m\ge 5$ and $r\ge 2\lfloor m/4\rfloor+3$.
* $m=9$ and $r\ge3$, in particular $K_{15}$.

## Playing between the pairs

The four edges between $P_i$ and $P_j$ are a cell. Assign each cell to one of its two pairs so that each pair has at most $\lceil(r-1)/2\rceil$ unassigned to it among the cells involving it. This is obtained by orienting the complete graph on the $r$ indices as a balanced tournament, directing the edges cyclically along the shorter distance and deciding diametrical ties arbitrarily. In each cell pair the two edges meeting one vertex of its owner, and pair the two edges meeting the other vertex.

Alice plays only between the pairs until all these edges are colored. Bob must likewise play there, since at a first departure Alice could take a strict majority by continuing there. Indeed if Bob first leaves after she has taken $j$ of these $N$ edges, she can take at least $j+\lceil(N-2j+1)/2\rceil=N/2+1$ of them in all. Alice can force one edge of each color in every prescribed move pair. She opens any move pair. If Bob opens another, she takes its mate. If he closes the outstanding pair, she opens another if any moves remain. Consequently each cell splits two and two. Every vertex of its owner has signed adjustment zero from this cell. Each vertex of the other pair receives an adjustment of absolute value at most two.

## Crossing to the core

Write $l=m-1$ and let $\epsilon$ be the parity of $l$, with values zero and one. Each $a_i$ now has an even signed score of absolute value at most $2\lceil(r-1)/2\rceil\le r$. Alice next opens every row $a_i y,b_i y$ with $y\ne x$. Bob must take the mate each time, since otherwise Alice can take both. For each $i$ Alice chooses the $l$ splits to move the score of $a_i$ as close as possible to $-\epsilon$. She can add any integer in $[-l,l]$ of parity $\epsilon$, so
```math
 |D(a_i)+\epsilon|\le\max(0,r+\epsilon-l).
```
At this point the scores at $a_i,b_i$ sum to minus one. The remaining edge $b_i x$ can lower this sum by at most one. Writing $D(a_i)=-\epsilon+u$ gives $D(b_i)\ge-2+\epsilon-u$. Every final exterior score is therefore at least
```math
 -\max(2-\epsilon,r+2-l).
```

## Remaining edges

The core is untouched. Its only nonzero adjustment is $r$ at $x$. If $r$ is odd Alice takes one pending $b_i x$ and pairs the rest. If $r$ is even she pairs them all. She plays as second player on these move pairs and on the core, responding where Bob moves. If she needs a pass, including the initial pass for even $r$, she takes any spare real edge but leaves it free in the simulation. If a simulated reply is already red she again takes a spare. At the end complete the simulation hypothetically. Every simulated red edge is red in real play, and any extra real red edges only help. Thus at $x$ the total crossing adjustment is at least $r+[r\text{ odd}]$.

For the first range pair $2\lfloor l/2\rfloor$ of the core edges at $x$. On the other $l$ vertices orient the complete graph as a balanced tournament. At each vertex reserve $h=\lfloor(m-2)/4\rfloor$ pairs of outgoing edges, possible since its outdegree is at least $\lfloor(l-1)/2\rfloor$. Alice takes the mate of Bob's choice in each reserved pair and may pass on uncovered edges. Hence
```math
 D(x)\ge r+[r\text{ odd}]-\epsilon,\qquad D(y)\ge -l+2h\quad (y\ne x\text{ in the core}).
```
As $l-2h+\epsilon=2\lfloor m/4\rfloor+2$, the score at $x$ exceeds $l-2h$. It also exceeds $\max(2-\epsilon,r+2-l)$ since $l\ge4$ and $r\ge5$. Thus Alice wins strictly.

For $m=9$ instead use the core strategy verified by `star_cases.cpp c` and independently by `audit_cases.cpp c`, with the colors reversed, guaranteeing four red incidences at $x$ and three at each other vertex. The core scores outside $x$ are at least minus two. At $x$ the score is at least $r+[r\text{ odd}]>\max(2,r-6)$ for $r\ge3$. Again Alice wins strictly.

In particular for $m=9,r=3$, Alice forces a maximum red degree at least nine and a minimum red degree at least six. Bob's maximum degree is at most eight.

Run the two [checks](strategy15.md#5-reproduction-and-checks) to verify the nine-vertex demands. This obstruction does not rule out other ways of playing the exterior.

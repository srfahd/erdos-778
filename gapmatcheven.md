# Why a matching alone stops working for an even number of pairs

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [odd transfer plan](gapmatching.md) with $h\ge2$
even and $m\ge2h+4$ odd. Bob can reach the same commitments
with bound three against **any matching** as long as Alice
keeps her reds disjoint until commitment. After commitment
the guarantees hold against arbitrary play on the outside
board.

Treat red moves as ordinary except for the following
interruptions. On the first two ordinary reds $x_i A_i$,
$i=1,2$, take $x_i y_i$ with $y_i$ fresh. This creates
the pair $`X_i=\{x_i,y_i\}`$. A red meeting one of the
already created $y_i$ is an interruption. If it is $y_i t$
with $t$ fresh answer $x_i t$. If it is $y_1 y_2$, answer
$x_1 y_2$. These possibilities are exhaustive. The only
vertices touched but still unused by red are the unclaimed
$y_i$, as the subsequent rules show. There are at most two
interruptions.

On the third ordinary red take $A_1 A_2$ in blue, the core
opening. Use the ordinary reds numbered three through $h$
in consecutive pairs. When the second of such a pair arrives,
say with the two edges $ab,cd$, take $ac$. On the next
ordinary red take $bd$, completing a four-vertex component.
Thus each such component has two red edges and two blue
crossings. The components do not interact. The $(h+1)$-st
ordinary red supplies the final edge $vB$, and Bob commits
on this round. For $h=2$ this is the third ordinary red and
there are no four-vertex components. The two calls for a
fresh vertex come within the first three rounds, when the
board has more than enough vertices.

Use the $X_i$, the red pairs in each four-vertex component,
and $v$ as exterior vertices. Each $X_i$ has score sum
$-1$, every other pair has sum zero, and $v$ scores one.
In particular $y_1 y_2$ followed by $x_1 y_2$ adds zero to
both pair sums and leaves two edges between them free.
The only core edge played is the blue $A_1 A_2$.
The rows at $A_1,A_2,B$ score one and the others zero.

For $i=1,2$ split $A_i y_i$ with $A_i v$. This costs at
most one at $X_i$ and at most two in all at $v$. All other
free links from a core vertex to an exterior pair come in
complete pairs, and the remaining $m-3$ links from the core
to $v$ can be split in pairs since $m$ is odd. Each row
finishes at most one. Split the links from $v$ to each pair,
and the remaining edges between any two pairs, whose free
counts are even. This gives the promised strategy.

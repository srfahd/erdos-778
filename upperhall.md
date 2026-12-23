# An upper score test by changing the demands

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence notation](borderhall.md), and assume the two strategy hypotheses there. Write $D$ for the maximum deficiency over all active vertices, including subsets where some original demand is zero.

**Theorem.** If $D\le2$, all initial scores are at most two. If also all scores are at least minus three, no edge joins two vertices of score two.

## Reaching four

Suppose Alice wants a final score at least four at $v$ and a floor of minus four everywhere else. This contradicts strictness. The red incidence targets on the active vertices are
```math
 c_v=b_v+3,\qquad c_i=\max(0,b_i-1)\quad(i\ne v),
```
since the final score at $i$ with $a_i$ red incidences is $2(a_i-b_i-1)$. Isolates already have score zero. Pairing an assignment of twice the remaining targets, when available, suffices.

Suppose $t_v=s_v+2\ge5$. Take an incident edge, preferentially to a neighbor of slack minus two if one exists. There is at most one such vertex since $D\le2$. Consider a subset of the remaining positive targets. Without $v$, a nonempty set lost at least two units of deficiency from lowering the targets, so satisfies Hall. Red moves only decrease deficiencies of the still demanded sets.

On a set consisting of $v$ and a set $X$ of $m$ other vertices, the new deficiency is at most
```math
 d(X)+|N(v)\cap X|-t_v+6-2m-1
 \le d(X)-m.
```
Indeed the red edge lowers deficiency by at least one, or three if its other end lies in $X$. This is sufficient for $m=0$ and $m\ge2$. For $m=1$ the only concern is a vertex of slack minus two. If it is not adjacent to $v$ the missing edge saves one unit in the bound. Otherwise the red opening saves two additional units. This proves Hall's condition, giving the desired contradiction.

## Two adjacent scores of two

Now assume all slacks are at least minus one and let two adjacent vertices have slack four. Alice takes the edge between them. After Bob's reply $h$ at least one of the two vertices, call it $v$, has not been touched by $h$. Alice will take another edge there, possible since $l_v\ge4$. We specify its other end below. Use the targets above with this choice of $v$.

For a nonempty set $X$ of $m$ still demanded vertices missing $v$, the new deficiency is at most $d(X)-2m+1$, allowing for the blue reply. This is nonpositive by $D\le2$ for $m\ge2$ and by $d(X)\le1$ for $m=1$. On adding $v$ the corresponding bound is
```math
 d(X)+m-4+6-2m-2+1=d(X)-m+1,
```
since both red moves met $v$. It suffices for $m\ge3$ by $D\le2$. For $v$ alone omit the blue increment, obtaining zero. For $m=1,2$ a positive bound is at most one. Call a set $X$ dangerous if it has size one or two, $d(X)=m$, every vertex of $X$ is adjacent to $v$ and $h$ meets $X$. All four conditions are necessary for the new deficiency on $X$ together with $v$ to be positive, since the estimate allowed all $m$ adjacencies and the blue increment.

There is at most one dangerous singleton. Two of them would be the ends of $h$, both of slack minus one, giving deficiency three. There is also at most one dangerous pair. Two sets of deficiency two have intersection of deficiency two by supermodularity, impossible on fewer than two vertices here. Any dangerous singleton lies in any dangerous pair, since otherwise their union has deficiency at least three.

If any dangerous set exists, choose a vertex $x$ common to all such sets and take $vx$. This is available since $h$ missed $v$ and the other endpoint of Alice's first move had slack four and cannot lie in a dangerous set. The second red move now reduces the bound by another two on every potentially deficient set, as it has two ends there. If there are no dangerous sets take any remaining edge at $v$. Hall's condition again gives Alice the desired scores.

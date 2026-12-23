# Comparing two prescribed histories of winning strategies

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [Erdős 778(iii)](https://www.erdosproblems.com/778) on $K_n$ with
$n\ge4$. Alice plays first in red, Bob replies in blue. A **tight**
win has maximum red degree exactly one more than maximum blue degree.
This note gives necessary conditions if Alice can force a strict win.

Call a history admissible if it is a prefix of some strict winning
strategy for Alice, ends in red and satisfies at least one of these
conditions.

* The red edges played so far form a matching.
* There have been at most two red moves.

Fix the strategy as part of the history. Write $D(H)$ for the set
of final maximum red degrees over all tight wins of this strategy
continuing the prescribed history $H$.

**Theorem.** For any two admissible histories $H,J$ at the same
order, possibly from different strategies and of different lengths,
```math
                         D(H)\cap D(J)\ne\varnothing .
```
In particular the first blue reply can be **independently prescribed
in both games**, including a disjoint reply in one and an incident
reply in the other. The claim concerns one common maximum for each
two histories. It gives no single degree guaranteed to occur for
every history.

If Alice can force a strict win, there is nevertheless an integer
$c_n$ depending only on the order
such that every admissible history permits both a tight victory
with maximum red degree at most $c_n$ and one with maximum red degree
at least $c_n$. Indeed take the largest of the minima of $D(H)$.
The two victories need not be distinct.

## Copying after two different prefixes

Run the two specified strategies on a common set of labels, allowing
an arbitrary relabeling of one strategy and its history.
Suppose both games are at a blue turn. Take any legal blue move in
one. Whenever the strategy in one game now plays red, respond on the
other board in blue, taking the same edge if it is still free and
otherwise choosing any available blue move. This includes replying to
the final red move of a board if the other board is still live.
Finish any remaining turns on the surviving board with arbitrary
legal blue moves. The same copying works without an
initial blue move if the two histories await opposite colors.

Every edge finishing red twice must have been red in at least one
prefix. Indeed on the first new red occurrence of an edge free in
both prefixes, it either was already blue elsewhere or was still free
there and taken immediately in blue. This also applies if one board
fills early. For a vertex $i$ let $a_i$ count incident edges red in
both final boards and $b_i$ count those blue in both. The two signed
score vectors $u,v$ (red minus blue) satisfy
```math
                         u_i+v_i=2(a_i-b_i).
```

If $a_i-b_i\le1$ everywhere, the two strategies must both win tightly
with the same red maximum. Indeed write $M_u,m_u$ for the largest
and smallest scores in $u$ and similarly for $v$. Then
```math
        M_u+m_v\le2,\qquad M_v+m_u\le2 .
```
By strict victory and parity, $M_u+m_u$ and $M_v+m_v$ are both at
least two. Thus all four inequalities are equalities and $M_u=M_v$,
as required. This is the [one-edge comparison](steal.md) without
requiring the positive entries to be confined to just one edge.

In particular, if the two red prefixes are matchings, map the smaller
matching into the larger one. Every edge red twice belongs to the
larger matching and the bound follows.

## One short history and a matching

It remains to consider histories in which Alice's first two edges
meet. First compare such a history against a matching history with
at least **three** red edges. The latter has at least two blue edges.
Pick one $f$ touching the matching if possible. Map the first of
the two adjacent red edges to $f$, so this edge cannot be red twice.

If one endpoint of $f$ belongs to the red matching, make it the
common endpoint and send the second red edge to the matching edge
there. Otherwise all blue edges avoid the matching. Since there
are at least two of them, there are at least three vertices outside
the matching. Map the third vertex of the two adjacent red edges
to one outside the matching and outside $f$. In either case all
edges that could be red twice form a matching.

## Two short histories

An opening of length one can be extended to three moves with any
chosen blue reply. So suppose the first three moves in game I are
$e,f,r$, with $f$ blue, and the same length has been prescribed in
game II. Use the prefix of just **two** moves in game II for copying.
Its prescribed third red move is still made, since it is determined
by the given strategy and first blue reply.

If the two first blue replies are both incident to their respective
openings or both disjoint, relabel the first two moves of game II as
$f,e$. Only $r$ can be red twice, which suffices.

Otherwise let I be the game where $f$ is disjoint from $e$. Relabel
the first two moves in II as $f,g$ with $g$ incident to $f$. If
$e,r$ are disjoint, all possible red doubles are already a matching.
If they meet at $x$, take $g=xp$ with $p$ an endpoint of $f$,
choosing it so that $g\ne r$. This is possible since $x$ misses $f$.

Pair the free move $e$ in II with the free move $g$ in I. On red
at either move, take its mate in blue if available. This is compatible
with copying because the same edge on the opposite board is already
occupied in both cases. Both free moves cannot finish red. Otherwise
at the first such red move its mate would still be free, so the
opposite board would still be live and the blue reply compulsory
under this rule.

Hence if $e$ finishes red twice, $g$ finishes **blue twice**. Since
only $e,r$ can be red doubles and $g$ touches $x$, this gives
$a_x-b_x\le1$. Elsewhere at most one red double touches each vertex.
This proves the theorem.

# Prescribing both of Bob's first two replies in two games

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [two-strategy comparison](peakintersection.md) on $K_n$ with
$n\ge4$. For each of two strict winning strategies of Alice prescribe
Bob's first **two** replies, independently. The strategies may coincide.
Write $H,J$ for the resulting histories through Alice's third move,
and use $D$ as before for the set of possible maximum red degrees in
tight victories continuing that strategy and history. These histories
need not be admissible under the earlier definition.

**Theorem.** If $D(H)\cap D(J)=\varnothing$, then one history has the
three red edges of a star, and the other has one of the following forms.

* Its three red edges also form a star.
* Its three red edges form a triangle. Its two blue edges are disjoint
  from each other and from the triangle.

In particular any history whose three red edges form a linear forest
has a common tight maximum with **every** five-move history. Among all
five-move histories avoiding red stars, the sets $D$ intersect pairwise,
so their intervals from minimum to maximum share an integer if the
family is nonempty.

## Paying for repeated red incidences

Keep all five moves in one game and truncate the other history by
its last red move. Thus one board awaits blue and the other red.
The first new move in the comparison is exactly the red move that
was deleted, since the strategy is fixed.

Let $R,B$ and $S,T$ be the two pairs of red and blue edge sets at
this stage, after relabeling one board. A double red can only occur
in $P=(R\cup S)\setminus (B\cup T)$, and all edges of $B\cap T$ are
already double blue. Thus the difference of the two double counts
at vertex $i$ is at most
```math
                  w_i=\deg_P(i)-\deg_{B\cap T}(i).
```

Write $U=(R\cup B)\setminus (S\cup T)$ and
$V=(S\cup T)\setminus (R\cup B)$. Each edge of $U$ is free in the
second game only, and each edge of $V$ in the first game only.
Give vertex $i$ exactly $\max(0,w_i-1)$ incident edges in **each**
of these sets, using each edge at most once overall. If such an
assignment exists we have the desired intersection.

Indeed, at every vertex pair up its assigned free moves in opposite
boards. Following the ordinary copying rule, whenever one of these
moves is made in red, take its mate in blue if available. Ordinary
copying is unavailable on such a move since the same edge on the
other board is occupied. At least one move in each pair ends blue.
If that edge was previously red in the other board it no longer
contributes a possible double red. If it was blue in the other board
it gives an additional double blue. Each pair therefore reduces the
bound by at least one at the vertex to which it was assigned. This
gives the [comparison](peakintersection.md) at every vertex.

## Finite verification

Run `python3 -B peakintersection.py` for the [check](peakintersection.py).
Only edges already played in the prefixes enter the test, so any
alignment works after adding arbitrary isolated vertices. The script
uses the largest remaining label plus one in the two prefixes. This
may include isolated labels after truncation, but never exceeds $n$.

The script starts with one representative of each red graph. For
three edges these are the three linear forests, the triangle and
the three-edge star. For two edges these are adjacent or disjoint
edges. It tries all choices of the two blue edges on the old vertices
and up to four additional vertices, requiring all additional vertices
to be used. To discard isomorphic choices it permutes the old
vertices preserving the red graph and permutes the additional vertices
among themselves.

For each required pair, `align` searches for an injection of the
smaller support into the larger one. The local degree filters only
speed up the search. Every successful injection is checked by
`compatible`, which forms the lists above. The recursion `cover`
assigns distinct incident edges from each list independently.

* The 87 five-move linear forest types pass against all 29 four-move
  types, giving 2,523 checks.
* Among the remaining 24 five-move types, there are 130 unordered
  pairs with repetition to test after excluding the two alternatives
  in the theorem. For every such pair one can choose a side to truncate
  so that **each** of its three possible red deletions works, allowing
  a different relabeling for each deletion. This includes the actual
  last red edge.

This proves the stated necessary condition. No claim is made that
a strict winning strategy exists in any of these orders.

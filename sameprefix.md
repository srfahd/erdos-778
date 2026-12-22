# Two possible maximum locations after the same first three moves

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [the equality case](steal.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778).

Assume Alice has a strict winning strategy $S$ in the maximum-degree game on
$K_n$, where $n\ge4$. Write $a,b,r$ for her opening, any prescribed blue
reply, and her next move under $S$. A vertex outside $a\cup b$ is fresh.

**Proposition.** Unless the first three edges form a triangle, two plays
of the very same strategy with this prescribed prefix have different
unique red maximizers. Both victories are by one, and the maximum red
degree is identical in the two plays. More precisely, the plays may be
chosen to satisfy these conditions.

* If $r$ contains a fresh vertex, each fresh endpoint of $r$ is a unique
  red maximizer in one of the two plays.
* If $a,b$ are disjoint and $r$ joins them, the two maximizers are either
  the two endpoints of $a$ or the two endpoints of $b$. Also one play has
  as its next blue move the bridge between the two endpoints off $r$.
* If both endpoints of $r$ are fixed by a permutation interchanging $a,b$,
  the two maximizers are the two endpoints of $r$ and the next blue
  move in one play may be prescribed arbitrarily.

In particular, after any prescribed first reply disjoint from the opening,
the first three moves of a winning strategy cannot determine a single
possible red maximizer. For a strict win it does not suffice to select
one vertex after the first blue reply and make it a maximizer in every
continuation.

## Proof

Choose any permutation $p$ interchanging $a$ and $b$ as sets. Play $S$ in
real red. For Bob, simulate the color-reversed strategy $p(S)$ playing
first in blue. Its opening is $b$, and feed $a$ as the simulated first
red reply. In the original labels the simulated game is another play of
$S$ starting with precisely $a,b,r$, since its next blue move is $p(r)$.

Omit the actual move $r$ from the simulation. The real and simulated
boards are now at a blue turn, with the simulation holding one extra free
edge $h=r$. Apply the replacement rule of the one-edge argument whenever
the simulated strategy takes $h$, making the spare blue edge the new $h$.
Let $d,t$ be the final signed red-minus-blue vectors of the two plays of
$S$ in its own labeling. With $N=\binom n2$ their relation is

```math
d+p(t)=2\mathbf1_r-2\,[N\text{ even}]\mathbf1_h.
```

Indeed the simulated game, in which blue is first, has vector $-p(t)$.
The omitted move $r$ changes color, as does the final spare $h$ in even
length, with the two changes canceling if $r=h$. By the equality case
of the one-edge comparison the unique maximizing vertices $i$ of $d$
and $j$ of $t$ obey

```math
\{i,p(j)\}=r,\qquad \max d=\max t,\qquad
\max d+\min d=\max t+\min t=2.
```

In particular, if $i=j$ the permutation must send one endpoint of $r$
to its other endpoint.

When $a,b$ meet, use the transposition of the two unshared vertices.
It fixes every fresh vertex. Except for the triangle case it never maps
one endpoint of $r$ to the other. When $a,b$ are disjoint, interchange
the two pairs and fix all fresh vertices. If $r$ joins the pairs, choose
the interchange that matches each endpoint of $r$ with the other pair's
endpoint off $r$. Then $p(r)$ is the opposite bridge, necessarily still
free in reality. If $i$ lies on $a$, then $p(j)$ lies on $b$ and $j$ is
the other endpoint of $a$, and conversely. A fixed endpoint $v$ of $r$
must equal $i$ or $j$. When both endpoints are fixed the first request
is for $h=r$ and any replacement can be used. This proves the claims.

## A general form

The same argument applies after any even prefix of a winning strategy
whenever a permutation preserves the free graph and reverses the signed
score vector. Start the second simulation at that position, reversing
colors and relabeling the *continuation* of the strategy. Current edge
colors need not be preserved individually. The equality calculation
uses only the initial signed scores, the free graph, and the number of
remaining moves. If a symmetry fixes a vertex of the next red edge, one
of the two plays has its unique maximum there. If a symmetry sends
neither endpoint to the other, there are two different unique maximizers.

Indeed, the set of possible unique red maximizers in victories by one
with this prefix including $r$ must meet $p^{-1}(r)$ for every such $p$,
since the second play supplies a vertex $j$ there. If both endpoints
of $r$ are fresh after $a,b$, arbitrary permutations of the fresh vertices
are allowed. Thus all but at most one fresh vertex can be a unique
maximizer even with the three moves fixed. This is the [covering
argument](cover.md) on the fresh vertices.

## The triangle exception

If the prefix is $xy,xz,yz$, interchanging $y,z$ forces the second
request to be $yz$ itself. Thus for every prescribed next blue move,
one compatible play has its unique red maximizer on $yz$ and the other
endpoint a blue maximizer. To obtain the same statement with $xy$,
omit $xy$, start the simulation with $xz,yz$ and use the cyclic
permutation $x\mapsto z,y\mapsto x,z\mapsto y$. It sends the third edge
to $xy$, so once again the next actual blue choice is arbitrary.
The two tests alone can both permit $y$ as the sole red maximizer.

Even here a **permanent** red maximizer is impossible. The two tests
restrict such a vertex to $y$. Have Bob play at $y$ while any incident
edge remains. The score at $y$ starts at two with $n-3$ edges left there.
For even $n$ it ends at most one. Since the scores sum to zero or two and
$n\ge4$, some score is negative if the maximum is one. Hence there is
no strict red win with $y$ as a maximizer.

For odd $n$ the score at $y$ ends at most two. If it is the maximum in
a red win, it must be two and all other scores must be zero, by parity
and the sum bound. Alice must have answered every move at $y$ with
another such move until the star was full. Bob would then start on
the remaining leaves with only $xz$ occupied among them. There are at
least five free edges. Bob can exclude the prescribed all-zero leaf
vector by the [last exchange](starinterrupt.md), taking the intended
red edge in blue if that vector is possible with two or three moves left.
Here excluding that vector alone is enough. Thus no fixed three-move
prefix permits a winning strategy guaranteeing that a chosen vertex always
maximizes red degree, even allowing ties at that vertex.

Run `python3 -B sameprefix.py` for a [check of the relabelings](sameprefix.py).
It covers 41,407 nontriangle and 47 triangle instances through order 50,
with one canonical first reply for each type.

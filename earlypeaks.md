# Limiting the largest degree excess at every early turn

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the alternating moves of [Erdős 778(iii)](https://www.erdosproblems.com/778)
on any finite simple graph on $n\ge2$ vertices. Write $b_i$ for
the current blue degree minus the current red degree at vertex $i$.

**Lemma.** For any integer $k\ge1$ Alice, moving first, can ensure
after **each** of Bob's moves numbered $t=1,2,\ldots$ that

```math
             \max_i b_i\le \sqrt{2(k+1)\log n}+4t/k+1.
```

In particular she can obtain $O((T\log n)^{1/3}+1)$ up to a
specified time $T$, by choosing $k$ of order
$(T^2/\log n)^{1/3}$ when $T\ge\log n$. For $T<\log n$
one can instead use $k=\lceil\sqrt T\rceil$ and the elementary
incidence bound in the proof.

## Removing vertices from the potential

Initially all vertices are in a set $U$. Once removed, a vertex
never returns. Call the removed set $H$. Count an edge for the
potential if both ends are in $U$ when played. Write $z_i$ for
blue minus red incidences on counted edges and $j_i$ for their
total. After each full round move all vertices with $j_i\ge k$
from $U$ to $H$. Thus $j_i\le k+1$ throughout completed rounds,
and $|H|\le4t/k$ at the end of round $t$.

Alice uses two rules.

1. If Bob's preceding edge met a vertex **already in** $H$ before
   its round, answer at one of those previously removed endpoints
   having a free edge, if any.
2. On any other turn, if possible, take a free edge in $U$
   maximizing the sum of endpoint weights
   $w_i=\exp(\lambda z_i)/(\cosh\lambda)^{j_i}$, with
   $\lambda=\sqrt{2\log n/(k+1)}$. If no such edge exists play
   any free edge.

Every counted blue edge can be matched with the preceding counted
red edge, with no red edge used twice. Indeed before the first
counted blue, and after each counted blue before the next, Alice
gets a turn under rule 2. If no counted red is possible then, the
decreasing free graph on $U$ allows no later counted blue either.

The matched red edge was chosen while both ends of the later
blue edge were still in $U$ and that edge was available. The
standard [potential argument](singlepeak.md) therefore applies,
even with intervening uncounted moves. A counted red incidence
multiplies the weight by $1-\tanh\lambda$, a blue one by
$1+\tanh\lambda$. Between the matched red and blue the weights
cannot increase. Thus the red decrease pays for the blue increase.
Retain removed vertices with weights frozen. The total stays at
most $n$, hence by $\log\cosh\lambda\le\lambda^2/2$ we have

```math
           z_i\le \min(k+1,\sqrt{2(k+1)\log n}).
```

Fix $i$ and use the set $H$ at the end of round $t$. Uncounted blue
edges from $i$ to this set cost at most $|H|$ by simplicity. Every
other uncounted blue edge at $i$ had $i$ as its only previously
removed endpoint. It was answered by an uncounted red at $i$,
except possibly for **one** edge, either the last blue now under
consideration or one that exhausted the edges at $i$. This proves
the lemma.

## Late choice of a set of possible maximizers

On $K_n$ a declaration by Bob specifies a set $S$ in which he
guarantees at least one of his final maximizing vertices against
every continuation. He need not name a threshold or promise
victory. Alice can prevent every such declaration with
$|S|\le\sqrt n/10$ up to and including

```math
            T=\left\lfloor\frac{n^{3/2}}{10000\log n}\right\rfloor
```

blue moves for all sufficiently large $n$.

Take $k=\lfloor n/(100\log n)\rfloor$. Through the deadline the
lemma gives $b_i\le(\sqrt{0.02}+0.04+o(1))\sqrt n$.
Consider a declaration just after blue. This suffices since a
guarantee made before a blue move persists after it. Use two
boards, the free edges meeting $S$ and those on its complement $W$.

* On the first board Alice can limit the further increase of every
  $b_i$ on $S$ to $o(\sqrt n)$. Split the crossings at each vertex
  of $S$ in pairs, allowing one extra blue per vertex. On the
  remaining free graph inside $S$ use the lemma with $k=\lceil\sqrt n\rceil$.
  No vertex needs removal, so the potential bound is
  $O(n^{1/4}\sqrt{\log n})$. If playing second, ignore the first
  blue, costing at most one more at each vertex. These guarantees
  on $S$ are monotone under extra red moves and use the
  [spare rule](adaptive.md#1-a-stronger-game).
* On the second board Alice can force a positive fraction of $W$
  to have **blue minus red** degree at least $0.30\sqrt n$
  counting this board alone. Indeed use [the convex penalty](walkpeaks.md)
  with $t=0.31$ and $D=n-1$. There are only $o(n^2)$ edges missing
  from the clique on $W$ and $|W|=n-o(n)$. To select this sign
  replace the terminal penalty $H(x)$ by $H(-x)$. The random walk
  is symmetric, so the initial expectation is unchanged and the
  same bound applies at the negative end of red minus blue. Up
  to two unmatched moves affect only a bounded number of vertices.

Here the second objective can be harmed by extra red moves.
To keep exact alternation there, if the first board has odd
size Alice opens on it. If even she opens on the second board.
She then replies on the board just played whenever possible.
While the second board is still live the first cannot run out
on blue, by the chosen parity. Thus the second board always
alternates as required. If it runs out on blue the extra turn
on the first is harmless.

The absolute values of the scores at declaration sum to at most
$4T=o(n^{3/2})$. Hence only $o(n)$ scores could be below
$-0.01\sqrt n$. Some vertex among the positive fraction above
started at least this high. Its crossing loss is at most
$|S|\le0.10\sqrt n$, so its final $b_i$ is at least $0.19\sqrt n$.
This exceeds every final score on $S$, since $\sqrt{0.02}+0.04<0.19$.
The declaration fails.

## Even arbitrary weights and a variable threshold

Alternatively suppose Bob can choose any probability vector $p$
on all vertices and any real $h$ at declaration. He promises

```math
           \max_i(-b_i)\le h\le\sum_i p_i b_i
```

at completion. This would ensure a win and includes committing
to a single target vertex or an average over a pair.

Alice can delay this declaration through the same $T$. After a
blue move she can prevent any increase in the weighted sum by
always taking a free edge of greatest total endpoint weight. Thus
$h\le (\sqrt{0.02}+0.04+o(1))\sqrt n$ is necessary. But from
that same prefix Alice can instead apply the positive sign of the
penalty argument on the whole remaining graph. A positive fraction
gain at least $0.30\sqrt n$ in red minus blue and again all but
$o(n)$ start at least at $-0.01\sqrt n$ in that sign. These two
continuations rule out all choices. Neither result decides the
comparison when Bob never has to declare.

# From order three onward, Alice wins are separated by at least four orders

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778), Alice and
Bob take turns coloring a free edge of $K_n$. Alice opens in
red. Bob plays blue and wins if the final maximum blue degree
is at least the maximum red degree.

**Theorem.** For every $m\ge3$, if Alice wins on $K_m$, Bob
wins on $K_{m+3}$.

[Malekshahian and Spiro](https://arxiv.org/abs/2410.18304),
Propositions 9 and 10, give the analogous conclusions for
$m+1,m+2$. Thus **among any four consecutive orders starting
at three or higher, at most one is an Alice win**. This
strengthens the earlier [lower density bound of three quarters](degree.md)
by ruling out a gap of three even once. It leaves open whether
Bob wins at every order greater than three, as predicted by
[Cambie and Provoost](https://arxiv.org/abs/2505.03497),
Conjecture 7.

**Attribution.** The [review of this submission](https://erdosproblemaday.com/submission/c7w2e4) identifies [Alejandro Perez-Valseca's Lean proof](https://github.com/alejandroperezvalseca/erdos-778/blob/3edcb23958b9b50d3ae2adbf68756c5ac776e170/intervals/README.md) of the missing residue as an earlier submission on 23 December 2026. It builds on the earlier [three-quarter density argument](degree.md). The argument below is a separate proof. The reviewer reran the checks but did not verify the entire written argument.

## Proof

The [earlier transfer](degree.md) proves the theorem unless
$m$ is three modulo four. Orders $m=3,7$ are covered directly
by [the small games](adaptive.md), since Bob wins at six and
ten. Assume henceforth that $m\ge11$ is three modulo four and
Alice has a winning strategy on $K_m$.

Use red degree minus blue degree at each vertex. Write
$F$ for the sum of the maximum and minimum of these scores.
On the complete board a red degree is $(n-1+d)/2$ and a blue
degree is $(n-1-d)/2$, so Bob needs $F\le0$. A partition into
sets with nonpositive $F$ suffices.

By [the opening table](lightcore.md#opening-and-restriction),
after two rounds Bob can arrange the following with Alice next.
The core of order $m$ contains just one blue edge. Outside it
there are three vertices $v,p,q$, with a blue edge $pq$ and
two red edges to distinct core vertices $x,y$. The red edges
are $vx,vy$ in case II and $vx,py$ in case III. The table
covers every legal second red move after $01/23$. We use only
this opening from that lemma.

In the core Bob uses the assumed first-player win with colors
reversed. Every first edge is equivalent. The core has an odd
number of edges. After each blue core move the free core graph
has even size, the scores have the parities of the free degrees
and sum to minus two, and Bob can force $F\le-2$ playing second
on what remains. This last assertion follows from strict victory
on the core and the parity of the final scores. A heavy victory
has minimum at most minus four. Any other such victory is light,
with a single minus two and all other scores zero.

At a nonempty remaining core we can distinguish two cases.
If Bob can force heavy by starting there, he may switch the
order of play at an appropriate exterior move. Otherwise
[the classification](linked.md) gives just a complete
bipartite graph with two centers, apart from zero isolates.
Its noncenters score zero. By splitting the two edges through
each noncenter Bob can keep all those scores zero and the sum
of the center scores minus two. This permits much greater
freedom in the exterior game. In each application of the
dichotomy the choice can be made from the current position
by finite determinacy.

**Case II.** Apply [the last-spoke lemma](lastv.md). Its
only exception occurs if Alice takes the last ordinary edge
at $v$ before the core fills. The [count after that move](lastfight.md#specializing-the-counts)
gives $b=(m-3)/2\ge4$ open negative rows. In the first
case of the dichotomy start inside for a heavy win and
split each exterior pair. The outside contribution at each
core vertex is at most one, the core minimum covers $v$ at
three and $p,q$ have sum minus two.

In the second case play first outside, protecting just the
open positive rows of centers. There are at most two of
them. The [selected-row criterion](criticalrows.md) applies
because $b+T>2$, where $T\ge0$ is half the score difference
in absolute value between $p,q$. In every heavy outcome of
the column strategy both extremes are at centers. If there
are no unprotected positives use [the ordinary test](lastfight.md)
instead. This proves case II with no time restriction.

**Case III.** The [change of special row](shiftgate.md)
reduces the game to $P$ of [the last case](lastgate.md).
For the move $vy$ this uses [the change to case II](freshvy.md)
with as few as two untouched ordinary rows. At the final
transitions [a table of crossings](threegate.md) and
[the last two core moves](beforegate.md) allow Bob to
change how the boards are played. In $P$ all ordinary
rows have been used. Here the induction in [the last case](lastgate.md)
restores two core moves at a time, keeping two special
vertices distinguished. Twelve residual tests require a
choice one move earlier. All pass. This proves the theorem.

## Checks

Run `sh checkgap.sh` in the repository root with Python
3.10 or later, a C++17 compiler and assertions enabled.
[The script](checkgap.sh) includes the three small bases of
the classification and the finite checks for the new residue.
The previously proved orders six and ten are covered by
[the small-board verification](adaptive.md).

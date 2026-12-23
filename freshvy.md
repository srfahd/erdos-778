# Red at the second special spoke with at least two fresh rows

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [case III](thirdcore.md) for the transfer from an Alice win
on $K_m$ to a Bob win on $K_{m+3}$ in [Erdős 778(iii)](https://www.erdosproblems.com/778).
Take $m\ge11$ congruent to three modulo four. Until the first
move on $vy,qy$ or an ordinary spoke, the exterior has followed
the splits there, so all ordinary spokes are free.

**Lemma.** If the core is still unfinished and Alice takes $vy$
with at least two fresh ordinary rows, Bob wins.

Play $qy$. [The change to case II](lastvx.md) wins unless
Alice takes the last ordinary spoke before completion of the
core. At that time the scores at $v,p,q$ are
$3,-1-T,-1+T$ in a suitable order of $p,q$, with $T\ge0$.
There are $b$ open negative rows and $a$ open positive rows,
all with their two edges at $p,q$ left. Every other row
contributes at most one. Since there were at least two fresh
rows, at least one negative row was opened. None closes before
an immediate win. Thus $b\ge1$. Initially at most one positive
row is open. At each pair of spokes an open positive can be
created without an open negative only when Alice takes the
last fresh row. This is possible only once, counting also her
last unpaired spoke. Hence $a\le b+2$.

Bob still has a strict second-player win on the remaining core.
The core has positive even size and the exterior has even size.
If Bob can force a heavy win by playing first in the core,
start there. Split each open row and the pair $pv,qv$ if
free. The heavy minimum covers $v$ and $p,q$ cover one
another. The two games can be [interleaved](connected.md#combining-strategies).

Otherwise [the classification](linked.md) applies. For $b=1$
use [the single negative row lemma](oneopen.md). For $b\ge2$,
split each column of the core at its noncenter. Each noncenter
has core score zero and the centers have sum minus two.
If at most one center has an open positive row, protect
only the open positive center if present. This works by
[the selected-row test](criticalrows.md#an-exterior-criterion)
since $b+T>1$, using [the ordinary test](lastfight.md) if
there are no unprotected positives. Both extrema of a heavy
core are at centers.

If both centers have open positive rows, pair their two
edges at $p$ together and likewise at $q$. The centers
now finish with sum zero, and these pairs make no change
at $p,q$. In the remaining exterior game, with $a-2$ positive
rows, require only a nonpositive comparison on $v,p,q$ and
the noncenters. This follows by the same selected-row test
with zero protected rows, since $b+T>0$. If there are no
positive rows left the ordinary test suffices. Bob starts
in this remaining game. Any completed rows of contribution
minus one may be raised to one for these tests. This proves
the lemma.

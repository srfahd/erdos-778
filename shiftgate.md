# Reducing case III to a single position with no fresh row

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Take $m\ge11$ congruent to three modulo four and assume Alice
wins on $K_m$. Start in [case III](thirdcore.md) of the
three-vertex transfer. Keep the notation from [the table of
crossings](threegate.md). At an Alice turn before the core
fills let $a$ indicate that $x$ is closed by a split of
$px,qx$ and $b$ that $pv,qv$ have split. The scores of
$v,p,q$ are $1,t,-1-t$. There are $f$ fresh ordinary rows,
and the other ordinary rows have split their edges at $p,q$.
No new spoke or move on $qy$ has been made. Bob can force
a strict win as second player on the remaining core.

**Reduction.** Bob wins if he can handle the position
```math
                 f=0,\qquad a=b=0,\qquad t=1.
```
Only a positive even number of free core edges is relevant
there. There are no restrictions on further play.

## Shifting the special row

Write $J=t+a+b$. Initially $a=b=t=0$ and $f=m-2$ is odd.
Each split contributes one or minus one at $p$. Hence
$J\equiv1-f\bmod2$. Play normally in the core. For $f\ge2$,
if the core fills use [the final comparison](thirdcore.md#2-when-the-core-fills-first).
This applies because at least two fresh rows remain.

At $f\ge2$ use the immediate wins of [the first-spoke
reduction](thirdcore.md) on $qy$ or any ordinary spoke.
On $vy$ apply [the change of case](freshvy.md).
Split $pv,qv$ and $px,qx$ whenever played. These last
two rules never decrease $J$ as a decrease of $t$ by one
is offset by a flag changing to one.

On red $pz$ in a fresh ordinary row play $qz$, gaining one
in $J$. On red $qz$ there is an alternative to the usual
split. If $t<0$, play $qy$ and exchange the names of $p,q$
and also the names of $y,z$. The old $y$ becomes an ordinary
split row, while the old $z$ takes over its role with a single
red link to the new $p$. All ordinary spokes and the new
$qy$ are still free. Thus with the new names the same position
description applies, with no change to the flags or the core,
one fewer fresh row, and
```math
                  t'=-1-t\ge0.
```
Only the scores and remaining edges matter to the
continuations used here. If $t\ge0$, split as usual with
blue $pz$, losing one in $J$, subject to the overrides below.

For $f\ge3$ this maintains $J\ge-1$. At $f=3$ parity gives
$J\ge0$. At the transition to two fresh rows we have
$J'\ge1$ except possibly on red $qz$ at $J=0$.
There a negative $t$ implies $a+b\ge1$ so the change of
names suffices. For $a=b=t=0$ use the fifth row of
[the crossing tests](threegate.md) instead of splitting.

At $f=2$ we now have $J\ge1$. At the transition to one
fresh row we have $J'\ge2$ except possibly on red $qz$
at $J=1$. The following four cases exhaust this situation.

| $(a,b,t)$ | Rule |
|---|---|
| $(0,0,1)$ | Fourth crossing test |
| $(0,1,0)$ | Second crossing test |
| $(1,0,0)$ | Independent exterior comparison below |
| $(1,1,-1)$ | Change names, giving $J'=2$ |

## One fresh row

Here $J\ge2$ is even. At $(a,b,t)=(1,0,1)$ invoke the
[single-row lemma](beforegate.md) immediately, before
any more core play. At any other such state we can keep
playing the strict core strategy. If the core fills, the
[only exceptions](thirdcore.md#3-exact-small-comparisons)
require $a=1$, $-2\le t\le1$ and either $b=0$ or $t<0$.
Together with $J\ge2$ these force the case already handled.

If $t\ge6$ use the following pairs throughout, independently
of the strict core strategy. Split $px,qx$ and $pv,qv$ if
free. Split $vy,qy$ and $pz,qz$, where $z$ is the only
fresh row. Concede $vz$ and pair all remaining spokes in
split rows. Every row contributes at most one. The final
score of $v$ is at most three and the sum at $p,q$ at most
zero. Even allowing every free edge at $q$ to be red, the
score there is at most $-1-t+4\le-3$, covering $v$.

For $t\le5$ use the immediate win from the first-spoke
reduction on a red spoke in a split row, and try the
independent exterior comparison below on every other red
move outside the core. It succeeds except as follows.

| $(a,b,t)$ | Red | Rule |
|---|---|---|
| $(0,0,2)$ | $qx$ | Play $px$, reaching $(1,0,1)$ |
| $(0,0,2)$ | $qv$ | Play $pv$, reaching $(0,1,1)$ |
| $(0,0,2)$ | $qz$ | Play $pz$, reaching the stated position |
| $(0,1,1)$ | $qz$ | First crossing test |
| $(1,0,1)$ | $qz$ | Already handled before core play |

## Independent exterior comparison

Play the strict second-player strategy in the core. Pair
the spokes in ordinary split rows, retaining one spoke
if their number is odd. On the other exterior edges,
including any retained spoke, test the specified first
red move. Require each row to contribute at most one
and either the maximum on $v,p,q$ to be at most one
or the sum of extremes there to be nonpositive.
Indeed the strict core comparison survives an increase
of at most one in each entry, leaving some score at
most minus one. Interleave the replies with an [extra
blue move](adaptive.md#1-a-stronger-game) if needed,
also for the concession at large $t$.

Run `python3 -B shiftgate.py` with assertions enabled.
The [verifier](shiftgate.py) labels $v,p,q,x,y,z$ by
$0,1,2,3,4,5$. With two fresh rows it adds the second fresh
row and a split row, in that order. After the prescribed
first red it calls [the exterior recursion](beforegate.py)
with Bob to move, requiring one successful choice at
every blue turn and success for all red choices. The two-row
test passes in 1,722 states. The one-row check covers
11 triples and 75 first moves, finding precisely the five
exceptions in the table in a shared cache of 3,424 states.

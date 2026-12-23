# The crossing with a single fresh row before the next red move

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [case III of the transfer](thirdcore.md) with the core
still unfinished, Alice next. Suppose no further spoke or
move on $qy$ has been made, $x$ is closed by a split of
$px,qx$, the links $pv,qv$ are still free and the score
at $p$ is one. Let $z$ be the only fresh ordinary row. All
other ordinary rows have split their edges at $p,q$. They
number $m-3$, even and at least four.

**Lemma.** Bob wins this continuation.

The exterior scores at $v,p,q$ are $1,1,-2$. Keep playing
the strict second-player strategy in the core up to its
last two moves, until the first exterior red move if earlier.

## First exterior move

With any positive number of core moves still free, Bob can
answer the first exterior red as follows.

* On an ordinary spoke in a split row, take $vy$ and use
  [the immediate win](thirdcore.md#1-before-the-core-fills).
* On $qz$ use [the third test in the table](threegate.md).
* On all other exterior reds continue the strict strategy
  in the core and use an independent exterior strategy.
  Pair the $m-3$ spokes in split rows. The remaining seven
  moves before the red choice are
  $pv,qv,vy,qy,vz,pz,qz$.
  For each of the six possible first moves other than $qz$,
  check that Bob can keep all exterior row contributions
  to the core at most one, and that either the exterior
  maximum is at most one or the exterior sum of extremes
  is nonpositive.

The last test suffices because the even core scores have sum
minus two with a strict comparison. Increasing each by at most
one preserves a nonpositive comparison on the core and leaves
a score at most minus one. Interleave the replies with an
[extra blue move](adaptive.md#1-a-stronger-game) if necessary.

## The last two core moves

Suppose no exterior red has occurred since the stated
position. If neither order of the last two core moves gives
a light win with the negative score at $x$, keep the first
exterior move rule above. If the core fills first, the
[ordinary heavy or light comparison](thirdcore.md#2-when-the-core-fills-first)
succeeds because the only possible exceptional core outcome
has been excluded.

Otherwise call the two remaining edges $r,b$ in an order
that gives the light win at $x$, with $r$ red. Let $c$
be minus two at $x$ and zero elsewhere on the core.
Writing an edge for its incidence vector, the present
core scores must be $c-r+b$. Moreover $c-2r+2b$ must
be strict too, since the two orders are both possible
against the strict second-player strategy.

Retain four split ordinary rows including every endpoint
of $r,b$ other than $x,y,z$. Pair off the other split
spokes. The removed vertices have core score zero and
finish with opposite scores in each pair. The retained
game now has thirteen moves, namely $r,b$, four retained
spokes and the seven moves listed above. Alice is next.
Test it directly with no restrictions on interleaving.
The retained game ends in red. If pairs are left over
Bob can open one and renew on a capture. All pairs split.

Run `python3 -B beforegate.py` with assertions enabled.
The [verifier](beforegate.py) labels $v,p,q,x,y,z$ by
$0,1,2,3,4,5$ in that order. The first six tests pass
with a shared cache of 246 states. For the last two moves
the verifier enumerates all ordered pairs of distinct
edges on core labels 3 through 9 and keeps those where
the alternative is also strict. All 120 pass the [direct
minimax](lightcore.py), visiting 2,095,455 states with a
fresh cache on each test.

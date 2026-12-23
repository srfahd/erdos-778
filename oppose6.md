# A four-cycle in every critical graph

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the residual signed game](incidence.md) with both
strategy hypotheses and at least six edges.

**Theorem.** The active graph contains a $K_{2,3}$ or a
diamond, a $K_4$ missing one edge. In particular it contains
a cycle of length four.

More precisely play Bob's strict second-player strategy
$\sigma$ against Alice's second-player strategy $\tau$
preventing heavy outcomes, giving Bob any prescribed
blue opening as an extra move and renewing it arbitrarily
when necessary. The two games have a common light coloring.
Write $w$ for its vertex of score minus two. In the last
six moves of **the simulation of $\sigma$**, exactly three
meet $w$ and at least one of those is blue. These six edges
either form a $K_{2,3}$ with $w$ on the two-vertex side, or
contain a diamond with $w$ of degree three in it.

The quantifiers cover every choice of opening, renewals
and strategies with the stated properties. For instance,
there is a light coloring of this kind with any prescribed
edge blue. It is not asserted that every balanced light
coloring must have this structure.

## Comparing the suffixes

Use the [coupling](lastcouple.md). At least one of the
last two actual blue moves meets $w$. Thus at least one
of the final three simulated ones does.

In symbols write the last six moves in the two games as
```math
   \sigma:\quad r,b,s,c,t,d,\qquad
   \tau:\quad a,r,u,s,v,t
```
with $r,s,t$ red. Just after the actual blue move $a$
there is exactly one free move in the simulation that has
already been occupied in reality, the current extra blue
$p$. Therefore
```math
       \{b,c,d\}=\{u,v,p\},\qquad b\in\{u,p\}.
```

Indeed if the simulation calls for $p$ the replacement is
$u$, and otherwise $u=b$. Also $a$ is either $p$ or a
different edge outside the six moves of $\sigma$. Both
possibilities are essential, since $p$ can be newly chosen
on that very turn.

## Verification

Run the [checker](oppose6.py) with assertions enabled.

```sh
python3 -B oppose6.py
```

First use the enumeration in [the three-round test](lastsix.md#exhaustion),
still naming $w$ by zero. Include **all** red counts and
require at least one blue incidence there. The strict test
retains 174 histories of six moves.

For each history try every permutation of $u,v,p$ satisfying
the displayed conditions and every possible $a$ up to the
same naming convention, including $a=p$. In the second
history recover the starting scores by undoing its moves
from the same light vector. After zero, two and four moves
of that history Alice must have a second-player strategy
preventing heavy outcomes. Test this by taking all blue
moves and looking for one successful red response each
time. Only vertices outside the suffix and distinct from
$w$ are omitted. These are fixed at zero so cannot affect
whether the minimum is at most minus four and covers the
maximum strictly.

The checker tests 11,068 second histories. It retains 347
ordered combinations from 57 first histories. In each
combination it verifies the incidence count and checks the
graph as in the three-round test. The counts by red
incidences at $w$ in the first history are

| Red count | Complete bipartite | Diamond |
| --- | --- | --- |
| 0 | 16 | 0 |
| 1 | 176 | 76 |
| 2 | 10 | 69 |

Only necessary conditions were used. No assertion about
realizability of each counted combination is needed.

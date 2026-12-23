# Allowing a triangle after separating two leaves

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the two-leaf theorem](coverhub.md), the same strategy also allows the red interruptions inside $U$ to form the three sides of a triangle. Thus Alice can choose during play between a star with a disjoint matching and a triangle. In particular any pairwise intersecting family inside $U$ is covered. After two incident edges, an edge missing their common endpoint must close their triangle to meet both, and then no fourth distinct edge meets all three.

Consider the third interruption closing the triangle. No later interruption in $U$ is possible. Crossings at $y,t$ still split independently. All three triangle vertices were assigned in the first two interruptions. If the triangle contains no partner pair, all three ordinary images are distinct and avoid it. Keep those targets and finish as usual.

When $|U|=4$, the first interruption assigns both pairs. Simply use the three edges outside the triangle as blue targets, keeping any already paid among them. The three complementary edges in $U$ form a blue star. The triangle scores are one plus their spoke signs, and the fourth score is minus three plus its sign. Hence the maximum is at most two and the minimum at most minus two.

Now assume $|U|\ge6$ and a partner pair occurs in the triangle. The first interruption was nonfixed. There are two possibilities.

* If the second interruption was fixed, the first two red edges were $au,aa'$ and the third is $a'u$. The old correction $au'$ is its paid ordinary image. Use a new blue correction joining $a$ to a member of an outside pair. The outside pair can be formed by opposite signs or a new split since only four members of $U$ have been assigned. The image of the new correction is free. This is the single-correction case.
* Otherwise the second interruption must have activated prevention. Label the two pairs $01,23$ so the first two interruptions were $02,03$, with blue targets $13,01$. The third is $23$. Select two outside vertices $4,5$ with signs $+1,-1$ respectively. If the pool has no decided pair, take the spoke to $5$ in blue and promise $4$ positive, retaining the new target as a debt. The new target is **$05$**.

All unpaid targets are now protected, so the spoke and payment rules apply. When all spokes are full, write the six signs as $a,-a,b,-b,1,-1$. In the preventive case the occupied edges on these six are red $02,03,23$ and blue $13,01,05$. The scores are
```math
 (a,-a-2,b+2,1-b,1,-2).
```

Use the [linked comparison](odd_free.md) with the following table. Relabel the first board by the displayed permutation, extended by the ordinary partner involution elsewhere. Match its free edges identically to the second except for the indicated redirections. In the linked score sum every redirection contributes its source incidence vector minus the destination incidence vector, in either sign. A prescribed $+$ means to open the first red play on the corresponding source after relabeling, and a prescribed $-$ opens the second red play on the destination. Such a prescribed red opening is allowed by the same spare move argument.

| $a$ | $b$ | Permutation | Redirections | Linked sum before redirections |
| --- | --- | --- | --- | --- |
| $+1$ | $+1$ | `021354` | `05→04` | $(2,0,0,0,-1,-1)$ |
| $+1$ | $-1$ | `034152` | `05→14`, `23→04` with $+$ | $(2,-1,-1,-1,2,-1)$ |
| $-1$ | $+1$ | `120354` | `02→14` with $-$, `05→12` | $(2,-2,2,0,-1,-1)$ |
| $-1$ | $-1$ | `321054` | `05→34` | $(1,0,0,1,-1,-1)$ |

Direct substitution gives one two, one minus two and all remaining entries zero for either free sign of every row. The [comparison inequality](two_even.md) excludes two strict red wins. There are at least nine free moves in $U$, so the [last exchange](starinterrupt.md#signed-symmetry-and-terminal-exchanges) still applies.

The [check](covertriangle.py) verifies the four permutations, free-edge differences and both choices of sign in each row, and checks the four-vertex triangle for every choice of spoke signs.

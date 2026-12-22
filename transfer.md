# Checking the opening of the maximum-degree game

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

This check connects the [transfer proof](joint.md#2-transfer-to-fourteen-vertices) to the starting positions of the certificate readers, following the reviews of [457kf8](https://erdosproblemaday.com/submission/457kf8) and [q8p99j](https://erdosproblemaday.com/submission/q8p99j). In $P_m$ Alice starts a fresh $K_m$ with a bonus of two on the signed score at vertex zero. A signed score is red degree minus blue degree. Bob needs the maximum plus the minimum to be nonpositive.

```sh
python3 -B transfer.py openings
python3 -B transfer.py 14
python3 -B transfer.py all
python3 -B test_transfer.py
```

The first command checks the opening alone for $m$ in 5, 7, 8, 9, 10, 11, with zero, two and four exterior vertices. The second runs the fourteen-vertex check and the ten-vertex certificate reader. The third checks all these reductions for $m\le10$ and runs the two readers covering orders 4 through 14. They also check $K_4$ and $K_6$ directly. For order fifteen, [the full check](fifteen.md) runs `python3 -B transfer.py 15` followed by the $P_{11}$ reader.

## What is enumerated

The [program](transfer.py) fixes the smaller endpoint of Alice's first edge as $u$, calls the other endpoint $x$, and selects the smallest fresh $v$. Bob takes $uv$. For each other $y$ the two moves $uy,vy$ are reserved as mates. Opening either forces an immediate reply on its mate. After each such round the outside sum at $u,v$ and the adjustment at $y$ are unchanged. The edge $s=vx$ is left over.

With two exterior vertices one can allow $s$ to be red and hand off to the marked clique immediately. With four, the next decision occurs at Alice's **first unreserved move**. Every earlier round has used one whole reserved pair. Such rounds do not affect the choices at this decision or any of the score bounds, so it suffices to check them symbolically. The program removes all these reserved moves from the list of choices, checks the list against the remaining clique together with $s$, and enumerates it in full. Any fresh vertex needed by the table in [the proof](joint.md#2-transfer-to-fourteen-vertices) is chosen deterministically. This does not rely on that vertex having an untouched reserved pair.

| Order | First red choices | Special $s$ | Incident to $x$ | Disjoint from $x$ | Total transitions |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 9 | 36 | 36 | 216 | 540 | 792 |
| 11 | 55 | 55 | 440 | 1,540 | 2,035 |
| 12 | 66 | 66 | 594 | 2,376 | 3,036 |
| 13 | 78 | 78 | 780 | 3,510 | 4,368 |
| 14 | 91 | 91 | 1,001 | 5,005 | 6,097 |
| 15 | 105 | 105 | 1,260 | 6,930 | 8,295 |

These rows use four exterior vertices. For each of the $\binom n2$ openings the three counts are $1,n-3,\binom{n-3}2$. No quotient by vertex permutations is used in this table.

## What is verified

For each transition `verify` reconstructs the full uncolored edge set. It consumes played edges in alternating colors, reserved pairs and any ignored move, rejecting repetitions and checking that the leftover graph is exactly the clique on the survivors. For a set $S$ let $w(e)$ be the number of endpoints of $e$ in $S$. The largest possible contribution from the exterior to the sum on $S$ is

```math
 \sum_{e\ \mathrm{played}}\mathrm{sign}(e)w(e)
 +\sum_{e\ \mathrm{ignored}}w(e)
 +\sum_{(e,f)\ \mathrm{reserved}} |w(e)-w(f)|.
```

Here red has sign one, blue minus one. Each reserved pair can be split either way. Treating even the already split pairs as freely orientable is safe. We bound each needed sum separately, so simultaneous attainment of these maxima is unnecessary.

For each exterior pair the upper bound must be nonpositive. For each surviving vertex the upper bound must be at most zero, or at most two at the selected mark. Relabel the mark as zero, choosing any survivor when no bonus is needed. The program compares the full relabeled graph, turn and dominating bonus vector with the prescribed root. Running a reader once for a common root suffices for all of its occurrences. The connection to the readers is by their specified starting states, with no serialization of intermediate positions. The [interleaving rule](joint.md#3-operations-used-in-the-certificate) handles a pass or an exhausted component.

[Negative tests](test_transfer.py) exercise invalid reservations, turns, marks and exterior bounds. The opening check alone makes no assertion about the winner of any marked game.

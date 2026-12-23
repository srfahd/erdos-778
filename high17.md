# Interruptions when the center has score four

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

This is a continuation of the [nine-vertex reductions](preload.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The 17 outstanding moves in three of those roots lead to two positions on eleven vertices. Bob moves next. There is a center of score four, $k$ positive leaves of score one, $k$ negative leaves of score minus one and $10-2k$ fresh leaves of score zero. The only occupied edges are the spokes to the positive and negative leaves. Call this $U_k$. Here $k=1$ or $2$ initially.

Both interruptions below now have [complete responses](win19.md).

**Reduction.** Bob has a winning continuation from $U_4$ and $U_5$. From each earlier $U_k$ one policy covers all replies except a specific interruption at stage two or three. In particular a win for Bob in the following two games would suffice for all five roots $U_k$.

* On eleven vertices take a center of score three, $k$ positive and $k+1$ negative leaves as above, with the remaining $9-2k$ leaves fresh. All spokes to nonfresh leaves are occupied. Preplay one red edge joining two positive leaves, raising each to two. Bob moves next. The two games have $k=2,3$.

This concerns the mixed interruptions at order seventeen. Other subgames are separate.

## A split and a second reply

In $U_5$ all spokes are used up. Take a blue edge joining two negative leaves and use the proof in [check_center4.sh](check_center4.sh) on the ten leaves. It only permits commitments at threshold **four**, so the center is covered too. The [reader](replay_center4.cpp) checks 1,506 bytes, 942 open replies and 269 target choices. It uses the [same verification rules](fifteen.md#3-what-constitutes-a-winning-continuation) with the extra threshold restriction. This proves the claim at $k=5$.

For $1\le k\le4$ take a fresh spoke, giving the center score three. If Alice also takes a spoke this gives $U_{k+1}$. Otherwise she plays an edge $z$ between leaves.

If $z$ joins two positive leaves at $k=2,3$, we have the two exceptions stated above. For $k=4$ take the last free spoke. The center has score two. The ten leaves have four positive and six negative signs before counting $z$. This is precisely [K401](split17.md), so Bob wins.

In all other cases Bob takes another fresh spoke. Choose its leaf on $z$ whenever possible. There is still a fresh leaf since $9-2k\ge1$ before $z$. The center now has score two and there are $k+2$ negative leaves, where signs still refer to the colors of the spokes alone. At least one endpoint of $z$ is negative.

* If $k=1$ and both endpoints are negative, withdraw those two leaves. Their scores after $z$ are both zero and their mutual edge is taken. Split both edges to every other leaf. This leaves the marked nine with one split round. It is bounded by [W](preload.md) since changing the negative leaf to a positive one gives exactly W.
* Otherwise withdraw two negative leaves avoiding $z$. They exist since at most two are touched and for $k=1$ at most one is touched in this case. Their score sum is minus two, so concede their internal edge and split their edges to each other leaf. These splits give zero further contribution at each survivor, by [interleaving](adaptive.md#1-a-stronger-game).

The result in the second case is the marked nine after $k$ split rounds and the extra red edge $z$, with Alice next. Label the center 0 and the positive leaves 1 through $k$, followed by the $k$ negative leaves and then the fresh leaves. Write `kij` when $z$ joins $i,j$, taking the smallest labels in each class. For example, 213 has two positive and two negative leaves and the extra red edge 13. The case 112 is the earlier game T9. Its triangle has scores two, two and zero.

## Verification

The [enumerator](stars17.py) checks every possible next red edge after the first blue spoke with fixed choices for Bob, the exact remaining graph, the current scores and the claimed withdrawals. These are counts at each stage separately.

| $k$ | Next stage | Two positives | Other cases, with counts |
| ---: | ---: | --- | --- |
| 1 | 7 | none | W × 15, 112 × 9, 123 × 21 |
| 2 | 5 | one open | 213 × 16, 234 × 18, 235 × 10 |
| 3 | 3 | three open | 314 × 21, 345 × 18, 347 × 3 |
| 4 | 1 | K401 × 6 | 415 × 24, 456 × 15 |

The three open moves in the third row are equivalent by a permutation of the positive leaves. For the numbered cases except 112 we use the [generator](make_preload.cpp) and [independent reader](replay_preload.cpp). Each takes the number as an argument and initializes a marked nine with the indicated split spokes and red edge. The earlier order-fifteen checker includes 112 in the mixed interruption after one spoke round.

```sh
sh check15.sh
sh check_preload.sh stored
sh check_stars17.sh
```

The last command checks the transitions, the remaining [stored proofs](certificates/split17), and a fresh search on the five-positive, five-negative game with center four. To regenerate all of the new strategies use `sh check_stars17.sh build`. Use C++17 with 128-bit integer support, assertions enabled, gzip and Python 3.

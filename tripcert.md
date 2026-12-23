# A positive singleton and a complete triangle

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider an even order and a single center $x$. Suppose the leaves have been paired, except for a singleton with a positive spoke. The spoke signs at partners are opposite, so $x$ scores one. The final leaf scores are odd. Use the [linked comparison](duel.md) with $F$ equal to maximum plus minimum on the leaves. A nonpositive value covers the center.

Label an ordinary pair $0,1$, the singleton $2$ and a second ordinary pair $3,4$. Give them spoke signs $+,-,+,+,-$ respectively. Red $01$ followed by blue $02$ and a red capture at $12$ gives all three members of $`T=\{0,1,2\}`$ score one if no other leaf edges touch them. It is natural to ask if we can keep this triangle together when comparing possible blue payments.

## Obstruction for permutations preserving T

Suppose before a payment that $T$ spans a fully occupied triangle and the sum of its scores is three. Assume the completed spokes are counted and the total score on all leaves is three. In each of two alternative plans take one blue payment. Then use an arbitrary permutation preserving $T$ as a set, a bijection of remaining edges and at most one prescribed sign as in [the two-payment test](allfour.md#comparing-different-fourth-payments).

No such test can bound the two largest linked entries by two. Indeed the total linked sum is two, with even coordinates, on at least three leaves. If the two largest entries sum to at most two, the maximum cannot be four or larger, since all other entries would be at most two minus that maximum, making the total nonpositive. Hence the only allowed vector has one two and all remaining entries zero.

Choose all unprescribed signs independently and uniformly. Each payment removes at most one unit from the score sum on $T$, leaving an initial linked sum there of at least four. A prescribed sign can reduce this expectation by at most one, since each available edge touches at most one member of $T$. This contradicts the required upper bound of two. In particular switching which triangle vertex is the fixed point does not suffice.

## Comparisons using one further pair

The following local certificates require Bob to start the leaf game **after** the indicated payments and with all spokes counted. Assume no other occupied edges meet the five displayed leaves and the exterior has a permutation preserving the occupied graph and reversing the exterior scores. Each row lists the initial leaf colors before any further payment. For the alternatives $g,h$ choose just one. In the last row there is no further payment.

| Red | Blue | $g$ | $h$ | Permutation | Redirections |
| --- | --- | --- | --- | --- | --- |
| 01 12 | 02 | 04 | 13 | 10423 | 14 to 12 |
| 01 12 14 | 02 03 | 04 | 13 | 10423 | none |
| 01 12 03 | 02 14 | 04 | 13 | 40123 | 24 to 12 |
| 01 34 | 02 12 | — | — | 13420 | 14 to 01, 13 to 12 |

Relabel the **second** board by the listed permutation in image order. In the first board prescribe the first redirected edge red if there is one. Match all common free edges identically after relabeling. The [test](tripcert.py) verifies the exact free sets, the initial linked scores and all unfixed signs. The only possible terminal sums have one two and all other entries zero. The [comparison argument](allfour.md#comparing-different-fourth-payments) therefore gives a winning plan.

In the first two rows, the permutation still exchanges $0,1$. Thus earlier ordinary crossings at this pair are also allowed if each such red edge has its usual partner image in blue and the exterior permutation is the original partner map.

In the second and third rows, if exactly one promised red spoke is still free, Bob may start the chosen game **immediately** with the corresponding payment unpaid, provided ordinary interruptions between each two pairs lie in one partner orbit. The earlier red edge in the orbit $03,14$ prevents Alice from taking either $04$ or $13$. Thus [virtual completion](doublemany.md#several-marked-pairs) applies. In the first row the payment need not be protected, so this timing extension is not justified there. The last row concerns a different branch with both $02,12$ blue and the second internal edge red. These local claims impose no assertion for unprotected future payments.

Run `python3 -B tripcert.py` to check the four rows.

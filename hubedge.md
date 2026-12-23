# An even-order strategy with one possible excluded edge

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In the [single-hub setting](hub.md) of [Erdős 778(iii)](https://www.erdosproblems.com/778), assume even order at least eight. The number of interruptions is now unrestricted. We give an online condition on one move, and three local ways to handle even that move.

**Theorem.** Bob can win provided Alice avoids one possible excluded interruption. There is at most one such edge over the whole play. All restrictions cease when the last spoke is taken.

Use [the even-order strategy](even_free.md), prioritizing the immediate payment on two new endpoints. The only possible exclusions are as follows.

1. When an interruption exhausts the last three pool leaves with red $ha$ and blue $ab$, flag $hb$.
2. When the last single pool leaf $q$ is used in $qv$ with $v$ already touched, flag $vv'$ once the mate $v'$ is determined. Before that, a potentially fixed interruption can be made nonfixed by choosing the block orientation as usual.

In either case the pool has been exhausted, so these events are mutually exclusive. The flag only matters on a legal interruption. The tables below allow the flagged move too when the indicated pattern is present.

## Away from the flagged edge

The [hub argument](hub.md#what-changes-in-the-one-repeat-proof) applies to all four-endpoint captures. There is at most one fixed interruption on an assigned ordinary pair. Whenever $vv'$ is such an interruption, $v$ the previously touched member is the hub and $v'$ cannot occur again.

If the positive fixed point $q$ is selected from the pool to handle $vv'$, then $vq$ is blue, and $v'q$ is protected. A second fixed interruption formed by exhausting the last two leaves is handled by the [shared-endpoint lemma](shared.md). Both of those last leaves become permanently unavailable to further interruptions, even while the hub can still make other moves.

If $q$ is the last single pool leaf used in $qw$, a doubly red orbit through $q$ is impossible. When $w$ was untouched its mate was touched. When $w$ was already touched it becomes the hub. More generally, as soon as $q$ is the hub, a double red orbit to an ordinary pair would repeat an already touched member of that pair. Any later fixed interruption on an assigned pair can therefore be corrected by the usual blue link to $q$, except on the pair of $w$ itself. This latter case either repeats both leaves or is flagged.

For the last three leaves both interpretations in [the earlier proof](even_free.md#the-last-three-leaves) still apply. In the first, the fixed point $a$ cannot have a doubly red orbit to $h,b$ since $ab$ is blue. In the second the fixed point $b$ cannot have one to $h,a$ for the same reason. Every exterior pair already had a touched member, so a doubly red orbit from either fixed point to such a pair would repeat two different vertices.

Any exterior fixed interruption $uu'$ again gets $au$ blue, where $u$ is the hub. Since $h,a$ are already touched they cannot be joined to $u,u'$ by another red edge. There is a small difference from the earlier proof. Red $bu$ could now have occurred before $uu'$ or may occur later. Its ordinary image is $hu'$ in the first interpretation and $bu'$ in the second. Neither of these conflicts with the corrections or their free images in the applicable interpretation. A red $bu'$ before $uu'$ would leave both members touched, and it is impossible afterwards. This verifies availability in both interpretations.

The timing and terminal comparisons are unchanged. At most $m-1$ interruptions are possible on $m$ leaves, so at least $\binom m2-2(m-1)$ moves remain for the comparison.

## Playing through a flag

In the second flag case set $0=v,1=v',4=q$. In the first case suppose the signs of $a,b$ have been settled. Set $0=h$, use the negative member of $a,b$ as $1$, and the positive member as $4$. Thus $0,1$ are opposite partners and $4$ is the positive fixed point in the old correspondence. In the second flag case $0$ may have either sign.

After the flagged move the triangle has red $01,04$ and blue $14$, allowing for blue targets still unpaid. The hub is $0$. The old correspondence pairs $2$ with $3$, and in the seven-leaf case $5$ with $6$. Require all of these local assignments and signs to be determined, except that in the second flag case the opposite signs on $0,1$ may still be undecided. The new permutation keeps this pair and the comparison works for both signs. Use one of the following patterns.

* On five leaves the additional red edge is $02$ and the additional blue target $13$. Leaf $2$ is negative and $3$ has no red incidence.
* On seven leaves the additional red edges are $02,35$ and the additional blue targets $13,26$. Leaf $5$ is negative and $6$ has no red incidence.

There are no other red incidences on these leaves except possibly additional edges from $0$ to the exterior. In particular every other red edge to the exterior is absent, since only $0$ can repeat. The blue targets other than the listed ones are ordinary images. Indeed no capture preceded the first repetition by the priority rule. A subsequent four-endpoint capture would require a red incidence at $1$ in addition to the triangle. Thus the blue edge $14$ and the other listed targets remain paid or available.

Immediately take $g$ in blue and change the correspondence on the displayed leaves by the permutation in the table. The first column gives the number of leaves and, for seven, the spoke sign at $2$. Read each permutation as the list of images of $0,1,\ldots$. Preserve every other correspondence. In particular $0,1$ still correspond to each other.

| Pattern | $g$ | Permutation | Prescribed redirection | Other redirection |
| --- | --- | --- | --- | --- |
| Five | $03$ | $10243$ | $02$ to $12$ with $+$ | None |
| Seven, negative | $03$ | $1043256$ | $04$ to $46$ with $-$ | $26$ to $12$ |
| Seven, positive | $12$ | $1024356$ | $14$ to $45$ with $-$ | $35$ to $03$ |

The new payment is free. Keep all earlier targets. In particular each future ordinary payment continues to be computed only for red moves outside the listed pattern. No earlier exterior target changes since its only possible local endpoint is $1$. All local leaves except the last untouched one are now touched. On five leaves this untouched leaf $3$ cannot be joined to the hub because $03$ is blue. On seven leaves $6$ may be joined to the hub, with image $16$. No other future interruption lies entirely in the displayed set. The only untouched local leaf can join an untouched exterior leaf in a matching edge. Its image has an exterior endpoint that has already been touched and is not the hub. All new images are thus protected, including those from the hub since they meet $1$. They avoid all redirections and earlier payments. Resolve exterior blocks and pay the remaining debts by the usual rules.

## Verification of the comparison

The local sum $c+p(c)$ after the correction is one on each of $0,1$ and zero elsewhere. For example, before the correction the scores ignoring the exterior ordinary images are
```math
 (x+3,-x-1,0,0,1)
 \quad\text{or}\quad
 (x+3,-x-1,y,-y,1,0,0),
```
where $x$ is the sign at $0$ and $y$ the sign at $2$. Subtract the incidences of $g$ and use the indicated permutation. Exterior contributions and all future ordinary images cancel.

As in [the two-board comparison](even_free.md#choosing-between-two-corrections), relabel a first copy by the permutation. Map its free moves to the identical moves of the second copy except for the redirections shown. Directly comparing the occupied edge sets proves this is a bijection. If Bob cannot win as first on the leaves, Red can win strictly as second and thus as first with a prescribed opening. A positive prescribed sign opens in red at the source, a negative sign at the destination in the other copy. Link the plays with opposite colors.

In the five-leaf case the linked sum is two at $0$. In the seven-leaf negative case the prescribed redirection leaves one at $1,6$ and the other transfers one point between them. In the positive case the corresponding two vertices are $0,5$. Thus in every case the largest two entries sum to two. The [comparison inequality](two_even.md) now forbids two strict red wins. This covers the center by odd parity.

## Checks

Run `python3 -B hubedge.py` with the earlier simulators. The [test](hubedge.py) checks all transitions to the comparison from each of three examples, including both signs of every unprescribed redirection. It also checks 1,500 sampled continuations of even orders eight through 24, including 61 uses of the five-leaf rule and 104 of the seven-leaf rules.

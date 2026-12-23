# An unrestricted star and a disjoint matching at even order

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem.** At every even order $n\ge8$ Bob wins the [single-center game](hub.md) when at most one leaf repeats in the red interruptions. The number of interruptions is unrestricted. Once the last spoke is taken all moves are unrestricted.

Use the initial red $xy$, blue $xz$, and the assignments of [the even-order proof](even_free.md). There are $m=n-1$ leaves. A leaf is touched when it has appeared in a red interruption. The first repeated leaf is called the hub. Once identified, it is the only one that can repeat. Until then an edge whose two ends are touched cannot be a new interruption. After identification, any edge with a touched nonhub endpoint is also protected.

## The two flags

We retain the [two possible flags](hubedge.md). They are mutually exclusive. In the first flag an interruption $ha$ uses two of the last three pool leaves. Take $ab$ blue, where $b$ is the third. The flagged edge is $hb$. In the second flag the final single positive pool leaf $q$ is used in $vq$ with $v$ already touched. The flagged edge is $vv'$ for its assigned mate $v'$. The flag is only of concern when legal.

After the flag label the hub $0$, its partner $1$, and the positive fixed point $2$. The triangle has red $01,02$ and blue $12$ with the blue possibly still owed in the second flag. The signs are $x,-x,1$ here, using $x$ for a sign in local calculations only. In the first flag $x=1$ and the negative member of $a,b$ is $1$. As in [the three-leaf rule](even_free.md#the-last-three-leaves), if the roles are still undecided and a different interruption reaches the triple, settle the split now with $a$ negative. If the flag itself occurs first, settle this split as the first available decision. In the second flag the roles are determined even if the split of $0,1$ has not yet been settled.

Apart from the changes below, keep the target rules from the earlier proof, including both interpretations of the triple, immediate special payments on fixed edges other than a flag and the shared-endpoint rule. If neither flag can occur any longer, these rules suffice. We explain why the different payment priority is legitimate.

## Assignments and captures

Resolve each newly ambiguous block on its creating turn by opening its undecided split in blue. The ordinary red edge in that block therefore has a definite image, and its two partner pairs have touched members. All other assigned ordinary pairs also have a touched member. In particular later red moves do not require retargeting on account of unresolved block choices.

Payments may now be delayed even on an interruption on two new leaves. An unpaid ordinary image captured in red on four distinct leaves is repaired by the other two cross edges, which are free. Indeed any prior red on either cross edge would repeat two different vertices, and an earlier ordinary blue there would require precisely such a red. Both repair targets have touched ends and are protected. A repaired pair cannot participate in a later fixed interruption, since both ends are touched. A later four-vertex capture cannot use a repaired pair either. The repairs preserve the occupied set and the signed cancellation of the four links. Captures through a singleton are ruled out as in [the single-flag proof](hubedge.md#away-from-the-flagged-edge), including its two interpretations of the last three leaves.

A flag cannot involve any earlier repair on the pair of its future hub. That would have touched its mate too. Thus the contacts of $0$ to exterior pairs are ordinary, with corresponding payments from $1$. A repair disjoint from the triangle uses four leaves already touched in a matching and contributes a complete set of four occupied links with zero signed contributions. In particular it cannot involve a pair having exactly one touched member or a pair with a hub contact in addition to an ordinary matching contact.

At a Bob turn following an interruption or a promised red spoke, whenever the signs are settled and all payments protected, start the usual virtual comparison immediately, before any possible flag still to come. Here and below a fixed-edge case with an immediate prescribed correction can just proceed by its original rule. If there are still unassigned pool leaves with decided signs, pair opposite signs and use the excess positive as singleton. There are exactly as many free promised red spokes as debts, so virtual completion is valid. The ordinary comparison or the single-correction comparison is already available in either interpretation before a flag. After a flag use one of the comparisons below instead.

## Priority before either flag threatens

At an ordinary discretionary Bob turn, settle two undecided signs if possible, opening a split or two undecided pool leaves in blue and promising the mate red. Use the normalization of the earlier proof, including promising a sole undecided pool leaf positive. Prioritize a new ambiguous block and then undecided assigned splits. On the first interruption if choosing an ordinary split, make its touched end negative. Continue to answer a red opening of an intact spoke split by its mate and an undecided pool spoke by another such spoke.

If all signs are settled either stop as above or pay an unprotected target. Give priority to unprotected images of hub contacts when the hub is known. In particular a pair of unpaid repair targets is never partly paid by this priority. Before a flag we will use a still unpaid matching image or such a pair of repair targets as a reserve. In a history permitting a flag, a matching edge here means an interruption disjoint from the hub and the eventual triangle.

There is one change of priority during a pure star. Use it once a hub has been identified and all interruptions so far contain it, while no flag is threatened yet.

* Settle the split of the hub first if it is undecided. Next settle the oldest other undecided **assigned** split, making the neighbor of the hub negative when it is the only touched end.
* If no assigned split needs settling, pay an unprotected positive-neighbor image if possible, otherwise any unprotected image. If no such image needs payment, keep resolving signs in the pool as necessary. When no signs remain to resolve, use the stopping rule.

Here an unprotected image in a pure star is a payment $v'u'$ for a contact $vu$ where both $v',u'$ are still untouched. At a new contact to the other member of the same pair both such images become protected. An immediate payment that is needed when no signs can be settled and an earlier rule has already taken effect uses its original timing.

## Why this leaves a reserve or a usable neighbor

Consider a history reaching the second flag threat $vq$ with $v'$ untouched.

In a pure star there is by then at most one unsettled assigned split, and it is not that of the hub. There are at least two prior interruptions, since the first assigned four leaves and $m\ge7$. Immediately after the first interruption at most one assigned split was left unsettled. If that split was at the hub, the first neighbor was made negative. Every subsequent star move assigns at most one new pair. On the second interruption the priority settles the hub's split if necessary, and thereafter leaves at most one unsettled assigned split. If present this split has only one touched member: a contact at its other member would have assigned no new pair and allowed it to be settled.

Moreover there is at most one unprotected hub image whose neighbor is already positive **or may still be positive**. To see the count, if the first interruption left no unsettled assigned split, its own image is the only initial possibility. A later newly assigned undecided pair is made negative immediately and an already positive contact can have one positive image paid at once. If the hub was left undecided, the first neighbor was negative, so settling the hub on the second turn can add at most one possible positive. If the first neighbor was left undecided, it is either settled by Alice, or made negative by Bob at the next opportunity. In the latter case give that older neighbor priority over a new split. This leaves at most the new neighbor as a possible positive. Thereafter use the same older-first rule. A red spoke choosing the sign of a pending neighbor only decides a possibility already counted. Taking the other end of a touched pair removes its unprotected image.

If any previous matching interruption occurs outside the star, the general priority instead leaves an unpaid matching image or a pair of unpaid repair targets until the signs have been settled. Indeed before identification of a hub this priority pays no ordinary image while signs are undecided. If a disjoint edge first occurs after identification, revert to the general priority on that very edge. Once all signs have been settled, if the hub is known pay unprotected hub images before paying the last matching reserve. If the hub is identified only after such earlier payments, just one previous red edge was incident to it, and at most one earlier hub image can still be outstanding. Each new hub interruption can then be answered by paying a hub image. Thus in this case too, when there is no matching reserve, all signs have been settled and at most one unprotected hub image remains.

## At the second threat, before the flag

Number $v,v',q$ by $0,1,2$. On $02$ red include $12$ among the blue targets. It is protected. If necessary, settle signs as before, and then pay unprotected images until only one remains, retaining a matching image in preference to a hub image. Stop virtually with zero unprotected images. With exactly one unprotected image and settled signs, stop virtually by replacing that image with the protected alternatives in rows A, B or C of the table below. This includes stopping on the turn of $02$ itself.

If a new matching interruption occurs before this stop, its two endpoints are untouched and assigned. Both partners are already touched. Its image is therefore protected or it is a capture, giving two protected repair targets. A new hub move to an ordinary pair likewise reaches the mate of a touched member, so its image is protected. In particular no new unprotected image can arise here. If an interruption makes the flag impossible, use the earlier rules instead.

Suppose the flag arrives before the stop. With a matching reserve keep one until the post-flag comparison. Without a reserve the preceding count forces at least one negative neighbor with untouched partner. Indeed an unsettled last split is made negative at $02$, and the other way to continue beyond a discretionary Bob turn is to have at least two unprotected images, at most one of them positive. The status of that neighbor persists to the very next red choice. If the choice is not yet the flag, repeat the test at the next Bob turn.

## At the first threat

Use the immediate $ab$ payment described above. If signs remain unsettled, resolve them by the usual priority. If all are settled, stop virtually as soon as possible and otherwise pay unprotected images. If $hb$ arrives, $h$ is the only hub. Any earlier hub contact to another pair already gives a member of that pair joined to $h$ and the other member in a matching edge: every ordinary pair already had a touched member before the triple was formed. Such a pair works by [the two-contact rows](flagmore.md#the-two-payments).

Otherwise the exterior has only a matching. If there is no outstanding matching reserve, some exterior pair must have exactly one touched member. To see this, the interruption making every exterior leaf touched would either create a protected image or a pair of protected repair targets. At that time its endpoints were already assigned, because an assignment would leave a new untouched partner. Its targets cannot have been paid by our priority. If the last touch comes after the triple is formed, the same reasoning applies. Before the triple no pure-star change of priority could have occurred, since the hub $h$ was in the pool. At least one exterior pair exists since $m\ge7$.

In the absence of a reserve the signs on the exterior are already settled. Before the triple the general priority would not have paid even the first matching image while any sign was undecided. If the sole touch of a chosen exterior pair is negative, use [the negative-tail rows](flagmore.md#the-two-payments). If it is positive, use row F below. In this last case there is no contact from the hub to the exterior, and $x=1$.

## After a flag with a reserve

Resolve all remaining signs before making any more payments, and then pay any remaining unprotected images except a selected matching image. The correction for the flag itself is still unspecified. No newly created target can be unprotected now. If the chosen image is captured, keep the two protected repair targets instead. Thus at the stopping time we can change either two payments by row D, or three by row E. There is no need to change any paid target. In each of the other branches requiring a comparison after a flag the signs are already settled, and any unprotected matching image would itself be a reserve. Every hub image is now protected since $1$ is touched.

## Local comparisons

The first two rows use signs $x,-x,1,y,-y$ on $0$ through $4$. In the other rows append $z,-z$ on $5,6$. Give $y$ the listed value when specified. All variables not fixed in a row may be either sign. Count the blue targets in the Counted blue column, then choose just one of the two proposed payment sets. Relabel the second board in the displayed image order, retaining the old involution outside. The first redirection is prescribed positive and all other common free moves are linked identically.

| Row | Red | Counted blue | $y$ | First payments | Second payments | Permutation | Redirections |
| --- | --- | --- | --- | --- | --- | --- | --- |
| A | 02 03 | 12 | + | 24 | 13 | 10243 | 04 to 03, 14 to 24 |
| B | 02 03 | 12 | − | 13 | 13 | 10324 | none |
| C | 02 45 | 12 | either | 23 | 04 | 1024365 | 13 to 45, 36 to 23 |
| D | 01 02 45 | 12 | either | 16 23 | 05 16 | 1024365 | 36 to 23, 05 to 45 |
| E | 01 02 45 36 | 12 | either | 24 15 03 | 04 15 06 | 1024365 | 13 to 24, 06 to 03 |
| F | 01 02 45 | 12 36 | − | 24 | 23 | 1420365 | 05 to 01, 14 to 45 |

Rows A and B have an unpaid image $14$ with $4$ untouched. In C and D the unpaid matching image is $36$. In E it was captured. In F the positive member $4$ alone is touched, $x=1$, and $5$ can belong to a longer chain.

Every listed payment is available and meets a touched nonhub leaf. All omitted occupied moves are ordinary or repaired orbits contributing zero to the linked sum. In A and B the only possible additional incidences on the displayed leaves connect $0,1$ to the exterior. In C and D there can be other contacts on $3,6$, but any additional hub contact is to $3$ or $6$, with blue image $14$ or $15$ respectively. None of these uses the proposed payments or redirections. In E all four matching endpoints are already touched. In F only the pair $5,6$ can have additional contacts. All the indicated extensions preserve the affected ordinary orbits.

The [reader](allhub.py) checks the occupied sets, legality, protection and all signs. With either sign on any unprescribed redirection, the two linked score vectors add to a single two and zeros elsewhere. Hence [the argument comparing alternative payments](allfour.md#comparing-different-fourth-payments) gives a winning plan with Bob first after virtual completion. The last spoke and the center score are covered by the usual timing and parity arguments. This proves the theorem.

## Verification

Run the following local checks using Python 3.10 or later.

```sh
python3 -B flagmore.py
python3 -B allhub.py
python3 -B allhub_time.py
```

The first two check the four earlier comparisons and the six rows here, respectively. The [timing examples](allhub_time.py) explore 11,311 states at order eight and sample 1,000 trajectories at each even order from eight through 22. They stop as soon as the flag is impossible or a comparison can start. At order eight the tests encounter rows A, B, D, E and F. Some larger samples also exercise C. The proof for all orders uses the arguments above independently of this simulation.

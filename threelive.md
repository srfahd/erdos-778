# Three active partner edges and no protection of the blue replies

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

For [Erdős 778(iii)](https://www.erdosproblems.com/778), use the [two-center game](doublemany.md) with $m=n-2$ leaves and any pairing $p$ of these leaves, fixing one leaf if $m$ is odd. The centers are the endpoints of Alice's first edge, and their other incident edges are the spokes. A red edge between leaves while a spoke is free is an interruption. It is **internal** if it joins partners, **ordinary** otherwise.

**Theorem.** For $n\ge8$, Bob wins under the following two conditions.

1. For each two distinct nonsingleton pairs, the ordinary interruptions joining them are contained in a single orbit under $p$.
2. There are at most two internal interruptions played when exactly one spoke remains free.

The number of earlier internal interruptions is arbitrary. No restriction is placed on interruptions joining two already marked pairs beyond condition 1. In particular Alice may try to take any unpaid target. The singleton is unrestricted, as is all play once the spokes are full.

**Alternative.** With condition 1 and at most three internal interruptions in total there is no condition on their timing. In fact a single policy handles either timing hypothesis by delaying the internal payments until the [one-spoke phase](lastmany.md). We give a second, immediate policy for the alternative as well.

## Which pairs remain active

Use [the grouped payments](lastmany.md) through the point where Bob is to pay, no intact spoke pair remains and all previously grouped payments have been made. With no loose pair Bob already starts the comparison. Otherwise one internal red edge is loose and one red spoke remains. Pay the loose edge by the rule below. Only two new internal edges can follow under the second condition. Under the alternative the loose edge is already one of the three. Either way at most three edges ever need handling in this phase.

For the immediate policy simply pay every interruption at once starting with the first. Split the spokes by the [ordinary two-center rule](doublehub.md). This also makes the last spoke red, with Bob starting the remaining leaf game.

Call a pair marked when its internal edge is red, and active until canceled. For a leaf $a$ let $a'=p(a)$ and write $P(e)$ for the partner image of edge $e$. A cancellation consists of two marked pairs and a whole blue orbit of two links between them. Its net contribution to the scores plus their partner images is zero. Keep the cancellations already made by grouping.

Ordinary moves always get their images, except when the image is already a blue correction $g$. Then the ordinary move is a **capture**. Remove $g$ from the list of corrections. It is now the image of the new red move. Pay one new blue move as specified below. Only listed corrections have a free image, so these exhaust the possibilities. The following descriptions may rename the pairs and their endpoints.

* **One active pair** $A=aa'$. Take $g=aw$ to a different nonsingleton pair $W$, using an intact orbit. After a capture of $g$ do this again. Between $A$ and any other nonsingleton pair at most one orbit has received ordinary red play and neither has been used for cancellation between these two pairs. The argument also works when $W$ belongs to an earlier cancellation with another pair.
* **Two active pairs.** On the new internal edge $B=bb'$ with $W=B$, take $P(g)$, canceling $A,B$. Otherwise keep $g$ and take $f=a'b$ in an intact orbit. One exists by condition 1, since both orbits between $A,B$ contain one link at $a'$. If $f$ is captured renew it by the same rule, using the other orbit. If $g$ is captured complete the orbit of $f$, canceling $A,B$.
* **Three active pairs.** On the new internal edge $C=cc'$ take $h=b'c$ in an intact orbit, choosing the name $c$ accordingly. This exists by the same argument. The corrections are now $g=aw$, $f=a'b$, $h=b'c$. Both possibilities $W=C$ and $W\ne C$ are allowed. There is no prescribed orientation of $c$.

After reaching three, the only new payments required are on captures.

* If $h$ is captured, renew it on the other orbit, interchanging $c,c'$. Condition 1 ensures this orbit is still intact.
* If $g$ or $f$ is captured, **complete the orbit of $h$**. This cancels $B,C$. The surviving correction, respectively $f$ or $g$, goes from $A$ to a different pair. This is precisely the one-active-pair case. In particular a capture of the middle link does not require joining the two parts of the path again.

The rule even works when the last bound on the number of internal interruptions is replaced by a condition on play. Each time the list reaches three active pairs, there can be no further internal interruption until it is shortened. The rule only requires this restriction during the immediate payment phase.

## Comparison

With up to two active pairs, or three with $w\ne c$, use [the linked sums](doublethree.md#comparing-the-two-plays). The earlier proof uses only the listed corrections, their free images and the contributions at the active pairs. It allows $w=c'$ as well as an outside pair. Neither canceled groups nor ordinary orbits affect these calculations.

For the additional orientation $w=c$, the corrections read $ac,a'b,b'c$. The scores plus their partner images are zero. In the notation of the earlier proof use
```math
P(g)\to g,\quad P(f)\to h,\quad P(h)\to f.
```
These arrows match every exceptional free image to a different target, meaning $u\to v$ matches $u$ to the free edge $P(v)$ in the second play. Everywhere else use $P$. Prescribe the first red opening at $P(g)$. Writing vertices for unit vectors, the linked sum is
```math
 a'+c'-a-c \ \pm (a-c)\ \pm (c'-a').
```
The first sign leaves one negative entry of minus two among $a,c$, and the second leaves one positive entry of two among $a',c'$. The sum of the two largest entries is two.

Hence Bob can force a nonpositive maximum plus minimum on the leaves. The [same free move count and last exchange](doublemany.md#leaf-comparisons) apply here. In particular with $m$ odd and $r=\lfloor m/2\rfloor$ there remain at least $r(r-2)\ge3$ free moves. This covers the two centers as well.

## Checks

Run `python3 -B lastmany.py` for the first phase and `python3 -B threelive.py` for the [local checks](threelive.py). The latter uses four pairs to represent all possible roles, including a separate pair at the end of the first link. Ordinary complete orbits can be deleted from either comparison board. Their only role in choosing the next correction is to block at most one orbit between the two relevant pairs.

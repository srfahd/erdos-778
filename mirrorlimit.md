# A limit on mirroring before the first internal interruption

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [two-center setup](duel.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The opening red edge is $xy$, the $m=n-2$ leaves have any fixed pairing with one singleton allowed, and $p$ exchanges partners. An interruption is red play among leaves before the spokes at $x,y$ are full. It is internal when it joins partners.

**Proposition.** For every $n\ge8$, Alice can beat any policy that follows these rules until the first internal interruption.

* Use the two-center spoke rule with any initial opening in blue.
* Answer each ordinary interruption $e$ immediately by $p(e)$.

Even if Bob plays arbitrarily from the first internal interruption onward, Alice wins strictly. She uses exactly one internal interruption. Every interruption occurs when just one spoke is free. This shows a restriction on extending the two-play argument. It gives no Alice win against unrestricted Bob.

## Occupying two orbits

Write $r=\lfloor m/2\rfloor$. Leave the mate $S$ of Bob's first blue spoke untouched. Count $S$ provisionally as red. Alice will open all other spoke pairs, receiving their mates in blue, before any interruption. Choose a pair $A$ avoiding the leaf of $S$. On $A$ she can obtain spoke contributions $2,-2$ by choosing the same leaf twice. On every other pair she can obtain zero on both leaves, including the pair of $S$ if it has one. On pairs avoiding $S$ she can alternatively obtain either order of $2,-2$. At the singleton, if present, the two spokes always cancel.

Consider the four links between any two nonsingleton pairs. Alice can play two red edges with a common endpoint in either chosen pair, since they are in different orbits. Bob's prescribed replies give the other two in blue. The contribution at the chosen pair is $2,-2$ in either desired order and it is zero at the other pair.

Make these choices for every two pairs, assigning no contribution to $A$. At the pair of $S$, when present, arrange an even number of contributions. This is possible since there is a third pair. The link block with $A$ contributes there, and one other block can also be assigned there, with the rest assigned elsewhere. At each pair alternate the orientations of all contributions assigned to it, giving either zero or one net contribution $2,-2$. On each pair other than $A$ choose the spokes to cancel this net contribution. All choices can be made before opening the remaining spoke pairs.

Thus after these links the scores are $2,-2$ on $A$ and zero elsewhere, with $S$ counted red. If there is a singleton, occupy all its links too. The two links from each pair to the singleton are one ordinary orbit and can give $1,-1$ in either order on that pair and zero at the singleton. Choose the order at $A$ to reinforce its signs.

## One internal edge

Alice now takes the internal edge of $A$ in red. Only $S$ and the internal edges of the other pairs remain. These have no endpoint in $A$. Put $\delta=m-2r$, either zero or one. The final scores on $A$ are
```math
 3+\delta,\qquad -1-\delta .
```
Each other nonsingleton pair has provisional scores zero or $1,-1$ according to $\delta$. Its internal edge costs at worst one at each endpoint. Alice takes $S$ immediately if Bob leaves it free. If he takes $S$ blue, she takes the internal edge of the pair at its leaf, if any, in red. This offsets one of the two units lost at that leaf. A singleton with $S$ blue has score minus two. The centers also have scores at least $-1-\delta$, since they start provisionally at $1,1$ or $2,0$ in either order.

Hence the minimum on the entire board is at least $-1-\delta$. Alice wins by at least one in maximum degree. Any further red leaf move occurs after the last spoke.

## The odd-order single-center version

The same obstruction applies to the [odd-order opening](duelodd.md) for odd $n\ge11$. Here $xy,yt$ are the first red and blue moves, $U$ is the even set of $n-3$ remaining vertices, and $S=xt$ is promised red. Assume Bob also follows the separation of $yu,tu$ until the first internal interruption in $U$. Alice plays all those pairs first, taking half her moves at $y$ and half at $t$, obtaining provisional scores zero at each and contributing zero to every vertex of $U$.

Use all the four-link blocks within $U$ as above. This time assign exactly one block to $A$. At other pairs arrange a net zero or a single net $2,-2$. For the spokes at $x$ use opposite signs on each pair, reinforcing the signs at $A$ and opposing any nonzero net contribution elsewhere. This gives scores $3,-3$ at $A$ and opposite units in each other pair. Alice then plays the internal edge of $A$. Its final scores are $4,-2$. Only the internal edges of other pairs and $S$ remain. All other scores stay at least minus two even if Bob takes $S$. If he does not, Alice takes it immediately, so again only one internal interruption was needed.

## Check

Run `python3 -B mirrorlimit.py`. The [test](mirrorlimit.py) constructs both sequences and checks every first blue response after the internal interruption, charging every remaining move to blue after Alice's next reply. It tests 32,936 responses for two centers at orders eight through 48, including every initial blue spoke for one canonical pairing, and 270 responses for the single-center rule at odd orders eleven through 49.

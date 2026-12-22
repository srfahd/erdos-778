# Two early spokes in arbitrary order

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem for [Erdős 778(iii)](https://www.erdosproblems.com/778).** For every $n\ge4$, Bob can prescribe any first blue edge disjoint from Alice's opening $xy$ and win all plays where at most two red edges at $x$ or $y$ occur while a leaf edge is still free. After the last leaf edge, Alice may play arbitrarily.

For $n=4$ the blue opening already fills the clique on the two leaves, so [the ordinary core-first result](corefirst.md) applies. Assume $n\ge5$.

Call the other $m=n-2$ vertices leaves. Their clique, with $M=\binom m2$ edges, is the core. Call the two spokes at one leaf its row. Use [the core strategy](corefirst.md#1-breaking-ties-on-the-core), responding to a first early spoke by completing its row. If there is no second early spoke we have the [one-spoke theorem](early.md). Let $i$ be the first early leaf and assume a second early spoke is played at leaf $j$.

## Odd M

Defer the response until the end of the core. When Alice takes her second early spoke, Bob takes any spare core edge, keeping it free in his simulation. From then on Alice has to play in the core until it fills. Feed each move to the simulation. If the simulated reply is the spare, replace it by any free core edge and mark this new spare free in the simulation. Immediately before the interruption it was Alice's turn on an even number of free core edges. After the spare move it is her turn on an odd number. Thus Alice fills the actual core. Finish the simulation with the last extra edge in blue. The actual and simulated core colorings are identical.

Now Bob is to move. The spoke position equals the position with only the first early row completed, followed by Alice opening the remaining spokes with her actual second early move. Indeed $M$ odd means Alice would start that phase. Apply the [one-spoke finish](early.md) after that first move. It is valid for this choice even though Alice made it earlier.

## Even M

Bob answers Alice's second early spoke at the **same center**, using a fresh leaf $k$. This exists since $m\ge3$. The core play continues normally, and Bob starts the final spoke phase. Write $c$ for the final core scores, $t=-\min c$. Then $t\ge1$, the scores sum to zero, none exceeds $t$, and at most as many equal $t$ as $-t$. Call the two centers $X,Y$, with $X$ the center of the second early red spoke. The two center scores are $2,0$ in some order. The scores on $i,j,k$ are respectively $c_i,c_j+1,c_k-1$. The only remaining spokes at these leaves are $Yj,Yk$.

### Small core scores

If $t$ is one or two the core counts at $+t,-t$ agree. Among the full unused rows match opposite nonzero scores as often as possible. Pair off zeros, if any, leaving at most one. For each match, split the two spokes at $X$ and the two at $Y$ separately. These splits give each matched pair sum zero and leave the centers unchanged.

For $a,b,c'$ equal to the original core scores at $i,j,k$, the unmatched full rows have
```math
 l-h=(a+b+c')/t
```
where $l,h$ count the remaining negative and positive extremes, with at least one of $l,h$ zero. There is also one zero if $t=2$ and $l+h$ is odd, by parity of $m-3$. The [finite check](early2.py) on this residual board considers all $8+27$ triples and both orientations of the center scores, allowing even triples impossible on small boards. It proves Bob wins moving first with these rows and the two remaining $Y$ spokes. All removed splits can be interleaved by immediate replies, since the residual game has even length.

### Larger core scores

Assume $t\ge3$. Split $Yj,Yk$ together. We call this the special split. If Bob opens it he takes $Yj$, so both leaves keep their core scores. If he leaves its orientation open then $k$ cannot increase and $j$ may increase by two. We will permit this only if $c_j\le t-2$.

In the full unused rows, match a maximum of score $t$ with a minimum of score $-t$ as often as possible. On a matched pair split separately at each center, preserving the pair sum zero. Split each unmatched maximum in its own row, keeping it unchanged. If a minimum must be protected separately, set it aside before matching and split its row individually too. Call the number of these individual rows $g$. Pair the remaining rows arbitrarily, splitting by center, except for a possible last odd row which is split by itself. Every leaf outside the matched opposite pairs finishes at most $t$ since all scores have common parity.

* Suppose $i$ or $k$ is a minimum. This ensures a score of at most $-t$ regardless of the orientation of the special split. There is no need to protect a further minimum. We have $g\le3$ because at most three minima were removed before matching. If $c_j=t$, we even have $g\le1$, since among the three removed rows there are at most two minima and at least one maximum. In this last case Bob opens the special split.
* Suppose neither $i$ nor $k$ is a minimum, but $j$ is. Bob opens the special split, preserving that minimum. Here $g\le1$ because at most one minimum was removed.
* If none of the three is a minimum, protect one minimum in the full rows by splitting its row individually. Thus $g\le2$. If $c_j=t$ then $g=1$ since a maximum was removed, and Bob opens the special split.

When $g\ge2$ Bob is free to open an individual row, choosing a blue spoke at the center whose score is two. When $g\le1$ he can always open the special split. These choices secure every required upper bound and at least one score at most $-t$.

Let $G$ count all individually split rows, now including the possible last odd row. If $g\ge2$, then $G\le4$ and each center ends at most $G$, since the initial two is offset by the choice of the opening. If $g\le1$ then $G\le2$ and both centers end at most four as well. If $t=3$ parity lowers the bound to three. Thus the guaranteed minimum covers the centers and all leaves outside matched opposite pairs. Each such pair covers itself, proving the result.

Run `python3 -B early2.py` with assertions enabled. The [independent pairing check](early2pairs.py) also finds a partition and a prescribed blue opening for each of the 70 residual boards. It checks all 278 orientations of the other pairs in these plans. Run `python3 -B early2pairs.py`.

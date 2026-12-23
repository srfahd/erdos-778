# Two outside moves after the first leaf edge

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [positive interruption positions](lowstar.md) $R_2,R_3$ on eleven vertices for [Erdős 778(iii)](https://www.erdosproblems.com/778). The next player is Alice. Suppose her next move $f$ is between leaves. Bob can choose **any** two negative leaves $u,v$ missing $f$ and take $uv$ in blue. There are at least four negatives before $f$.

Call the other nine vertices the core, including the center. Each leaf $z$ in the core has a row $uz,vz$. The center has no such row. Call a move inside the core an outside move, including a spoke. Write $g$ for the first red outside move after $f$, if there is one.

**Proposition.** Bob has a policy under which a strict win for Alice can occur only if all eight rows have split exactly and $u,v$ finish at $-2,-2$. At that moment either

* only $f$ has been played in the core beyond the initial position, or
* in addition to $f$, Alice has played $g$. If $f,g$ both meet the same endpoint of the original red edge between positives, there may also be up to two split pairs of edges incident to that endpoint.

In particular Bob wins with unrestricted subsequent play if both red moves immediately after $uv$ miss $u,v$. The same policy handles arbitrarily interleaved red moves on rows until the stated exception. No timing hypothesis involving the last spoke is needed.

## Initial margins on the core

Write $k=2,3$ for the stage. Before counting $f$, the core has center score two, two leaves at two joined in red, $k-2$ other positives of score one, $k$ negatives of score minus one and $8-2k$ fresh leaves at zero. The $2k$ spokes to the decided leaves and the edge between the two leaves at two are unavailable. Give each vertex $z$ capacity $4-d_z$ where $d_z$ is its score. For each nonempty set $X$ of core vertices define
```math
 M(X)=\sum_{z\in X}(4-d_z)-|E(X)|,
```
counting the available edges internal to $X$.

The full margin is $2k-3$, hence one or three. Singleton margins are at least two, with equality only at the center and the two leaves at two. All other margins are at least three. For sets of two or three use the capacity bound two at each vertex. For four the sum of scores is at most seven. For five through eight let $q=9-|X|$. Removing a vertex from the full set increases the margin by its original free degree minus its capacity. This difference is at least two except at the center for $k=3$, where it is zero but the full margin is three. Removing all $q$ vertices therefore leaves margin at least
```math
 1+2q-\binom q2\ge3.
```

Any red move on the core lowers the margin by exactly one for every set it meets, and has no effect on other sets. A blue move only increases margins, by three on the full set. Taking a row entirely in blue increases each margin containing that leaf by two. Splitting a row preserves every margin.

Nonnegative margins certify an upper bound of four with Alice next. By Hall's criterion assign every free edge to an endpoint using these capacities. The condition for an edge family follows by considering the set of its endpoints. At each vertex pair the edges incident to it that are assigned to their other endpoints, leaving at most one unpaired. Bob secures at least one edge per pair. Its assigned edges can cost at most the capacity, and if an odd leftover is needed then the capacity has at least one unused unit, by final degree parity. This is the [ordinary fixed-target criterion](fifteen.md).

## Opening a row in blue

As long as Alice opens untouched rows, answer by their mates. On $g$, if any rows remain, Bob opens a row in blue. If $f,g$ both meet one of the initial positive endpoints and its row is untouched, open that row. Otherwise use any remaining row. While Alice opens other rows, split them as usual. If she takes the mate of the row Bob opened, he opens another row if possible. In this way there is always one pending mate until the rows fill or $h$ occurs.

There is one additional rule when $f,g$ both meet the same initial red endpoint $a$ and its row has already split. The row may have been split earlier or by Alice taking its pending mate. Now $a$ has score four and exactly four free edges in the core. Reserve these four edges in two pairs, answering one by the other. Ignore all play on these two pairs in the timing above. Let $h$ be the next red outside move after $g$ apart from any reserved pairs.

On $h$ with a mate pending, take that mate in blue. The one wholly blue row and all the splits, including by reservation every other unused row, give a final sum at most $-6$ on $u,v$. At least one of them is at most minus four by evenness of final scores. A higher score in this pair is covered by the other member.

Without a reservation at $a$, every nonsingleton margin stays nonnegative after $f,g,h$ and the wholly blue row. A singleton margin could be negative only if its vertex initially had score two and all three edges meet it. The center is excluded since $f$ is between leaves. The wholly blue row must then be at the common endpoint by the opening rule, so this margin is nonnegative too.

With a reservation, the pairs at $a$ secure its ceiling four. In the other eight vertices charge each of the four reserved edges as red. For any nonempty set $X$ of these vertices the margin after $f,g$ and these charges equals
```math
 M(X\cup\{a\})-2.
```
Indeed $f,g$ and the four reserved edges are all six original core edges available at $a$, so every neighbor loses one unit and the original capacity at $a$ was two. This margin is at least one for proper sets, and at least minus one for the full set of eight. Thus $h$ and the wholly blue row again suffice, since this row is off $a$.

In both cases interleave the Hall pairs with all other splits by the [spare move rule](adaptive.md#1-a-stronger-game).

## If the rows fill first

If all rows split, the sum on $u,v$ is $-4$. Unless both finish at minus two, evenness gives a score at most minus four as before. If no $g$ occurred, $f$ alone leaves every core margin nonnegative. If $g$ occurred, Bob has just had his last pending mate taken in red. He may take any free core edge. Only the full margin could have been negative after $f,g$, and the extra blue edge repairs it. If there is a reservation, use the same eight-vertex calculation instead. Its only possibly negative margin is again the one on the full set. There are at least 23 free edges even off the reserved vertex. The core upper bound four again suffices.

## Check

Run `python3 -B pendingrow.py` for the [finite check](pendingrow.py). It computes the initial margins, constructs all triples $f,g,h$ of distinct legal core edges with $f$ between leaves and tests every possible choice of the wholly blue row. It also checks the margins under reservation and after row exhaustion. The proof uses only the displayed margin bounds and turn counts.

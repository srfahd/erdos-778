# Opening an orbit in a remaining matching

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [last-orbit setup](premirror.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). There is one promised spoke $S$, every earlier interruption has been ordinary and Bob has mirrored each of them. On the leaves draw one vertex per partner pair, with an additional vertex for a singleton when present. Draw one edge per unused ordinary orbit. The two possible edges between two partner pairs count separately.

**Proposition.** Suppose this graph is a matching and Alice now plays an ordinary edge $e$. Bob wins with no further restriction. This holds both for two centers at orders at least eight and for the [odd-order single-center version](duelodd.md) at orders at least eleven.

Here the matching includes the orbit Alice opens. We give an obstruction to checking the condition only after deleting that orbit.

## Scores and splits

Write $h=p(e)$. Count $S$ red and $h$ blue provisionally. At each partner pair $i$ the scores are opposite, of magnitude $U_i$. Call a pair isolated if it meets no remaining ordinary orbit **after** deleting the orbit of $e$. Set
```math
 r_i=0 \text{ for isolated pairs},\qquad r_i=1 \text{ otherwise},\qquad
 W=\max_i(U_i+r_i).
```
The endpoints of $h$ belong to isolated pairs or to a singleton with no remaining links. A maximum pair means one with $U_i+r_i=W$. The internal edge is still free in every pair.

All $U_i+r_i$ have the same parity by final degree parity after excluding the internal edge. They are even for two centers with an even number of leaves and odd otherwise. In the first case the center bound is one and in the second it is two. In particular $W+1$ covers the centers. The separated vertices in the single-center version cover one another. All promises, splits and concessions below use the [spare move rule](adaptive.md#1-a-stronger-game), so extra blue moves only help.

Consider a remaining ordinary orbit as a block with its incident pairs and their internal edges. Distinct blocks use disjoint pairs. If $W\ge2$, the following splits in each block guarantee all its scores at most $W-1$ or provide a score at most $-W-1$. No score there exceeds $W+1$ even without splits. A singleton starts at zero and gets at most two, which is at most $W-1$ whenever present since then $W$ is odd.

* A block containing no maximum pair needs no split.
* In a block with just one maximum pair, split its internal edge with the link at its higher endpoint. The high score becomes $W-1$ and the low score is at most $-W+3\le W-1$. If the other link is blue the low score is at most $-W+1$. Keep this other link available as a possible witness.
* Suppose both pairs are maximum. If the two high endpoints are linked, split the two links and also split the two internal edges. With the low link blue we get a score $-W-1$ in the pair with blue internal edge. With the high link blue the upper bound is $W-1$ and that pair gives a score $-W+1$. If the two high endpoints are on different links, split each internal edge with its high link. Both highs finish at $W-1$. Since the sum of the four scores is zero, one low is at most $-W+1$.

## Choosing the first blue move

If two isolated pairs are maximum, take $h$ blue and on the next turn secure the internal edge of one of them. The resulting score $-W-1$ suffices.

Suppose exactly one isolated pair $A$ is maximum. Take its internal edge blue. If $h$ misses $A$, count $h$ red. Its two endpoints rise by two over the provisional scores but still finish at most $W+1$, since each isolated pair off $A$ has magnitude at most $W-2$. The pair $A$ supplies $-W-1$.

If $h$ joins $A$ to another pair $B$, split $h$ with the internal edge of $B$. If $h$ joins $A$ to a singleton, allow $h$ to be red. With $h$ blue a score $-W-1$ at $A$ suffices. With $h$ red the scores on $A$ sum to zero and one is at most $-W+1$. The other isolated pairs have upper bound $W-1$, including $B$ with its internal edge blue when present. Use the block splits above. Unless a block provides $-W-1$, all remaining scores off $A$ are at most $W-1$, including the centers when $W\ge2$.

The exception $W=1$ here forces $h$ to meet a singleton since every isolated pair has odd magnitude. All other pairs are in two-pair blocks and have magnitude zero. There is at least one such block. Split its two links and its two internal edges. The pair with blue internal edge supplies minus two, covering every score. The possibility $W=0$ was already handled by two isolated maxima.

Finally suppose **no** isolated pair is maximum. There is an isolated pair at $h$, so $W\ge2$. Plan to take $h$ blue and use all the block splits. This works whenever some block contains two maximum pairs, since it guarantees a score at most $-W+1$ even when no block provides $-W-1$.

Otherwise each maximum pair gives one possible witness link as above. Add the internal edge of each isolated pair of magnitude $W-2$ to this list. Each listed edge, if blue, gives a score at most $-W+1$. If there are at least two, split two of them and take $h$ blue as planned.

If the list has size one, there is a unique maximum pair. Take its internal edge blue **in place of** $h$. Its higher endpoint finishes at most $W-1$ and its lower endpoint at most $-W+1$. Every other pair has upper bound $W-1$ even counting all its remaining edges red. Indeed each isolated pair at $h$ has magnitude at most $W-4$, so can afford the extra two from conceding $h$. This finishes the proof.

## A matching one move too late

For every order at least ten in the two-center setup and every odd order at least eleven in the single-center setup, there are histories with the following properties. Bob follows the mirror rule up to the new red $e$, and deleting the orbit of $e$ leaves just one ordinary orbit. Yet **every** blue response to $e$ loses. In particular if Bob mirrors $e$, Alice can make her first internal interruption with that one orbit still free.

Use leaf pairs $01,23,45,67$ and possibly more. In the two-center setup arrange by naming that the last spoke $S$, the mate of Bob's first blue spoke, is at 6 or at a singleton. Leave $S$ free. On $0,2,4,6$ arrange provisional spoke scores $0,-2,-2,0$ and opposite signs at partners by opening the other spoke pairs. In the single-center setup use $1,-1,-1,1$ instead, with $S=xt$ and the edges at $y,t$ already split evenly as in the [earlier obstruction](mirrorlimit.md#the-odd-order-single-center-version).

Use the following ordinary red edges, each answered by its blue partner image.
```math
 02,04,05,16,17,26,27,46,47,24.
```
For each additional pair consider its four-link blocks with all earlier pairs in the list. In each such block play two red edges with a common endpoint **in the additional pair**, alternating this endpoint from block to block. Thus the earlier pairs get zero. In the new pair cancel the resulting zero or opposite twos by its spoke choices in the two-center version, or leave opposite units in the single-center version. These choices can be made before any interruptions. If there is a singleton, play all links to it as well, choosing red at the first member of each pair.

Now take $e=03$. Put $\delta=0$ for two centers with an even number of leaves and $\delta=1$ otherwise. Provisionally counting $h=12$ blue, the scores on $0$ through $5$ are
```math
 (2+\delta,-2-\delta,1+\delta,-1-\delta,1+\delta,-1-\delta).
```
The only other ordinary orbit is $25,34$. Alice responds to Bob using the three splits
```math
 \{12,01\},\qquad \{25,45\},\qquad \{34,23\}.
```
With one red and one blue in each, the low endpoints $1,3,5$ all finish at $-1-\delta$. The other three scores are at least $-1+\delta$. Their sum is $5+3\delta$, so one reaches at least $3+\delta$ by parity.

If $S$ is at 6 also split it with $67$. Both scores in that pair finish at least $-1-\delta$. Count all remaining moves blue in the worst case, including $S$ if it goes to the singleton or is $xt$. All other scores stay at least $-1-\delta$, including the centers and any separated vertices. Alice can implement the splits as second player from here. If Bob plays outside them she may take any spare red edge, with extra red moves only helping. This proves the obstruction.

## Check

Run `python3 -B mirrormatch.py`. The [test](mirrormatch.py) checks 129,156 instances of the positive result using representative matching shapes on at most six pairs and provisional magnitudes at most four. It also constructs the obstruction at four through twelve pairs and checks 432 orientations of Alice's response splits.

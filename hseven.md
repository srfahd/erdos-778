# Seven occupied spokes on twelve

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [signed scores](win18.md#1-scores), adding one at each endpoint
of a red edge and subtracting one for blue. The desired bound is
at most three on every vertex outside disjoint pairs, each of sum
at most zero. We use [interleaving](adaptive.md#1-a-stronger-game)
to reserve splits, answering a red move on either member of a pair of
edges with a blue move on its mate.

**Lemma.** On twelve vertices, Alice next, let the occupied edges be
seven spokes from 0 and a red edge $f$ between leaves. Let 0 score
three. In addition to the contribution of $f$, score each leaf
at one if its spoke is occupied and zero otherwise. Subtract two
at one leaf with occupied spoke, called reduced. Then Bob can obtain
the desired bound. Lower initial scores are allowed.

## Waiting at the center

While Alice takes spokes, answer with another spoke. Their free
number is even, the score at 0 stays three after each reply, and
each reply produces a new reduced leaf with occupied spoke. Stop
at the next red edge $g$ between leaves.

To withdraw two leaves off $f,g$ whose spokes are both occupied
or both free, take their common edge in blue and split their two
edges to each common free neighbor. Their sum is at most
$1+1-2=0$. Each survivor has unchanged score after these splits.

If there are at least two reduced leaves, withdraw two leaves off
$f,g$ and off two chosen reduced leaves, with the same spoke status.
At least five leaves are available. If there is one reduced leaf
and either $f,g$ are disjoint or the reduced leaf is on their
path, withdraw two by the same rule, avoiding the reduced leaf.
In both cases split the remaining free spokes in pairs. This
keeps 0 at three and charges each remaining leaf at most one for
its spoke, minus one at a reduced leaf. Use the
[nine-vertex tests](holes19.md#removing-a-pair-and-completing-the-spokes)
on the remaining leaves. The only occupied edges there are $f,g$.
The tests give three blue incidences at each vertex, allowing two
at the indicated reduced leaves. This suffices by
$1+8-6=-1+8-4=3$.

## Ten remaining vertices

Otherwise there are still seven occupied spokes, with just one
reduced leaf, and $f,g$ form a path missing that leaf. Withdraw
two leaves with occupied spokes off the path and the reduced leaf.
There are at least $7-3-1=3$ choices of leaves. Keep the remaining
spokes in the game. Label the five occupied spokes 01 through 05
with 5 reduced. Up to permutation of 1 through 4 and 6 through 9,
the path is one of
`1223 1226 1626 1667 1617 6778`,
reading consecutive pairs of digits as edges. These represent
both spoke statuses of the middle vertex and all three counts of
occupied spokes at the ends.

In each case Alice plays next on ten with seven occupied edges.
The center needs two further blue incidences among its four free
spokes. Every leaf needs three except that the reduced leaf needs
two, by $9-6=9-2-4=3$. The [reader](hseven.cpp) checks these
demands by the [direct recursion](tenof12.md#direct-verification),
setting the slack to free degree minus twice the demand.

## Reproduction

Use the checks of the cited results and run the following in the
repository root with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 hseven.cpp -o "$work/check"
"$work/check"
```

All six tests must pass. One run gave 196,151,932 checked red
choices and 9,000,643 cache misses.

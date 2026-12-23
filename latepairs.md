# Choosing the pairs after all moves have been made

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In the [balanced core setting](exactpairs.md) let the $2r$
exterior vertices be fixed. This time Bob need not designate
their pairs until the end. He must still make every pair sum
nonpositive and every surviving vertex's exterior contribution
nonpositive. Call a survivor's row fresh when all its links to
the exterior are free. Let $t$ be the number of fresh rows, and
$h$ the largest number of free incidences at an exterior vertex
excluding the fresh rows.

**Theorem.** If $r\ge1$ and
```math
             t\ge (2r-1)(h+1)-1,
```
Bob can meet these requirements if and only if he can do so with
the pairs fixed in advance. For four exterior vertices the
condition is $t\ge 3h+2$. In particular the [exact test](exactpairs.md)
still applies.

These conclusions concern the specified block bounds. A win at
the original comparison of maximum degrees could be attained by
other means.

## Exterior play and symmetry

As in the fixed-pair proof Alice may play only exterior edges
until they fill. For odd $r$ the total final exterior score is
then positive, precluding the required bounds. For even $r$
Bob must answer in the exterior and every row and every final
pair must have sum zero. Thus in particular the final scores on
the exterior vertices must form a multiset invariant under
negation. Conversely such a multiset admits a pairing with zero
sums, since the nonzero entries can be paired and there are
evenly many entries left.

During this exterior play each initial row score has to be zero.
Indeed the maximum-weight argument of [the exact test](exactpairs.md)
applies using the initial row scores as weights at the survivors
and zero weights at all exterior vertices. This reasoning applies
again at every Alice turn on a winning line for Bob. Thus every
red move in a row must be answered in that same row and every red
internal move must be answered internally.

One useful necessary test is to discard all fresh rows. Alice may
leave them until last and require symmetry immediately before
them. Indeed if symmetry fails at that point, for some real
$\lambda$ the sum of $\sinh(\lambda d_i)$ over the exterior
vertices is positive, where $d_i$ are their current scores.
To see this take a large positive parameter and inspect the
largest absolute score occurring with unequal multiplicities
of the two signs, reversing the parameter if necessary.

Play an entire fresh row at a time. At each red move take the
remaining link at which the weight
$\sinh(\lambda)\cosh(\lambda d_i)$ is largest, using the scores
before the row. The total of the red weights is at least the
total of the blue weights, so by the addition formula the sum
of hyperbolic sines after the row is at least its preceding
value times $\cosh(\lambda)$. Thus it remains positive to the
end, ruling out symmetry. If symmetry holds before this final
sequence, Bob can instead fix the pairing then and split the
two links to each pair in every row. This last assertion is for
a suffix with only fresh rows left.

## Forcing all the pairs

When $h=0$ the theorem follows at once from the symmetry test.
All internal edges are already played and each nonfresh row is
complete. Thus any pairing into opposite scores passes the fixed
test. Suppose $h\ge1$ and fix a winning strategy for Bob.

As above Alice plays only exterior moves. We shall force a sequence
of pairs whose members have to be partners in **every** successful
completion of the position then reached. For any forced pair its
current sum must be zero at every subsequent Alice turn. This
follows by the same weight argument as for a surviving row, now
weighting both members equally and all other vertices zero. The
argument uses all remaining exterior moves, including those
meeting the forced pair.

At a stage with $p$ pairs still to be determined call their $2p$
vertices active. We have $T\ge (2p-1)(h+1)-1$ rows whose free
links are precisely those to active vertices. These come from
the original fresh rows. All other original fresh rows are
complete. No other moves have been played since the start of
our argument. The current scores on the active vertices are
their initial scores. For $p=1$ the final pair is forced already.
Assume $p\ge2$.

### The two extremes among active vertices

We show that the maximum and minimum active scores sum to zero.
Otherwise take $i$ attaining the maximum if their sum is positive,
or the minimum if it is negative. All sums $D_{ij}=d_i+d_j$
with active $j\ne i$ are then nonzero and of the same sign.

Use all $T$ rows, one at a time. In the positive case always
take the link to $i$ first, and in the negative case put it last
in priority. In the latter case Bob must take it, since he has
the last move in the row. Hence no $|D_{ij}|$ decreases.

If two sums have absolute value at most $2h$, say for partners
$j,k$, force at least one of the two absolute values to increase
by two. In the positive case take the link to $i$ and next
whichever of $j,k$ is available. In the negative case avoid
$i,j,k$ as long as possible, putting $i$ last. Alice takes
at most one of the last three links in her ordering, since
when she first has to use one, the number of links still free
is even and at most three. Thus Bob takes $i$ and at least one
of $j,k$.

Each individual sum needs at most $h$ such increases to exceed
$2h$ in absolute value, as it started nonzero. We have at least
$(2p-1)h$ rows. Hence after the rows at most one possible partner
remains. Indeed no other free edges can bring any of the excluded
sums to zero, since there are at most $h$ other free incidences
at either endpoint. A sole remaining partner would already be
forced, yet its sum with $i$ is still nonzero. This is impossible.
Consequently the extreme active scores sum to zero.

### Opening all the rows before finishing any of them

Choose $i$ of maximum active score, so $D_{ik}\ge0$ for every
other active $k$. Take its link first in each of the $T$ rows,
one after another. Bob answers each time at an active vertex
of that same row.

**All these replies have to use a single vertex $j$.**
Indeed, let $j$ be the most frequent label among the replies
and suppose at least one reply is different. In one row not
answered at $j$, Alice wants to take $j$ as her second red link.
For every active $k$ other than $i,j$, she wants $h+1$ rows to
take $k$ as her second red link.

These requests can be met in distinct rows by Hall's theorem.
Each label $k\ne i,j$ was used by Bob in at most half the
rows, so at least $h+1$ are available to that label. At least
one is available to $j$. Any two distinct labels between them
have all rows available, since a reply uses just one label.
The total request is at most $T$ because
```math
          1+(2p-2)(h+1)\le (2p-1)(h+1)-1.
```
This verifies every Hall inequality, including for repeated
requests at the same label.

Take these second links and complete the rows. Each row
contributes zero or two to every $D_{ik}$. Each active
$k\ne i,j$ has gained at least $2(h+1)$ in the sum, so is
excluded as a partner after allowing for the other free
incidences. The sum with $j$ is positive, contradicting
the necessary zero sum on this now forced pair.

### Restoring all other active scores

Choose $b=2(h+1)$ of these partially played rows and group
them in twos. Within each two, the remaining active labels are
identical. Alice can make the two colors at each such label
opposite. Start at any label in one row. On a blue move in
either row at a label still free in the other, take that other
link. If Bob takes the opposite link of Alice's opening, all
labels played so far in these two rows are now complete. Renew
with any remaining label. The rule is legal since Bob must
answer in the row just played, and before each reply there is
exactly one label with a single link used.

This restores every other active score. At $i,j$ the changes
are $+T,-T$. Since each $D_{ik}$ started nonnegative, the sum
with any active $k\ne i,j$ is now at least $T$. Of the remaining
$T-b$ rows, none has a free link to $i$, and each can decrease
the sum by at most one. All other free edges together can
decrease it by at most $2h$. As $b>2h$, no such $k$ can be
the partner of $i$. Thus $i,j$ is forced. Its current sum is
zero and equals its initial sum.

Repeat with $p-1$ remaining pairs. Indeed the $T-b$ unfinished
rows now have just the required active links and
$T-b\ge (2p-3)(h+1)-1$. After the last step a single pairing
is forced, its pairs all had zero initial sum, and the fixed
argument applies to the remaining edges. Each original fresh
row lost either both links or neither at each designated pair.
Thus the original multiplicities were even as well. This proves
the equivalence.

## Short histories

Suppose the position is reached after $s$ rounds of the full
game. There are at most $s$ nonfresh rows if the adaptive
bounds can be met, since each has at least one red edge by
row balance. Thus $t\ge n-2r-s$ and $h\le 2r-1+s$.
Consequently
```math
                      n\ge 4r^2+2rs-1
```
suffices for the equivalence, even if the core is chosen after
observing all $s$ rounds. In particular with the red edges a
matching, every such withdrawal is a union of isolated
four-vertex components as described in [the fixed test](exactpairs.md#structure-of-the-played-edges).
For $1\le r\le s$ the uniform condition $n\ge6s^2-1$
suffices.

The number of fresh rows matters. On five vertices retain only
vertex 4. Give Alice the edges 01,02,13,34 and Bob the edges
03,12,23,24. This position is reachable after four rounds.
The scores on 0123 are $1,1,-2,0$. The only free edges are
04,14, so Bob can split them. The resulting scores on 0123
are a permutation of $2,0,-2,0$ and the remaining row score
is zero. Bob can thus choose the pairs at the end but not
at the start, by the zero-score condition of the fixed test.
